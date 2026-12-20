#!/usr/bin/env bash
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
UPSTREAM="$(cd "${1:?Supply McBopomofo Source/Data}" && pwd)"
OUT="${2:?Supply a new output directory}"
mkdir "$OUT"
OUT="$(cd "$OUT" && pwd)"
cd "$HERE/toolchain"
node scripts/zhuyin/build-zhuyin-dict.mjs --src "$UPSTREAM" --out "$OUT/ninan_zhuyin.dict.yaml" --commit be6564acad6c4d3265c34a2e1a872d80f9db6068 --phrases backend/dict/multilingual/zhuyin-20261101.tsv --chat backend/dict/multilingual/zhuyin-chat.tsv
cmp "$OUT/ninan_zhuyin.dict.yaml" "$HERE/files/ninan_zhuyin.dict.yaml"
echo 'Exact Zhuyin data reproduction verified.'
