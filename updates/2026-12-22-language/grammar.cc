// Compile with Darts-clone shipped with librime 1.16.1. Existing encoded keys
// and fixed-point log counts stay bit-identical. Only raise the listed weights.
#include <darts.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;
using Unit = Darts::Details::DoubleArrayUnit;
struct Header {
  char format[32];
  uint32_t checksum, count, offset;
};
static_assert(sizeof(Header) == 44 && sizeof(Unit) == 4);
using Items = vector<pair<string, int>>;
void check(bool v) {
  if (!v) throw runtime_error("invalid grammar or delta");
}
struct Reader {
  Header header;
  vector<Unit> a;
  explicit Reader(const char* path) {
    ifstream in(path, ios::binary);
    in.read((char*)&header, 44);
    check(in && !memcmp(header.format, "Rime::Grammar/1.0", 17) &&
          header.offset == 4 && header.checksum == 0 && header.count > 0 &&
          header.count < (1u << 25));
    a.resize(header.count);
    in.read((char*)a.data(), a.size() * 4);
    check(in && in.peek() == EOF);
  }
  template <typename F>
  void for_each(F&& emit) const {
    string key;
    auto walk = [&](auto&& self, size_t n) -> void {
      check(n < a.size() && key.size() <= 64);
      size_t base = n ^ a[n].offset();
      check((base | 255) < a.size());
      if (a[n].has_leaf()) emit(key, a[base].value());
      for (unsigned i = 1; i <= 255; i++) {
        size_t child = base ^ i;
        if (a[child].label() == i) {
          key.push_back(char(i));
          self(self, child);
          key.pop_back();
        }
      }
    };
    walk(walk, 0);
  }
};
// Octagram grammar::encode for the U+4000..U+9FFF subset. Reject everything
// else.
string encode(const string& s) {
  string out;
  if (s.size() > 1 && s.back() == char(36))
    return encode(s.substr(0, s.size() - 1)) + char(36);
  check(!s.empty() && s.size() % 3 == 0 && s.size() <= 18);
  for (size_t i = 0; i < s.size(); i += 3) {
    const auto* p = reinterpret_cast<const unsigned char*>(s.data() + i);
    check((p[0] & 240) == 224 && (p[1] & 192) == 128 && (p[2] & 192) == 128);
    unsigned c = ((p[0] & 15) << 12) | ((p[1] & 63) << 6) | (p[2] & 63);
    check(c >= 0x4000 && c < 0xa000);
    if (!(c & 255)) out += char(0xe1);
    out += char((c >> 8) + 64);
    if (c & 255) out += char(c & 255);
  }
  return out;
}
int main(int argc, char** argv) {
  check(argc == 4);
  Reader src(argv[1]);
  map<string, int> changes;
  ifstream delta(argv[2]);
  string k;
  double score;
  while (delta >> k >> score) {
    check(isfinite(score) && score >= -6 && score <= 4);
    check(changes
              .emplace(encode(k),
                       int(llround((score + (k.back() == char(36) ? 20 : 14)) *
                                   10000)))
              .second);
  }
  check(delta.eof() && !changes.empty());
  Items seq;
  seq.reserve(8000000);
  size_t existing = 0, updated = 0, added = 0;
  auto curr = changes.begin();
  src.for_each([&](const string& key, int val) {
    ++existing;
    while (curr != changes.end() && curr->first < key) {
      seq.push_back(*curr++);
      ++added;
    }
    if (curr != changes.end() && curr->first == key) {
      if (val < curr->second) {
        ++updated;
        val = curr->second;
      }
      ++curr;
    }
    seq.emplace_back(key, val);
  });
  while (curr != changes.end()) {
    seq.push_back(*curr++);
    ++added;
  }
  vector<const char*> keys;
  vector<int> vals;
  for (auto& kv : seq) {
    keys.push_back(kv.first.c_str());
    vals.push_back(kv.second);
  }
  Darts::DoubleArray trie;
  check(!trie.build(keys.size(), keys.data(), nullptr, vals.data()));
  Header h = src.header;
  h.count = trie.size();
  ofstream out(argv[3], ios::binary);
  out.write((char*)&h, 44);
  out.write((char*)trie.array(), trie.total_size());
  out.close();
  check(out.good());
  Reader dst(argv[3]);
  size_t i = 0;
  dst.for_each([&](const string& key, int v) {
    check(i < seq.size() && seq[i].first == key && seq[i].second == v);
    ++i;
  });
  check(i == seq.size());
  cout << "original " << existing << " raised " << updated << " added " << added
       << " verified " << i << endl;
}
