# Everyday Chinese expressions and nine-key initials

Ninan added 955 word–reading pairs for home repairs, travel, meals, delivery and other everyday situations. Ninan editors prepared the expressions and checked readings and candidate ranks. All previous readings and weights are retained. The paired index adds preferences for 121 initial abbreviations and preserves three lexemes at the selection cutoff. Existing attributions and the GPL-3.0 terms apply to the Chinese dictionary.

From the repository root, run `bash scripts/reproduce-8641ad40.sh PINNED_CN_DICTS NEW_OUTPUT` to reproduce the main and auxiliary tables, release manifest and calibration report. The pinned rime-ice revision is 927e1cf1d3eeb9bf4be85e3f684dba4dd485b6f6.

With Node 22 or later and OpenCC installed, run `npm ci --prefix updates/2026-12-01-household-and-initials/toolchain/backend`, then `bash updates/2026-12-01-household-and-initials/reproduce.sh T9_OUTPUT NEW_OUTPUT/out/hotwords.dict.yaml`. The script checks the main dictionary digest and verifies the nine-key output byte for byte.
