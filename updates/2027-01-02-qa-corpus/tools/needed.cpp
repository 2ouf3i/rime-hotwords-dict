// 少见的搭配（见过 2 ~ 5 次）只留用得上的：没有它时，键盘光靠常见搭配就能把这几个字拼对、还赢得不悬，就不占地方。
//
//   needed <引擎编好的 table.bin> <只装常见搭配的 .gram> <pinyin_simp.dict.yaml> <hotwords.dict.yaml> < gram.tsv > 留下的.tsv
//
// 见过 6 次以上的原样放行（试过也这样筛，文件小一半，但整句会掉 1 个点：这些分数还要拿来和别的写法比）。
// 语料加多了，同样的门槛文件会跟着变大：环境变量 COMMON 改这个「6」（要和 `train pack … common.gram <数>` 用同一个数）。
// 编译：clang++ -std=c++17 -O2 -I../../apps/shared/pinyin-repair needed.cpp <libmarisa.a> -o needed ；约两分半
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <thread>
#include <unordered_map>

#include "Compose.hpp"

using namespace ninan::repair;
using std::string;

namespace {

constexpr int kThreads = 16;
int kCommon = 6;
constexpr double kLeastScore = 0;   // 搭得不紧的不收
constexpr int kLeastClean = 2;      // 前文从一个词的开头算起的至少两次；从词中间截出来的（「计要过几年」）不收
constexpr double kSafe = 0.5;       // 赢别的写法这么多分就算不悬

struct File {
  const uint8_t* bytes = nullptr;
  size_t size = 0;
  explicit File(const char* path) {
    int fd = open(path, O_RDONLY);
    struct stat info;
    if (fd < 0 || fstat(fd, &info)) { perror(path); exit(1); }
    size = info.st_size;
    bytes = static_cast<const uint8_t*>(mmap(nullptr, size, PROT_READ, MAP_PRIVATE, fd, 0));
    close(fd);
  }
};

/// 词 → 最常用的读音
struct Readings {
  std::unordered_map<string, std::pair<double, string>> of;
  void load(const char* path, double scale) {
    std::ifstream file(path);
    string line;
    bool body = false;
    while (std::getline(file, line)) {
      if (!body) { body = line == "..."; continue; }
      size_t a = line.find('\t'), b = a == string::npos ? a : line.find('\t', a + 1);
      if (b == string::npos || a > 12) continue;
      string sound = line.substr(a + 1, b - a - 1);
      if (sound.empty() || sound[0] < 'a') continue;
      sound.erase(std::remove(sound.begin(), sound.end(), ' '), sound.end());
      double weight = atof(line.c_str() + b + 1) * scale;
      auto& best = of[line.substr(0, a)];
      if (weight >= best.first) best = {weight, sound};
    }
  }
  string spell(const string& text) const {
    string out;
    for (size_t at = 0; at < text.size();) {
      size_t n = std::min<size_t>(12, text.size() - at);
      for (; n; n -= 3) {
        auto found = of.find(text.substr(at, n));
        if (found != of.end()) { out += found->second.second; break; }
      }
      if (!n) return {};
      at += n;
    }
    return out;
  }
};

}  // namespace

int main(int argc, char** argv) {
  if (argc != 5) { fprintf(stderr, "用法见文件头\n"); return 2; }
  if (const char* common = getenv("COMMON")) kCommon = std::max(2, atoi(common));
  File table(argv[1]), gram(argv[2]);
  Grammar grammar(gram.bytes, gram.size);
  Readings readings;
  readings.load(argv[3], 77);  // 两张表的权重差约 77 倍
  readings.load(argv[4], 1);

  std::ios::sync_with_stdio(false);
  std::vector<string> rows;
  string line;
  while (std::getline(std::cin, line)) {
    double score = 0;
    int count = 0, clean = 0;
    if (sscanf(line.c_str() + line.find('\t'), "%lf %d %d", &score, &count, &clean) != 3) return 1;
    if (count >= kCommon || (score >= kLeastScore && clean >= kLeastClean)) rows.push_back(std::move(line));
  }
  std::vector<char> keep(rows.size());
  std::atomic<size_t> next{0};
  std::vector<std::thread> pool;
  for (int t = 0; t < kThreads; t++) pool.emplace_back([&] {
    Lexicon lexicon(table.bytes, table.size);
    Composer composer(lexicon);
    Composing exact;
    exact.maxSlips = 0;
    for (size_t begin; (begin = next.fetch_add(512)) < rows.size();)
      for (size_t i = begin; i < std::min(rows.size(), begin + 512); i++) {
        size_t tab = rows[i].find('\t');
        if (atoi(rows[i].c_str() + rows[i].find('\t', tab + 1) + 1) >= kCommon) { keep[i] = 1; continue; }
        string text = rows[i].substr(0, tab), sound = readings.spell(text);
        if (sound.empty()) { keep[i] = 1; continue; }  // 读不出来的没法判断，留着
        double mine = -1e9, other = -1e9;
        for (auto& s : composer.of(grammar, sound, {}, exact, 6, [] { return false; }))
          (s.text == text ? mine : other) = std::max(s.text == text ? mine : other, double(s.score));
        keep[i] = mine < other + kSafe;
      }
  });
  for (auto& t : pool) t.join();
  size_t kept = 0;
  for (size_t i = 0; i < rows.size(); i++) if (keep[i]) { puts(rows[i].c_str()); kept++; }
  fprintf(stderr, "%zu 条留下 %zu 条\n", rows.size(), kept);
}
