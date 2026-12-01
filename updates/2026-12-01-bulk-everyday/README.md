# Everyday Chinese phrases and nine-key initials

The Chinese dictionary adds 1,140 word–reading pairs and adjusts 19 weights for everyday travel, shopping, meals and work. The nine-key index adds 85 reviewed initial abbreviations and retains 22 entries at their previous weights near the selection cutoff. Vocabulary was checked against local WeType and Doubao references, with Sogou Wubi spelling corroboration in the first batch. Ninan assigned the editorial weights. The full Chinese dictionary follows GPL-3.0 and the existing attribution in NOTICE.md.

Run `bash scripts/reproduce-4f87a7c9.sh PINNED_CN_DICTS NEW_OUTPUT` from the repository root to verify the Chinese manifest, main and auxiliary dictionaries, and calibration report. The pinned rime-ice commit is 927e1cf1d3eeb9bf4be85e3f684dba4dd485b6f6.

For the paired index, use Node 22 or later and OpenCC. Install the pinned dependencies with `npm ci --prefix updates/2026-12-01-bulk-everyday/toolchain/backend`, then run `bash updates/2026-12-01-bulk-everyday/reproduce.sh T9_OUTPUT NEW_OUTPUT/out/hotwords.dict.yaml`. The script checks the exact main dictionary and compares the generated nine-key file with the release.
