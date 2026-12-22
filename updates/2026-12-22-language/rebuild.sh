#!/bin/bash
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
ice=${1:?rime-ice cn_dicts directory}
model=${2:?zh-hans-t-essay-bgw-compact.gram}
includes=${3:?librime 1.16.1 include directory}
out=${4:?empty output directory}
mkdir -p "$out"
check() { test "$(shasum -a 256 "$1" | cut -c1-64)" = "$2" || { echo "unexpected checksum for $1" >&2; exit 1; }; }
check "$model" d3cb2438c1fdcd6a855dd6ca8f5c1060a29273c6b64c2c2c69af67cd71b6aa7e
"${CXX:-c++}" -std=c++17 -O2 -I"$includes" "$here/grammar.cc" -o "$out/grammar"
"$out/grammar" "$model" "$here/joins.tsv" "$out/ninan_grammar.gram"
check "$out/ninan_grammar.gram" 9f10fe3febe8b46ba0c92813e63f5228947c3c71e518be6f24c193b54d712f75
node "$here/build-next-word-table.mjs" --in "$ice" --builtin "$here/../../vendor/pinyin_simp.dict.yaml" --ref 31ab2d1b4d0b12e94ec7346d9994998c4b02ff25 --everyday "$here/next-word-everyday.txt" --blocklist "$here/next-word-blocklist.txt" --golden "$here/next-word-golden.txt" --out "$out/next"
check "$out/next/next_word.tsv" 4f792f8f1da8bfc36981d12e55e0d4eed2fc924a9079209fe7d205b4571eb132
