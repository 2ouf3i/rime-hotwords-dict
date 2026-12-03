# Chinese continuations and nine-key initials, 2026-12-04

The public continuation table has 74,832 prefixes and 189,260 prefix–continuation pairs. The nine-key table has 25,391 lexemes. The two changes use Chinese dictionary `14da2a7f`. Inputs include Ninan's reviewed daily phrases, the Apache-licensed base and rime-ice under GPL-3.0. See the repository LICENSE and NOTICE.md.

To reproduce the continuation table, run `bash reproduce-next.sh /path/to/rime-ice /tmp/new-next-output` from this directory. Check out upstream revision `927e1cf1d3eeb9bf4be85e3f684dba4dd485b6f6` first.

For nine-key data, use Node 22 or later and OpenCC. Run `npm ci --prefix toolchain/backend`, then `bash reproduce-t9.sh /tmp/new-t9-output /path/to/hotwords.dict.yaml`. The frozen Chinese input is available in the [14da2a7f release](https://github.com/2ouf3i/rime-hotwords-dict/releases/tag/dict-14da2a7f). Both scripts verify the generated data. Exact file digests and counts are in resources.json.
