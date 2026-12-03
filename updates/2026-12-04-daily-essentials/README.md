# Everyday Chinese phrases, continuations and nine-key initials

This release adds 543 word–reading entries. The public continuation table contains 74,992 contexts and 189,606 continuations. The nine-key table contains 25,649 lexemes. Editorial weights describe Ninan's ordering. They are not user frequency measurements.

Build the Chinese tables with `scripts/reproduce-2a2cb520.sh /path/to/rime-ice/cn_dicts /tmp/fresh-main` from the repository root. Use the fixed rime-ice revision `927e1cf1d3eeb9bf4be85e3f684dba4dd485b6f6`.

From this directory, run `bash reproduce-next.sh /path/to/rime-ice /tmp/fresh-next`. For nine-key data, install Node 22 or newer and OpenCC, run `npm ci --prefix toolchain/backend`, and run `bash reproduce-t9.sh /tmp/fresh-t9 /tmp/fresh-main/out/hotwords.dict.yaml`. All three scripts verify the output. The LICENSE and NOTICE.md files document the sources.
