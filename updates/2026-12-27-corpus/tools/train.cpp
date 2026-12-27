// 用大量中文句子算三样东西：每个词有多常用、哪些字后面常接哪个词（组句模型）、打完一段之后常接什么（联想）。
//
//   train clauses < 文本 > 句子            只留连着的汉字，一行一段
//   train fit <spelling.tsv> <vocab.tsv> <输出目录> <句子文件>...   写出 unigram.tsv、gram.tsv、next.tsv
//   train pack <gram.tsv> <输出.gram> [最少见过几次]   打成 librime-octagram 能读的文件
//   train seen <vocab.tsv> <句子文件>...  每个词单独成句、连着出现各多少次（不切词），打到标准输出
//
// 编译：clang++ -std=c++17 -O2 -I<darts.h 所在目录> train.cpp -o train
// 17 亿字节的句子约一分钟，占内存三十来 GB。流程与各步的理由见同目录 README.md。
#include <darts.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <string_view>
#include <thread>
#include <unordered_map>
#include <vector>

using std::string;
using std::vector;
typedef uint64_t u64;
typedef uint32_t u32;

namespace {

constexpr int kThreads = 16;
constexpr double kPrior = 0.05;       // 现有词表的权重当先验，占语料总词数的这么多
constexpr double kLiveShare = 0.2;    // 定稿词频里掺多少线上现在的词频（几何平均）
constexpr double kConfusable = 8;     // 「她 / 他」「嘛 / 吗」：少见的那个要多出这么多倍才算真的更合适
constexpr double kDiscount = 0.75;    // 见过 n 次按 n − 0.75 次算
constexpr u32 kMinPair = 2;           // 搭配至少见过几次；6 次以下的还要过 needed.cpp 那一关
constexpr double kShift = -4;         // 组句分的平移，与引擎的 collocation_penalty 配套
constexpr double kPackMin = -5, kPackShift = 1, kScoreMax = 13;
constexpr u32 kCommon = 6;            // 见过这么多次的都收
constexpr double kSpare = 0.3;        // 分不比「少看一个字」高出这么多的长搭配不收
constexpr double kGrain = 0.25, kRareGrain = 0.5;  // 分数取整到一格一格，尾巴相同的条目才能合并，文件小四成
constexpr u32 kNextMin = 5, kNextTotal = 30;
constexpr int kNextWords = 65500, kNextKeep = 20;
constexpr size_t kMaxWord = 5;        // 一个词最多几个字（组句模型一条最多五个字）

template <class F>
void parallel(size_t n, F f) {
  vector<std::thread> pool;
  for (int t = 0; t < kThreads; t++) pool.emplace_back([=] { f(t, n * t / kThreads, n * (t + 1) / kThreads); });
  for (auto& x : pool) x.join();
}

/// 几十亿个 64 位整数的并行排序：抽样分桶，再各桶自己排。
void sortKeys(vector<u64>& a) {
  size_t n = a.size();
  if (n < 1 << 20) return std::sort(a.begin(), a.end());
  constexpr int kBuckets = 512;
  vector<u64> sample, split;
  for (size_t i = 0; i < 1 << 17; i++) sample.push_back(a[(i * 2654435761u * 7 + i) % n]);
  std::sort(sample.begin(), sample.end());
  for (int i = 1; i < kBuckets; i++) split.push_back(sample[sample.size() * i / kBuckets]);
  auto bucket = [&](u64 k) { return std::upper_bound(split.begin(), split.end(), k) - split.begin(); };
  vector<vector<size_t>> count(kThreads, vector<size_t>(kBuckets)), place = count;
  parallel(n, [&](int t, size_t b, size_t e) { for (size_t i = b; i < e; i++) count[t][bucket(a[i])]++; });
  vector<size_t> start(kBuckets + 1);
  size_t at = 0;
  for (int b = 0; b < kBuckets; b++) {
    start[b] = at;
    for (int t = 0; t < kThreads; t++) { place[t][b] = at; at += count[t][b]; }
  }
  start[kBuckets] = at;
  vector<u64> out(n);
  parallel(n, [&](int t, size_t b, size_t e) {
    auto to = place[t];
    for (size_t i = b; i < e; i++) out[to[bucket(a[i])]++] = a[i];
  });
  a.swap(out);
  std::atomic<int> next{0};
  parallel(kThreads, [&](int, size_t, size_t) {
    for (int b; (b = next++) < kBuckets;) std::sort(a.begin() + start[b], a.begin() + start[b + 1]);
  });
}

int decode(const unsigned char* p) { return ((p[0] & 15) << 12) | ((p[1] & 63) << 6) | (p[2] & 63); }
void append(string& s, int u) {
  s += char(0xe0 | u >> 12);
  s += char(0x80 | ((u >> 6) & 63));
  s += char(0x80 | (u & 63));
}

/// 词 → 下标，开放寻址。
struct Index {
  vector<u64> keys;
  vector<int> values;
  u64 mask = 0;
  explicit Index(size_t n) {
    size_t size = 16;
    while (size < n * 2) size *= 2;
    keys.assign(size, 0);
    values.assign(size, -1);
    mask = size - 1;
  }
  size_t slot(u64 k) const {
    u64 x = k * 0x9E3779B97F4A7C15ull;
    u64 i = (x ^ (x >> 31)) & mask;
    while (keys[i] && keys[i] != k) i = (i + 1) & mask;
    return i;
  }
  void put(u64 k, int v) { size_t i = slot(k); keys[i] = k; values[i] = v; }
  int get(u64 k) const { return values[slot(k)]; }
};

FILE* open(const string& path, const char* mode) {
  FILE* f = fopen(path.c_str(), mode);
  if (!f) { perror(path.c_str()); exit(1); }
  return f;
}

/// 读进一份句子，顺手把常见错别字改成正写法（长的先匹配）。
string loadText(const char* path, const std::unordered_map<int, vector<std::pair<string, string>>>& fixes) {
  int fd = ::open(path, O_RDONLY);
  struct stat info;
  if (fd < 0 || fstat(fd, &info)) { perror(path); exit(1); }
  size_t n = info.st_size;
  auto p = static_cast<const char*>(mmap(nullptr, n, PROT_READ, MAP_PRIVATE, fd, 0));
  close(fd);
  vector<size_t> cut(kThreads + 1, 0);
  cut[kThreads] = n;
  for (int i = 1; i < kThreads; i++) {
    size_t x = n * i / kThreads;
    while (x < n && x > 0 && p[x - 1] != '\n') x++;
    cut[i] = x;
  }
  vector<string> parts(kThreads);
  parallel(kThreads, [&](int t, size_t, size_t) {
    auto& out = parts[t];
    out.reserve(cut[t + 1] - cut[t]);
    for (size_t i = cut[t]; i < cut[t + 1];) {
      if ((p[i] & 0xf0) != 0xe0) { out += p[i++]; continue; }
      auto found = fixes.find(decode(reinterpret_cast<const unsigned char*>(p + i)));
      size_t step = 0;
      if (found != fixes.end())
        for (auto& [from, to] : found->second)
          if (i + from.size() <= n && !memcmp(p + i, from.data(), from.size())) { out += to; step = from.size(); break; }
      if (!step) { out.append(p + i, 3); step = 3; }
      i += step;
    }
  });
  munmap(const_cast<char*>(p), n);
  string all;
  for (auto& x : parts) { all += x; string().swap(x); }
  return all;
}

int clauses() {
  static char line[1 << 20];
  string cur;
  int n = 0;
  auto flush = [&] {
    if (n >= 2) { cur += '\n'; fwrite(cur.data(), 1, cur.size(), stdout); }
    cur.clear();
    n = 0;
  };
  while (fgets(line, sizeof line, stdin)) {
    for (auto p = reinterpret_cast<unsigned char*>(line); *p;) {
      if ((p[0] & 0xf0) == 0xe0) {
        int u = decode(p);
        if (u >= 0x4e00 && u <= 0x9fff) { cur.append(reinterpret_cast<char*>(p), 3); n++; } else flush();
        p += 3;
      } else if (*p == ' ') {
        p++;  // 有的语料按字或按词用空格隔开
      } else {
        flush();
        p++;
        while ((*p & 0xc0) == 0x80) p++;
      }
    }
    flush();
  }
  return 0;
}

int fit(int argc, char** argv) {
  const string outDir = argv[4];
  char line[4096];

  std::unordered_map<int, vector<std::pair<string, string>>> fixes;
  FILE* f = open(argv[2], "r");
  while (fgets(line, sizeof line, f)) {
    line[strcspn(line, "\n")] = 0;
    char* tab = strchr(line, '\t');
    if (line[0] == '#' || !tab) continue;
    *tab = 0;
    fixes[decode(reinterpret_cast<unsigned char*>(line))].push_back({line, tab + 1});
  }
  fclose(f);
  for (auto& [_, list] : fixes)
    std::stable_sort(list.begin(), list.end(), [](auto& a, auto& b) { return a.first.size() > b.first.size(); });

  // 词表：词 → 线上现在的权重
  vector<string> words;
  vector<double> live;
  f = open(argv[3], "r");
  while (fgets(line, sizeof line, f)) {
    char* tab = strchr(line, '\t');
    if (!tab) continue;
    *tab = 0;
    words.push_back(line);
    live.push_back(atof(tab + 1));
  }
  fclose(f);
  const size_t W = words.size();
  auto bytes = [](const string& s, size_t i) { return reinterpret_cast<const unsigned char*>(&s[i]); };

  // 最常用的 4094 个字各给一个 12 位的号，五个字以内的串就装得进 64 位
  vector<uint16_t> id(65536, 0);
  vector<int> charOf(1, 0);
  {
    vector<double> sum(65536);
    for (size_t i = 0; i < W; i++) for (size_t j = 0; j < words[i].size(); j += 3) sum[decode(bytes(words[i], j))] += live[i] + 1;
    vector<int> order;
    for (int u = 0; u < 65536; u++) if (sum[u] > 0) order.push_back(u);
    std::sort(order.begin(), order.end(), [&](int a, int b) { return sum[a] > sum[b]; });
    if (order.size() > 4094) order.resize(4094);
    for (int u : order) { id[u] = charOf.size(); charOf.push_back(u); }
  }
  auto key = [&](const string& s) -> u64 {
    u64 k = 0;
    for (size_t j = 0; j < s.size(); j += 3) {
      int x = id[decode(bytes(s, j))];
      if (!x) return 0;
      k = k << 12 | x;
    }
    return k;
  };
  auto text = [&](u64 k) {
    string s;
    for (int shift = 48; shift >= 0; shift -= 12) if ((k >> shift) & 4095) append(s, charOf[(k >> shift) & 4095]);
    return s;
  };
  auto length = [](u64 k) { int n = 0; for (; k; k >>= 12) n++; return n; };

  Index index(W);
  vector<u64> keys(W);
  vector<float> logp(W);
  double liveTotal = 0;
  for (double x : live) liveTotal += x;
  for (size_t i = 0; i < W; i++) {
    if (words[i].size() > kMaxWord * 3) continue;
    keys[i] = key(words[i]);
    if (keys[i]) index.put(keys[i], i);
    logp[i] = log((live[i] + .5) / 1e8);
  }

  vector<string> corpus;
  for (int i = 5; i < argc; i++) corpus.push_back(loadText(argv[i], fixes));

  /// 按行分给各线程；每行交出各字的号。
  auto eachClause = [&](auto&& use) {
    for (auto& whole : corpus) parallel(whole.size(), [&](int t, size_t b, size_t e) {
      auto p = reinterpret_cast<const unsigned char*>(whole.data());
      size_t n = whole.size();
      while (b > 0 && b < n && p[b - 1] != '\n') b++;
      while (e > 0 && e < n && p[e - 1] != '\n') e++;
      vector<int> chars;
      for (size_t i = b; i < e; i++) {
        chars.clear();
        for (; i < e && p[i] != '\n'; i += 3) chars.push_back(id[decode(p + i)]);
        if (!chars.empty() && chars.size() <= 200) use(t, chars);
      }
    });
  };
  /// 按眼下的词频切词。ends 是各词的结尾位置，word[结尾] 是词的下标（−1 = 不在词表里）。
  auto eachSegmented = [&](auto&& use) {
    struct Scratch { vector<float> best; vector<int> word, size, ends; };
    vector<Scratch> scratch(kThreads);
    eachClause([&](int t, const vector<int>& c) {
      auto& [best, word, size, ends] = scratch[t];
      int n = c.size();
      best.assign(n + 1, -1e30f);
      word.assign(n + 1, -1);
      size.assign(n + 1, 0);
      best[0] = 0;
      for (int a = 0; a < n; a++) {
        u64 k = 0;
        for (int l = 1; l <= int(kMaxWord) && a + l <= n && c[a + l - 1]; l++) {
          k = k << 12 | c[a + l - 1];
          int w = index.get(k);
          if (w < 0) continue;
          float z = best[a] + logp[w];
          if (z > best[a + l]) { best[a + l] = z; word[a + l] = w; size[a + l] = l; }
        }
        if (word[a + 1] < 0 && best[a] - 20 > best[a + 1]) { best[a + 1] = best[a] - 20; size[a + 1] = 1; }
      }
      ends.clear();
      for (int a = n; a > 0; a -= size[a]) ends.push_back(a);
      std::reverse(ends.begin(), ends.end());
      use(t, c, ends, word);
    });
  };
  auto merge = [](vector<vector<u64>>& parts) {
    vector<u64> all;
    size_t n = 0;
    for (auto& x : parts) n += x.size();
    all.reserve(n);
    for (auto& x : parts) { all.insert(all.end(), x.begin(), x.end()); vector<u64>().swap(x); }
    sortKeys(all);
    return all;
  };

  // 1. 切词、数词，拿数出来的词频再切一遍
  vector<double> count(W);
  double total = 0;
  for (int round = 0; round < 2; round++) {
    vector<vector<u32>> part(kThreads, vector<u32>(W));
    eachSegmented([&](int t, auto&, auto& ends, auto& word) { for (int a : ends) if (word[a] >= 0) part[t][word[a]]++; });
    total = 0;
    for (size_t i = 0; i < W; i++) {
      count[i] = 0;
      for (auto& x : part) count[i] += x[i];
      total += count[i];
    }
    double prior = total * kPrior;
    for (size_t i = 0; i < W; i++) logp[i] = log((count[i] + prior * (live[i] + .01) / liveTotal) / (total + prior));
    fprintf(stderr, "round %d: %.0f words\n", round, total);
  }

  // 2. 联想：前面 2 ~ 4 个字 → 后面那个词
  {
    vector<int> order(W), rank(W, -1);
    for (size_t i = 0; i < W; i++) order[i] = i;
    size_t top = std::min<size_t>(kNextWords, W);
    std::partial_sort(order.begin(), order.begin() + top, order.end(), [&](int a, int b) { return count[a] > count[b]; });
    for (size_t i = 0; i < top; i++) if (words[order[i]].size() <= 12) rank[order[i]] = i;
    vector<vector<u64>> part(kThreads);
    eachSegmented([&](int t, auto& c, auto& ends, auto& word) {
      int start = 0;
      for (int a : ends) {
        for (int k = 2; k <= 4 && k <= start; k++) {
          u64 context = 0;
          bool known = true;
          for (int i = start - k; i < start; i++) { known &= c[i] > 0; context = context << 12 | c[i]; }
          if (!known) break;
          if (word[a] >= 0 && rank[word[a]] >= 0) part[t].push_back(context << 16 | rank[word[a]]);
        }
        start = a;
      }
    });
    auto events = merge(part);
    f = open(outDir + "/next.tsv", "w");
    for (size_t i = 0; i < events.size();) {
      u64 context = events[i] >> 16;
      vector<std::pair<u32, int>> next;
      u64 seen = 0;
      while (i < events.size() && events[i] >> 16 == context) {
        size_t j = i;
        while (j < events.size() && events[j] == events[i]) j++;
        seen += j - i;
        if (j - i >= kNextMin) next.push_back({u32(j - i), int(events[i] & 65535)});
        i = j;
      }
      if (seen < kNextTotal || next.empty()) continue;
      std::sort(next.rbegin(), next.rend());
      fprintf(f, "%s\t%llu\t", text(context).c_str(), (unsigned long long)seen);
      for (size_t k = 0; k < next.size() && k < kNextKeep; k++)
        fprintf(f, "%s%s:%u", k ? " " : "", words[order[next[k].second]].c_str(), next[k].first);
      fputc('\n', f);
    }
    fclose(f);
  }

  // 3. 人会单独打一整段（「在吗」「可以的」），切词却总把它们拆开：单独成句的次数也算进词频
  {
    vector<vector<u32>> part(kThreads, vector<u32>(W));
    eachClause([&](int t, const vector<int>& c) {
      if (c.size() < 2 || c.size() > kMaxWord) return;
      u64 k = 0;
      for (int x : c) { if (!x) return; k = k << 12 | x; }
      int w = index.get(k);
      if (w >= 0) part[t][w]++;
    });
    for (size_t i = 0; i < W; i++) {
      double n = 0;
      for (auto& x : part) n += x[i];
      if (n >= 3) logp[i] = std::max(logp[i], float(log(n / total)));
    }
  }

  // 4. 掺两成线上词频；同音易混的字，少见的那个不许靠一点点差距排到前面
  vector<int> usual(4096);
  for (int i = 0; i < 4096; i++) usual[i] = i;
  auto idOf = [&](const char* s) { return int(id[decode(reinterpret_cast<const unsigned char*>(s))]); };
  usual[idOf("她")] = usual[idOf("它")] = idOf("他");
  usual[idOf("嘛")] = idOf("吗");
  auto usualKey = [&](u64 k) {
    u64 out = 0;
    for (int shift = 48; shift >= 0; shift -= 12) out = out << 12 | usual[(k >> shift) & 4095];
    return out;
  };
  double liveSmooth = 0;
  for (double x : live) liveSmooth += x + .01;
  for (size_t i = 0; i < W; i++)
    if (live[i] > 0) logp[i] = (1 - kLiveShare) * logp[i] + kLiveShare * log((live[i] + .01) / liveSmooth);
  for (size_t i = 0; i < W; i++) {
    u64 other = keys[i] ? usualKey(keys[i]) : 0;
    if (other == keys[i]) continue;
    int w = index.get(other);
    if (w >= 0 && logp[i] < logp[w] + log(kConfusable)) logp[i] = std::min(logp[i], logp[w] - 1.f);
  }
  f = open(outDir + "/unigram.tsv", "w");
  for (size_t i = 0; i < W; i++) fprintf(f, "%s\t%.6g\n", words[i].c_str(), words[i].size() > kMaxWord * 3 ? 0. : 1e8 * exp(logp[i]));
  fclose(f);

  // 5. 组句模型：前 1 ~ 4 个字 + 后面的词，合起来 3 ~ 5 个字。分 = log(条件概率 ÷ 这个词平时的概率)
  vector<vector<u64>> pairs(kThreads), contexts(kThreads);
  eachSegmented([&](int t, auto& c, auto& ends, auto& word) {
    int start = 0;
    vector<char> head(ends.empty() ? 1 : ends.back() + 1);
    head[0] = 1;
    for (int a : ends) head[a] = 1;
    for (int a : ends) {
      int size = a - start;
      for (int k = 1; word[a] >= 0 && k <= 4 && k <= start; k++) {
        u64 context = 0;
        bool known = true;
        for (int i = start - k; i < start; i++) { known &= c[i] > 0; context = context << 12 | c[i]; }
        if (!known) break;
        contexts[t].push_back(context);
        if (k + size < 3 || k + size > int(kMaxWord)) continue;
        u64 whole = context;
        for (int i = start; i < a; i++) whole = whole << 12 | c[i];
        pairs[t].push_back(whole << 4 | k << 1 | head[start - k]);  // 低四位：前文几个字、是不是从一个词的开头算起
      }
      start = a;
    }
  });
  auto pair = merge(pairs);
  vector<u64> contextKey;
  vector<u32> contextCount;
  {
    auto all = merge(contexts);
    for (size_t i = 0; i < all.size();) {
      size_t j = i;
      while (j < all.size() && all[j] == all[i]) j++;
      contextKey.push_back(all[i]);
      contextCount.push_back(j - i);
      i = j;
    }
  }
  auto contextSeen = [&](u64 k) -> double {
    size_t i = std::lower_bound(contextKey.begin(), contextKey.end(), k) - contextKey.begin();
    return i < contextKey.size() && contextKey[i] == k ? contextCount[i] : 0;
  };
  auto pairSeen = [&](u64 k) -> double {
    return std::upper_bound(pair.begin(), pair.end(), k | 1) - std::lower_bound(pair.begin(), pair.end(), k);
  };
  f = open(outDir + "/gram.tsv", "w");
  size_t kept = 0;
  for (size_t i = 0; i < pair.size();) {
    u64 whole = pair[i] >> 4, other = usualKey(whole);
    double best = -1e9;
    u32 bestCount = 0, bestClean = 0;
    while (i < pair.size() && pair[i] >> 4 == whole) {  // 同一串字可能切在不同的地方，取见得最多的那种
      size_t j = i;
      u32 n = 0, clean = 0;
      for (; j < pair.size() && pair[j] >> 1 == pair[i] >> 1; j++) { n++; clean += pair[j] & 1; }
      int k = (pair[i] & 15) >> 1, wordBits = 12 * (length(whole) - k);
      i = j;
      if (n < kMinPair || n <= bestCount) continue;
      u64 wordKey = whole & ((1ull << wordBits) - 1);
      int w = index.get(wordKey);
      if (w < 0) continue;
      double p = (n - kDiscount) / contextSeen(whole >> wordBits);
      if (other != whole) {
        double usualCount = pairSeen(other << 4 | k << 1);
        if (n < kConfusable * std::max(usualCount, 3.)) {
          if (usualCount < kMinPair) continue;
          // 跟着常用的那个字走；词本身就是易混字时再低一档，让常用的在前
          p = (usualCount - kDiscount) / contextSeen(other >> wordBits) * (usualKey(wordKey) != wordKey ? .37 : 1);
        }
      }
      best = log(p) - logp[w];
      bestCount = n;
      bestClean = clean;
    }
    double score = std::min(best + kShift, kScoreMax);
    if (!bestCount || score <= -5.5) continue;
    fprintf(f, "%s\t%.4f\t%u\t%u\n", text(whole).c_str(), score, bestCount, bestClean);
    kept++;
  }
  fclose(f);
  fprintf(stderr, "%zu pairs kept\n", kept);
  return 0;
}

int pack(const char* from, const char* to, u32 least) {
  // octagram 的编码：一个字两个字节，低字节是 0 时前面补 0xe1
  auto encode = [](const char* s) {
    string out;
    for (auto p = reinterpret_cast<const unsigned char*>(s); *p; p += 3) {
      int c = decode(p);
      if (c < 0x4000 || c >= 0xa000) return string();
      if (!(c & 255)) out += char(0xe1);
      out += char((c >> 8) + 64);
      if (c & 255) out += char(c & 255);
    }
    return out;
  };
  char line[512];
  vector<std::pair<string, int>> rows;
  FILE* f = open(from, "r");
  // 引擎拿几种长度的前文各查一次、取最高分，所以分不比「少看一个字」高的长搭配留着也用不上
  std::unordered_map<string, double> shorter;
  while (fgets(line, sizeof line, f)) {
    char* score = strchr(line, '\t');
    if (score - line > 12) continue;
    *score++ = 0;
    if (u32(atoi(strchr(score, '\t') + 1)) >= least) shorter[line] = atof(score);
  }
  rewind(f);
  while (fgets(line, sizeof line, f)) {
    char* score = strchr(line, '\t');
    *score++ = 0;
    u32 count = atoi(strchr(score, '\t') + 1);
    double s = atof(score) + kPackShift;
    if (s < kPackMin || count < least) continue;
    if (strlen(line) >= 12) {
      auto x = shorter.find(line + 3);
      if (x != shorter.end() && s - kPackShift <= x->second + kSpare) continue;
    }
    double grain = count < kCommon ? kRareGrain : kGrain;
    string k = encode(line);
    if (!k.empty()) rows.push_back({k, std::max(0, int(llround(llround((std::min(s, kScoreMax) + 14) / grain) * grain * 10000)))});
  }
  fclose(f);
  std::sort(rows.begin(), rows.end());
  rows.erase(std::unique(rows.begin(), rows.end(), [](auto& a, auto& b) { return a.first == b.first; }), rows.end());
  vector<const char*> keys;
  vector<int> values;
  for (auto& [k, v] : rows) { keys.push_back(k.c_str()); values.push_back(v); }
  Darts::DoubleArray trie;
  if (trie.build(keys.size(), keys.data(), nullptr, values.data())) return 1;
  struct { char format[32]; u32 checksum, size, offset; } head = {};
  strcpy(head.format, "Rime::Grammar/1.0");
  head.size = trie.size();
  head.offset = 4;
  f = open(to, "wb");
  fwrite(&head, sizeof head, 1, f);
  fwrite(trie.array(), 1, trie.total_size(), f);
  fclose(f);
  fprintf(stderr, "%zu rows, %.1f MB\n", rows.size(), trie.total_size() / 1e6);
  return 0;
}

}  // namespace

/// seen <vocab.tsv> 语料... ：每个二到五字的词单独成句的次数、在原文里连着出现的次数（不切词）
int seen(int argc, char** argv) {
  vector<string> words;
  FILE* f = open(argv[2], "r");
  char* line = nullptr;
  size_t cap = 0;
  while (getline(&line, &cap, f) > 0) {
    string w(line, strcspn(line, "\t\n"));
    if (w.size() % 3 == 0 && w.size() >= 6 && w.size() <= 15) words.push_back(w);
  }
  free(line);
  fclose(f);
  std::sort(words.begin(), words.end());
  words.erase(std::unique(words.begin(), words.end()), words.end());
  std::unordered_map<std::string_view, int> id;
  for (size_t i = 0; i < words.size(); i++) id[words[i]] = int(i);
  vector<std::atomic<int>> alone(words.size()), times(words.size());
  for (int a = 3; a < argc; a++) {
    string text;
    f = open(argv[a], "r");
    char buf[1 << 16];
    for (size_t n; (n = fread(buf, 1, sizeof buf, f)) > 0;) text.append(buf, n);
    fclose(f);
    const int parts = 8;
    vector<std::thread> pool;
    for (int k = 0; k < parts; k++) pool.emplace_back([&, k] {
      size_t b = text.size() * k / parts, e = text.size() * (k + 1) / parts;
      if (b) b = text.find('\n', b - 1) + 1;
      while (b < e && b < text.size()) {
        const size_t end = std::min(text.find('\n', b), text.size());
        const std::string_view l(text.data() + b, end - b);
        if (auto i = id.find(l); i != id.end()) alone[i->second]++;
        for (size_t p = 0; p + 6 <= l.size(); p += 3)
          for (size_t m = 6; m <= 15 && p + m <= l.size(); m += 3)
            if (auto i = id.find(l.substr(p, m)); i != id.end()) times[i->second]++;
        b = end + 1;
      }
    });
    for (auto& t : pool) t.join();
  }
  for (size_t i = 0; i < words.size(); i++)
    if (times[i]) printf("%s\t%d\t%d\n", words[i].c_str(), alone[i].load(), times[i].load());
  return 0;
}

int main(int argc, char** argv) {
  string mode = argc > 1 ? argv[1] : "";
  if (mode == "clauses" && argc == 2) return clauses();
  if (mode == "fit" && argc >= 6) return fit(argc, argv);
  if (mode == "seen" && argc >= 4) return seen(argc, argv);
  if (mode == "pack" && (argc == 4 || argc == 5)) return pack(argv[2], argv[3], argc == 5 ? atoi(argv[4]) : kMinPair);
  fprintf(stderr, "用法见文件头\n");
  return 2;
}
