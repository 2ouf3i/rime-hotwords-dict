# Corpus-based Chinese weights, phrase model and continuations, December 27, 2026

Chinese dictionary 17be16fc replaces hand-assigned candidate weights with weights derived from word counts. It keeps every word of 5da846e1 except one corrected reading (还没入住) and adds 2,835 everyday phrases, listed in [additions.tsv](additions.tsv). The main table has 939,951 entries and the auxiliary table 981,641.

The Simplified Chinese phrase model (7ba5659b) is new. It is built by Ninan from word pair and triple counts and does not contain data from the earlier zh-hans-t-essay-bgw-compact.gram. The continuation table (1ff3ab82) has 83,000 keys and 385,784 ordered pairs. The nine-key index (01651aa7) is regenerated for the new main table with 44,825 readings.

## Sources

- Word forms and readings: [rime-ice 31ab2d1](https://github.com/iDvel/rime-ice/tree/31ab2d1b4d0b12e94ec7346d9994998c4b02ff25) (GPL-3.0) and the Ninan inputs of [5da846e1](../2026-12-20-ranked/README.md), with their credits.
- Counts only, no sentences are included: [LCCC](https://github.com/thu-coai/CDial-GPT), Wang et al., "A Large-Scale Chinese Short-Text Conversation Dataset", NLPCC 2020, and OpenSubtitles 2024 from [OPUS](https://opus.nlpl.eu/), Lison and Tiedemann, LREC 2016, with subtitles from [opensubtitles.org](http://www.opensubtitles.org/).

No personal input, learning data or third-party application data is used for the counts. The tables, model and scripts are distributed under [GPL v3](../../LICENSE). See [NOTICE](../../NOTICE.md).

## Rebuild

The two dictionary tables are plain text and can be edited directly. The scripts in [tools](tools) regenerate the weights, the model and the continuation table from the corpora, which have to be obtained from their publishers.

~~~sh
cd tools
clang++ -std=c++17 -O2 -I/path/to/darts train.cpp -o train
python3 lccc.py --large lccc_large.jsonl.gz held-out.txt | ./train clauses > large.txt
python3 lccc.py lccc-base/ | ./train clauses | python3 only_new.py large.txt > base.txt
zcat zh_CN.txt.gz | ./train clauses | python3 subtitles.py held-out.txt > subtitles.txt
python3 vocab.py live vocab.tsv
./train fit spelling.tsv vocab.tsv out large.txt base.txt subtitles.txt
./train seen vocab.tsv large.txt base.txt subtitles.txt > out/seen.tsv
python3 weights.py live out/unigram.tsv out out/seen.tsv draft
./train pack out/gram.tsv out/common.gram 6
python3 next_words.py out/next.tsv out/unigram.tsv next_word.tsv out/next_word.tsv
~~~

`live` holds the three source tables of the previous release and `draft` the two tables to keep first choices from. `needed.cpp` selects which rare pairs are kept in the model; it needs the table compiled by librime 1.16.1 and libmarisa. To rebuild the nine-key index, copy `tools/t9-chat-words.txt` over `backend/dict/t9-chat-words.txt` in the [December 20 toolchain](../2026-12-20-ranked/toolchain) and run `node scripts/gen-t9-completions.mjs --dictionary hotwords.dict.yaml --out t9_completions.tsv` there. The result matches [files/t9_completions.tsv](files/t9_completions.tsv).

## Files

| File | SHA-256 |
|---|---|
| hotwords.dict.yaml | `3db17e3ca7ff315b5750175c3eefb6c2b2aa1bd354e6a57acf8c4e65bfa60fca` |
| hotwords_auto.dict.yaml | `d4ad6e77453cd547a1252118a15396424f92b32f4499501cda6e1bc43f26fcf8` |
| ninan_grammar.gram | `7ba5659b71bad5ed78121929016a3df59340314371f1f0deab9ff0f042690e5e` |
| next_word.tsv | `1ff3ab8259e11ed670aee38d835eab296c711ea62458e99329092b7a9444d878` |
| t9_completions.tsv | `01651aa787588c43ff261ca7357287763464af5d2c11fbc23d467acdbe8cb9ca` |

The first four are attached to the [release](https://github.com/2ouf3i/rime-hotwords-dict/releases/tag/dict-17be16fc).
