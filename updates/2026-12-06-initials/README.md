# Everyday conversation Chinese, continuations and nine-key initials

This release adds 11 word–reading entries, improves the initials rankings of 701 words and adjusts the weight of one existing entry in the automatic-reading dictionary. The public continuation table contains 75,902 contexts and 191,079 continuations. The nine-key table contains 27,839 lexemes. Editorial weights describe Ninan's ordering.

Build the Chinese tables with `scripts/reproduce-0146b1be.sh /path/to/rime-ice/cn_dicts /tmp/fresh-main` from the repository root. Use the fixed rime-ice revision `927e1cf1d3eeb9bf4be85e3f684dba4dd485b6f6`.

From this directory, run `bash reproduce-next.sh /path/to/rime-ice /tmp/fresh-next`. For nine-key data, install Node 22 or newer and OpenCC, run `npm ci --prefix toolchain/backend`, and run `bash reproduce-t9.sh /tmp/fresh-t9 /tmp/fresh-main/out/hotwords.dict.yaml`. All three scripts verify the output. See the repository NOTICE.md for source attribution.
