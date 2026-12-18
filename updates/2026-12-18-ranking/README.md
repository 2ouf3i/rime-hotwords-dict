# Chinese candidate ranking update, 2026-12-18

The Chinese dictionary 507ba586 adjusts weights for 990 existing words. The paired nine-key table adjusts another 21 existing entries. The full dictionary contains 936,532 readings. The auxiliary dictionary, public continuations and other languages are unchanged.

Ninan assigned editorial weights after reviewing candidate competition. Frequency checks used [SUBTLEX-CH](https://doi.org/10.1371/journal.pone.0010729), [Jieba](https://github.com/fxsjy/jieba) and public Chinese examples from [Tatoeba](https://tatoeba.org/) (CC BY 2.0 FR). The inherited source lists and sentence credits are in the [December 16 update](../2026-12-16-daily-phrases/README.md) and [NOTICE](../../NOTICE.md).

## Rebuild

Use the cn_dicts directory from [rime-ice revision 31ab2d1](https://github.com/iDvel/rime-ice/tree/31ab2d1b4d0b12e94ec7346d9994998c4b02ff25/cn_dicts), Node 22 or later and OpenCC. From the repository root, use fresh output paths and run the following commands.

```sh
bash scripts/reproduce-507ba586.sh /path/to/rime-ice/cn_dicts /tmp/ranking-main
cd updates/2026-12-18-ranking
npm ci --prefix toolchain/backend --ignore-scripts
bash reproduce-t9.sh /tmp/ranking-nine /tmp/ranking-main/out/hotwords.dict.yaml
```

The scripts verify pinned inputs, dictionary bytes and the main dictionary digest used to build the nine-key index. The T9 generator checks spellings and readings against the reviewed dictionary and derives rankings from its own input tables.
