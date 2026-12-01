# Short conversations, household supplies and nine-key initials

Ninan added 978 word–reading pairs for short conversations, kitchen supplies, pet care, transport and other everyday situations. Ninan editors prepared the expressions and checked readings and candidate ranks. All previous readings and weights are retained. The paired index adds preferences for 411 initial abbreviations. On clean iOS and Android replays, 236 offers 本 and then 吃饭吗, and 24432662 offers 吃饭吗 ahead of 吃到哪. Existing attributions and the GPL-3.0 terms apply to the Chinese dictionary.

From the repository root, run `bash scripts/reproduce-14da2a7f.sh PINNED_CN_DICTS NEW_OUTPUT` to reproduce the main and auxiliary tables, release manifest and calibration report. The pinned rime-ice revision is 927e1cf1d3eeb9bf4be85e3f684dba4dd485b6f6.

With Node 22 or later and OpenCC installed, run `npm ci --prefix updates/2026-12-01-short-chat-and-supplies/toolchain/backend`, then `bash updates/2026-12-01-short-chat-and-supplies/reproduce.sh T9_OUTPUT NEW_OUTPUT/out/hotwords.dict.yaml`. The script checks the main dictionary digest and verifies the nine-key output byte for byte.
