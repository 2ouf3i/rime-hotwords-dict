# Rare characters and recent words, January 2, 2027

Chinese dictionary 7347ac5a only adds to [17be16fc](../2026-12-27-corpus/README.md). No existing word, reading or weight changes. The main table grows from 939,951 to 944,644 entries. The auxiliary table, the phrase model and the continuation table are the same files as before.

[additions.tsv](additions.tsv) lists every added row:

- 4,583 readings of 4,045 characters that neither table had, such as 囍. They come from the large character table (cn_dicts/41448) of [rime-ice 31ab2d1](https://github.com/iDvel/rime-ice/tree/31ab2d1b4d0b12e94ec7346d9994998c4b02ff25), limited to the basic CJK block and to syllables the tables already use. They carry the lowest weight and sort after every other character of the same sound. Fourteen of them are raised a little.
- 110 recent words, chosen by Ninan.

The nine-key index is regenerated for the new main table. Its words and order are unchanged, only the checksums in its header differ.

## Sources

- [rime-ice 31ab2d1](https://github.com/iDvel/rime-ice/tree/31ab2d1b4d0b12e94ec7346d9994998c4b02ff25) (GPL-3.0). Its large character table takes characters from Unihan and readings from the zdic list of [pinyin-data](https://github.com/mozillazg/pinyin-data).
- All sources and credits of [17be16fc](../2026-12-27-corpus/README.md).

No personal input, learning data or third-party application data is used. The tables and scripts are distributed under [GPL v3](../../LICENSE). See [NOTICE](../../NOTICE.md).

## Rebuild

~~~sh
cd tools
python3 extras.py live/hotwords.dict.yaml pinyin_simp.dict.yaml cn_dicts/41448.dict.yaml hotwords.dict.yaml
~~~

`live` holds the tables of 17be16fc and `pinyin_simp.dict.yaml` is the base table of the [December 20 toolchain](../2026-12-20-ranked/toolchain). The nine-key index is rebuilt with that toolchain from the new main table.

## Files

| File | SHA-256 |
|---|---|
| hotwords.dict.yaml | `dacea4a61fc702314e5b71371522bdab0b92232bd1e2fb2e7bc1652c4f2cd905` |
| hotwords_auto.dict.yaml | `d4ad6e77453cd547a1252118a15396424f92b32f4499501cda6e1bc43f26fcf8` |
| t9_completions.tsv | `fbe2ed435a294b294a5566eda99e585e51ee10723db05f79e61697b44c2521c6` |

The two dictionary tables are attached to the [release](https://github.com/2ouf3i/rime-hotwords-dict/releases/tag/dict-7347ac5a). The phrase model and the continuation table are attached to [dict-17be16fc](https://github.com/2ouf3i/rime-hotwords-dict/releases/tag/dict-17be16fc).
