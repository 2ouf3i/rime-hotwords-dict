# Chinese dictionary update, 2026-12-13

This update adds 1,277 word forms, adjusts the ranking of 22,100 existing words and adds 1,755 public next-word pairs. The nine-key index is bound to the reviewed main dictionary. The source inputs retain the existing attribution in NOTICE.md and sentence-attribution.tsv. Additional word forms were checked against CC-CEDICT, SUBTLEX-CH and the public Sogou food and travel packs (15201 and 15183), and twelve more Sogou packs listed in [the sources](sources.tsv). Ninan assigned the weights and edited the next-word suggestions.

Use rime-ice commit `88bf44d41b4f33ed2578b896e9d9606b572f7592`. From the repository root run `bash scripts/reproduce-8ea2b6c8.sh /path/to/rime-ice/cn_dicts /tmp/fresh-main`. From this directory run `bash reproduce-next.sh /path/to/rime-ice /tmp/fresh-next`. For nine-key data, install Node and OpenCC, run `npm ci --prefix toolchain/backend` and then `bash reproduce-t9.sh /tmp/fresh-t9 /tmp/fresh-main/out/hotwords.dict.yaml`. Each command verifies the resulting bytes.

[Food dictionary](https://pinyin.sogou.com/dict/detail/index/15201) · [Travel dictionary](https://pinyin.sogou.com/dict/detail/index/15183) · [CC-CEDICT](https://www.mdbg.net/chinese/dictionary?page=cedict) · [SUBTLEX-CH](https://doi.org/10.1371/journal.pone.0010729)
