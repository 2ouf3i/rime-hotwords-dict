# Question-and-answer text added to the corpus counts, January 2, 2027

Chinese dictionary 358604ec has the same words and readings as [7347ac5a](../2027-01-02-characters/README.md). Only candidate weights change: 438,627 of the 944,644 rows of the main table and 533,908 of the 981,641 rows of the auxiliary table. The rare characters added by 7347ac5a keep their weight and still sort last, and the recent words it added do not drop below the weight they had.

The Simplified Chinese phrase model (8131a698) is rebuilt from the enlarged counts and has about the same size as before. The continuation table (1ff3ab82) is the same file as before. The nine-key index is regenerated for the new main table. Its words and order are unchanged, only the checksums in its header differ.

## Sources

- Word forms, readings and credits: all sources of [7347ac5a](../2027-01-02-characters/README.md).
- Counts only, no sentences are included: LCCC and OpenSubtitles 2024 as in the [December 27 update](../2026-12-27-corpus/README.md), plus one line in four of the training text of baike2018qa and webtext2019zh from [NLP Chinese Corpus](https://github.com/brightmart/nlp_chinese_corpus) (MIT), Bright Xu, "NLP Chinese Corpus: Large Scale Chinese Corpus for NLP", 2019, [doi:10.5281/zenodo.3402023](https://doi.org/10.5281/zenodo.3402023). The counts cover 383 million words, 112 million of them from the two question-and-answer sets.

No personal input, learning data or third-party application data is used for the counts. The tables, model and scripts are distributed under [GPL v3](../../LICENSE). See [NOTICE](../../NOTICE.md).

## Rebuild

The files in [tools](tools) replace or extend the tools of the [December 27 update](../2026-12-27-corpus/tools); `weights.py` reads `new-words.tsv`, the list of the [January 2 additions](../2027-01-02-characters/README.md). The other tools are unchanged. The corpora have to be obtained from their publishers.

~~~sh
python3 -I qa.py baike_qa_train.json | ./train clauses | python3 subtitles.py held-out.txt 10 > baike.txt
python3 -I qa.py web_text_zh_train.json | ./train clauses | python3 subtitles.py held-out.txt 10 > webtext.txt
cat baike.txt webtext.txt | awk 'NR % 4 == 0' > qa25.txt
python3 vocab.py live vocab.tsv
./train fit spelling.tsv vocab.tsv out large.txt base.txt subtitles.txt qa25.txt
./train seen vocab.tsv large.txt base.txt subtitles.txt qa25.txt > out/seen.tsv
python3 weights.py live out/unigram.tsv out out/seen.tsv draft
./train pack out/gram.tsv out/common.gram 6
./needed ninan_pinyin.table.bin out/common.gram live/pinyin_simp.dict.yaml out/hotwords.dict.yaml < out/gram.tsv > out/kept.tsv
./train pack out/kept.tsv out/ninan_grammar.gram 5
~~~

`large.txt`, `base.txt` and `subtitles.txt` are made as in the December 27 update. `live` holds the tables of 7347ac5a with the weights their rows had before the December 27 recount, and `draft` holds the two tables of 7347ac5a, from which first choices are kept. Starting again from weights that were already recomputed once makes formal words lose ground twice. The last number of the final `pack` keeps pairs seen at least five times, so that the model stays near 55 MB with the larger corpus. The nine-key index is rebuilt with the [December 20 toolchain](../2026-12-20-ranked/toolchain) from the new main table, as before.

## Files

| File | SHA-256 |
|---|---|
| hotwords.dict.yaml | `df1868950a913155599a3826e33db9ae859926fb2979fb5c24773c032687cda2` |
| hotwords_auto.dict.yaml | `1764778934a4b74805f592df45b5e17aa0f87527d4e69a8ed28879f05ab79a4c` |
| ninan_grammar.gram | `8131a698154bfcb21a059119f5f81d1e1215ea2c6b72666576e15aae7b0f78d4` |
| t9_completions.tsv | `248cca56f5471616e5cd246581c8d1f4b7e6602cb5379dc9e74e4412beca5052` |

The first three are attached to the [release](https://github.com/2ouf3i/rime-hotwords-dict/releases/tag/dict-358604ec). The continuation table is attached to [dict-17be16fc](https://github.com/2ouf3i/rime-hotwords-dict/releases/tag/dict-17be16fc).
