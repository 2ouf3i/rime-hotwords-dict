#!/usr/bin/env bash
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
OUT="${1:?Usage: reproduce-t9.sh NEW_OUTPUT_DIR REVIEWED_MAIN_DICT (Node22+, OpenCC)}"
MAIN="${2:?Supply the exact 02098136 main dictionary, reproduced by scripts/reproduce-02098136.sh}"
mkdir -p "$OUT"; OUT="$(cd "$OUT" && pwd)"; MAIN="$(cd "$(dirname "$MAIN")" && pwd)/$(basename "$MAIN")"
node -e 'const f=require("fs"),h=require("crypto");if(h.createHash("sha256").update(f.readFileSync(process.argv[1])).digest("hex")!=="d37930b57d666725e205f3f2b9771b6fe49d86238afc5b64b95e6dee9e55578b")throw Error("Main SHA mismatch")' "$MAIN"
cd "$HERE/../2026-12-19-ranking/toolchain"
node scripts/gen-t9-completions.mjs --dictionary "$MAIN" --out "$OUT/t9_completions.tsv"
cmp "$OUT/t9_completions.tsv" "$HERE/files/t9_completions.tsv"
echo 'Exact T9 data reproduction verified.'
