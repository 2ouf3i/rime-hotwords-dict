# Everyday conversation Chinese, continuations and nine-key initials

This release adds 1,008 word–reading entries across the reviewed batches and the current public hotword list. The public continuation table contains 75,263 contexts and 189,988 continuations. The nine-key table contains 26,580 lexemes. Editorial weights describe Ninan's ordering.

Build the Chinese tables with `scripts/reproduce-250d8b97.sh /path/to/rime-ice/cn_dicts /tmp/fresh-main` from the repository root. Use the fixed rime-ice revision `927e1cf1d3eeb9bf4be85e3f684dba4dd485b6f6`.

From this directory, run `bash reproduce-next.sh /path/to/rime-ice /tmp/fresh-next`. For nine-key data, install Node 22 or newer and OpenCC, run `npm ci --prefix toolchain/backend`, and run `bash reproduce-t9.sh /tmp/fresh-t9 /tmp/fresh-main/out/hotwords.dict.yaml`. All three scripts verify the output. See the repository NOTICE.md for source attribution.
