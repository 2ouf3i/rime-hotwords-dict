# Ninan Rime dictionary data

See the [January 2 corpus update](updates/2027-01-02-qa-corpus/README.md) for Chinese dictionary 358604ec, which recomputes the weights and the phrase model of 7347ac5a with question-and-answer text added to the counts.

See the [January 2 update](updates/2027-01-02-characters/README.md) for Chinese dictionary 7347ac5a, which adds rare characters and recent words to 17be16fc.

See the [December 27 update](updates/2026-12-27-corpus/README.md) for Chinese dictionary 17be16fc, its phrase model, continuations and nine-key index.

See the [December 20 update](updates/2026-12-20-ranked/README.md) for Chinese dictionary 5da846e1, the paired nine-key index and Zhuyin.

See the [December 19 evening update](updates/2026-12-19-evening/README.md) for Chinese dictionary 02098136 and its paired nine-key index.

Chinese dictionary 789f4306, nine-key rankings and next-word suggestions are documented in the [December 19 update](updates/2026-12-19-ranking/README.md).

Chinese dictionary `507ba586` and its paired nine-key candidate rankings are documented in the [December 18 update](updates/2026-12-18-ranking/README.md).

Chinese dictionary `b608104c`, nine-key rankings and public next words are documented in [the December 16 daily phrases update](updates/2026-12-16-daily-phrases/README.md).

Chinese dictionary `5e143486`, nine-key rankings and public next words are documented in [the December 13 initials and daily phrases update](updates/2026-12-13-initials-daily/README.md).

Chinese dictionary `8ea2b6c8`, nine-key rankings and public next words are documented in [the December 13 follow-up](updates/2026-12-13-sogou-12/README.md).

Chinese dictionary `7db394ef`, nine-key rankings and public next words are documented in [the December 13 update](updates/2026-12-13-common-word-ranking/README.md).

## Main dictionary 268d6127 (2026-10-22)

Adds 1,014 reviewed word forms and everyday expressions, and adjusts 12 existing word-and-reading weights relative to 56e65d82. Coverage focuses on conversational coordination, travel and parcels, and work/document confirmations. The main table has 900,730 entries; the auto-reading table remains byte-for-byte unchanged at 981,641 entries. Including the legacy dictionary, there are 1,889,344 distinct word forms and 7,543 formal expansion entries.

```bash
bash scripts/reproduce-268d6127.sh /path/to/pinned-rime-ice /path/to/new-output
```

Frozen inputs and the existing frozen builder reproduce exact main/auto/manifest bytes. Of 1,030 curated forms, 2 reading and 14 context/completeness cases were held; Ninan assigned the final weights and 46 collision caps independently. Native Mac engine regression used 68,390 full-pinyin and 53,619 nine-key inputs, identical schemas, emoji and Octagram resources, and isolated synthetic learning data. All 1,014 new targets appear within eight candidates in both schemas. No tested existing first-choice/top-eight/top-fifty target was lost; one within-top-eight position moved down in each schema. These are development/regression targets, not independent user accuracy. Existing learning survives table replacement/recompilation and new-word learning survives process restart. Fixed-sentence mean changes were +2.498 and -9.797 microseconds per key; the nine-key count over 16ms changed from 127 to 128 out of 2,672 measured keys. These are computer measurements, not phone timing. No new client queries or algorithms are introduced. Next-word ad8c9c82, emoji and language models retain their previous releases; no phone installation or loading is claimed.

## Main dictionary 56e65d82 (2026-10-22)

Adds 547 reviewed everyday expressions relative to the last reproducible public release 070245a7, retaining all its word/readings and weights. The main table has 899,716 entries; the auto-reading table also includes two newly accepted public admin hotwords, reaching 981,641 entries. Including the legacy dictionary there are 1,888,330 distinct word forms, with 6,529 formal expansion entries.

```bash
bash scripts/reproduce-56e65d82.sh /path/to/pinned-rime-ice /path/to/new-output
```

The 550 manually selected expressions were checked against existing locally decoded reference observations; 3 reading disagreements were held. Final weights are independently assigned, with 29 collision caps preserving existing first choices. Native engine regression used 64,735 full-pinyin and 50,567 nine-key inputs with identical current schemas and emoji/Octagram resources. All 547 new targets appear within eight candidates in both schemas. Tested existing first choices and top-eight/top-fifty targets were retained; two within-top-eight positions changed in each schema. These are development/regression targets, not independent user accuracy. Existing learning survives the update, and new-word learning survives process restart in isolated synthetic databases. No client algorithm or phone installation is included. Public next-word uses the already published ad8c9c82 release; emoji and language models retain their prior releases.


## Main dictionary 070245a7 (2026-10-19)

Adds 973 reviewed word forms covering everyday items, food, care, work documents and equipment, and raises 9 existing word-and-reading weights relative to e448d8f1. These include specialist terms, not a claim that every addition is high frequency. The main table has 899,169 entries; the auto-reading table stays byte-for-byte identical at 981,639 entries. Including the legacy dictionary, there are 1,887,781 distinct word forms. Normal build inputs now contain 5,982 expansion entries.

```bash
bash scripts/reproduce-070245a7.sh /path/to/pinned-rime-ice /path/to/new-main-output
```

Frozen inputs, the frozen builder and expected manifest reproduce exact main/auto table bytes from the pinned upstream commit. Existing local reference observations were curated for coverage; readings, weights and collision caps were independently reviewed. No reference scores or complete exports are distributed. Native Mac engine checks used 65,203 full-pinyin and 50,043 nine-key inputs with the same current schemas, emoji and language model on both sides. New targets appeared within the first eight in 959/973 and 905/973 cases respectively, and all were within the first fifty. Explicit common same-code first choices were preserved; some fallback first choices and within-top-eight positions changed. Learning checks and 55 related tests passed. Fixed-sentence mean engine changes were +3.582 and +8.254 microseconds per key; the number of keys over 16ms did not increase in these samples. These are development/regression samples and computer measurements, not user accuracy or phone timing. No phone installation or client loading was verified. Public next-word, emoji and language-model resources retain their previous releases.


## Main dictionary e448d8f1 (2026-10-18)

Adds 101 reviewed daily/work word forms and updates 12 existing word-and-reading weights relative to 890b3f6b. The main table has 898,196 entries; the auto-reading table stays byte-for-byte identical at 981,639 entries. Including the legacy dictionary, there are 1,886,808 distinct word forms. Normal build inputs now contain 5,009 expansion entries. Readings and collision caps are reviewed independently; reference-source scores and complete exports are not distributed.

```bash
bash scripts/reproduce-e448d8f1.sh /path/to/pinned-rime-ice /path/to/new-main-output
```

Frozen inputs, the frozen builder and expected manifest reproduce exact main/auto table bytes from the pinned upstream commit. Native Mac engine checks used 60,821 full-pinyin and 47,100 nine-key inputs with the same current schemas and emoji on both sides. None of the measured old targets lost first-choice or top-eight inclusion; one full-pinyin and seven nine-key targets moved down within the top eight. Learning and related offline checks passed. Fixed-sentence mean engine changes were -3.202 and +0.566 microseconds per key respectively. These are development/regression samples and computer measurements, not user accuracy or phone timing. No phone installation or client loading was verified. Public next-word, emoji and language-model resources retain their previous releases.


## Main dictionary 890b3f6b and next-word ad8c9c82 (2026-10-17)

Adds 98 reviewed daily/work word forms and adjusts 10 existing word-and-reading weights relative to 1256dd19. The main table has 898,095 entries; the auto-reading table stays byte-for-byte identical at 981,639 entries. Including the legacy dictionary, there are 1,886,707 distinct word forms. Final normal-build inputs contain 4,908 expansion entries. Readings and collision caps are reviewed independently using the existing local reference observations; source scores and complete exports are not distributed.

The independent next-word release applies two additions to the existing public-default continuation blocklist. It removes exactly one key/successor row; every other row and its order is byte-for-byte unchanged. The complete v1 table has 80,019 keys, 209,788 pairs and 1,772,058 bytes. Normal pinyin composition and personal learning retain their existing behavior. Filtering is performed by the offline table builder, with no new client per-key checks. App-bundled fallback tables are unchanged.

```bash
bash scripts/reproduce-890b3f6b.sh /path/to/pinned-rime-ice /path/to/new-main-output
bash scripts/reproduce-next-word-ad8c9c82.sh /path/to/pinned-rime-ice /path/to/new-nextword-output
```

Frozen inputs, builders and expected manifests reproduce exact table bytes from the pinned upstream commit. The main table was checked with 60,791 full-pinyin and 47,087 nine-key inputs, synthetic learning and Mac engine timing; no measured old target lost its first choice or top-eight inclusion, while three within-top-eight ranks moved down. These are development/regression results, not user accuracy estimates or phone timing. Related offline checks passed. No phone installation or client loading was verified. Emoji and simplified/traditional language-model resources retain their previous releases.


## Main dictionary 1256dd19 (2026-10-17)

Adds 401 reviewed word forms and updates 18 existing word-and-reading weights. The main table contains 897,997 entries and the auto-reading table 981,639 entries. One old auto-reading hotword is removed to follow the current authoritative admin list. Emoji, next-word and language-model resources are unchanged.

Frozen inputs: `inputs/2026-10-17-fusion`. Run `bash scripts/reproduce-1256dd19.sh <pinned rime-ice checkout> <new output directory>` to verify exact main, auto and manifest bytes. The main table matches the reviewed 043066f7 candidate; only that admin hotword removal changes the auto table. Rankings and synthetic learning were checked with Mac librime 1.16.1 + Octagram; phone timing was not measured. Historical snapshots below remain available.

Dictionary data and reproducible offline build scripts, derived from [rime-ice](https://github.com/iDvel/rime-ice) under [GPL-3.0](LICENSE). Generated files are published in [Releases](https://github.com/2ouf3i/rime-hotwords-dict/releases), separately from application binaries.

## Next-word release 301154d3 (2026-10-14)

Reviewed everyday contexts expand from 549 to 1,431, with 5,020 independently written successors. This data release adds 588 table keys and revises the order or contents of 327 existing keys. The full table has 80,020 keys and 209,789 pairs (1,772,069 bytes). It improves everyday conversation, care, scheduling, food, travel, shopping, work, study and common noun continuations. Common compounds remain alongside conversational choices where useful; incidental dictionary splits and unsuitable continuations are replaced only on explicitly reviewed rows.

```bash
bash scripts/reproduce-next-word-301154d3.sh /path/to/fixed-rime-ice /path/to/new-output
```

Frozen inputs and builders reproduce the exact v1 table and manifest from rime-ice commit `da1fbe602e38f26db846fa10120ee64c2b0324c0` and the included Apache-2.0 legacy dictionary. No new external corpus or personal text is used. Personal learning and client prediction algorithms retain their existing behavior. The main dictionary and other auxiliary artifacts retain their existing releases.

Offline development targets, 1,000 unchanged-row guards, 15 quiet cases, eight short chains and six context-aware chains pass. All 1,431 synthetic strong learning cases retain priority. Actual Swift/Kotlin parsers accept the full and bundled tables; the bundled versions are byte-identical. Native timing was measured on a Mac only, not on phones. These checks are not independent user accuracy or adoption measurements.

## Next-word release 7eccc66b (2026-10-13)

This release expands reviewed everyday contexts from 27 to 549, with 1,945 independently written successors. The complete table has 79,432 keys and 208,050 pairs (1,749,996 bytes), adding 253 keys and reordering 269 existing keys relative to next-word 10954335. All other keys and their successor order are unchanged. Existing personal learning records remain client-side and are not included or reset.

```bash
bash scripts/reproduce-next-word-7eccc66b.sh /path/to/fixed-rime-ice /path/to/new-output
```

The frozen inputs and builders reproduce the exact table and manifest from rime-ice commit `da1fbe602e38f26db846fa10120ee64c2b0324c0` and the included Apache-2.0 legacy dictionary. This is an independent next-word data release; the main/auto-reading dictionaries, emoji data and grammar retain their existing releases. Table format remains v1. Combining separately committed segments with prior context is a separate client-code change and cannot be enabled by this data release alone.

Data regression covers 312 specified targets (201 to 312 hits), 11 quiet cases, six short continuation chains, and 549 synthetic strong personal-learning records. These are development targets, not independent user accuracy. Swift/Kotlin semantics and compilation were checked separately; phone performance was not measured for this release. See NOTICE.md for the limited reference-word clues.

## Release 3b76b062 (2026-10-11)

This release adds 317 distinct word forms and adjusts 110 existing word-and-reading weights relative to 9dadeaf4. The main table contains 897,596 entries; the 981,640-entry auto-reading table is byte-for-byte unchanged. Main, auto-reading and legacy tables contain 1,886,209 distinct strings. The new vocabulary includes 175 reviewed idioms/expressions and 142 daily/work terms. Readings and candidate conflicts were checked independently; weights were assigned by Ninan. See NOTICE.md for the chinese-xinhua MIT attribution and selection boundaries.

```bash
bash scripts/reproduce-3b76b062.sh "$PWD/rime-ice" "$PWD/reproduced-3b76b062"
```

The frozen builder and `inputs/2026-10-11-round4` reproduce exact main, auto-reading and manifest bytes using the same fixed upstream commit. Current normal builds use 4,409 primary expansion entries plus the existing additional-reading input. The tested incremental preview was 63b252aa; normal construction moves one unchanged supplementary-reading row after the new additions, producing 3b76b062. All rows and weights are identical between those two versions; full-pinyin and nine-key candidate equivalence was separately checked.

Quality and latency were measured with librime 1.16.1 and Octagram on a Mac, using isolated synthetic learning data. Phone latency and old-client download/compilation were not retested. Personal learning databases are neither distributed nor reset. Emoji, next-word data and the language model retain their existing OTA versions.

## Release 9dadeaf4 (2026-10-10)

This release adds 601 distinct word forms and one additional reading to the live fc1dcd4d dictionary, and adjusts 47 existing word-and-reading weights. The main table contains 897,279 entries and the auto-reading table 981,640. Main, auto-reading and legacy tables contain 1,885,892 distinct strings. Both `shui` and `shei` are supported for “这个是谁的”. The fc1dcd4d baseline already removed 914 main and five auto-reading rows containing ideographs that supported device fonts cannot render, and included two reviewed additions plus one weight adjustment; this release retains those changes.

```bash
bash scripts/reproduce-9dadeaf4.sh "$PWD/rime-ice" "$PWD/reproduced-9dadeaf4"
```

Use the fixed upstream commit described below. The script builds from `inputs/2026-10-10-round3` using the frozen builder `build-pinyin-dict-20261010.mjs` and verifies main, auto-reading and manifest bytes against the tested snapshot. The selected new words, exact weight overrides and additional reading are included for provenance; the complete reference exports are not required or distributed. Current normal builds use 4,092 primary expansion entries and a separate additional-readings input. An existing upstream reading keeps its upstream weight rather than being duplicated or overwritten.

Quality and latency were measured with librime 1.16.1 and Octagram on a Mac using isolated synthetic learning data. Phone latency and old-client download/compilation were not retested. Personal learning databases are neither included nor reset. Emoji, next-word data and the language model retain their existing OTA versions.

## Release 61331724 (2026-10-09)

This release adds 451 reviewed word forms to 34da8ee0. The main table contains 897,589 entries; the 981,645-entry auto-reading table is unchanged. Including the legacy table, there are 1,886,191 distinct strings. Existing dictionary bytes and personal learning data are preserved. Readings were cross-checked independently and weights calibrated with full-pinyin and nine-key regression checks.

Using the same fixed upstream checkout described below, run:

```bash
bash scripts/reproduce-61331724.sh "$PWD/rime-ice" "$PWD/reproduced-61331724"
```

The script reproduces 34da8ee0, appends the frozen selected input in `inputs/2026-10-09-round2`, and verifies both SHA256 hashes and byte counts. This batch was validated with librime 1.16.1 on a Mac; phone latency and installation were not measured in this batch. The `dict/lexicon-expansion.txt` input for future normal builds contains all 3,491 additions from these two expansion batches. Emoji, next-word data, and the language model are unchanged.

## Release 34da8ee0 (2026-10-09)

This release adds 3,040 distinct word forms to fc34a9ed. The main table contains 897,138 entries; the 981,645-entry auto-reading table is unchanged. Main, auto-reading, and legacy tables contain 1,885,740 distinct strings in total. Existing dictionary bytes are preserved; reviewed expressions are appended with independently checked readings and assigned weights. Offline full-pinyin and nine-key conflict checks protect existing correct first candidates. Personal learning data is not included or reset.

Use the same fixed upstream checkout described below, then run:

```bash
bash scripts/reproduce-34da8ee0.sh "$PWD/rime-ice" "$PWD/reproduced-34da8ee0"
```

The script reproduces the previous release, appends `inputs/2026-10-09-expansion/lexicon-expansion.txt`, and verifies both hashes against its expected manifest. These exact files were compiled successfully on iPhone and Fold before publication. Candidate and latency measurements made on a computer are not phone performance measurements.

## Release fc34a9ed (2026-10-09)

The main table contains 894,098 entries. This release restores 2,922 missing readings of existing word forms and adds 849 common chat expressions. The 981,645-entry auto-reading table is unchanged. Existing hotwords, everyday phrases, and place-name additions are preserved.

The release deliberately appends to the previous e82c7503 table to reproduce the exact data tested on devices. The frozen baseline builder preserves that older table; the current builder fixes word-and-reading deduplication for future builds. The supplied scripts perform offline data transformations and do not upload or publish anything.

## Reproduce this release exactly

Use Node.js 20 or later and Git. Fetch the fixed upstream commit rather than the moving main branch:

```bash
git clone https://github.com/iDvel/rime-ice.git
git -C rime-ice checkout da1fbe602e38f26db846fa10120ee64c2b0324c0
bash scripts/reproduce-fc34a9ed.sh "$PWD/rime-ice" "$PWD/reproduced"
```

The final step checks both SHA256 hashes and byte counts against `inputs/2026-10-09/expected-manifest.json`. Exact build inputs, including the hotword snapshot, are included. No client settings, personal input, or learning databases are needed.

## Current builder

`build-pinyin-dict.mjs` imports `[base, ext, 8105, others]` with source priority for duplicate **word + reading** pairs. It retains all weights; a global minimum-frequency cutoff is not used. `tencent.dict.yaml` is kept in a separate auto-reading table. `41448.dict.yaml` is excluded. Existing words are not removed merely because they occur in the bundled legacy dictionary.

`--builtin`, `--hotwords`, `--ref`, and at least one `--phrase-weights` input are required. Multiple phrase inputs are accepted in priority order. Optional `--additional-readings` entries add independently reviewed pronunciations of existing words after weight application. Ideographs known to be unrenderable are filtered from both final tables. `build-pinyin-emoji.mjs` and `build-next-word-table.mjs` generate separate optional resources; they are unchanged by this release.

Tests:

```bash
node --test scripts/build-pinyin-dict.test.mjs scripts/build-pinyin-readings-preview.test.mjs scripts/build-pinyin-preview.test.mjs
```

## Sources and licenses

See [NOTICE.md](NOTICE.md) for upstream data, attribution, and input provenance. The application and its source code are not part of this data repository.

## 2026-11-01 release snapshots

Chinese `02f00398`: 237 reviewed forms, frozen inputs under `inputs/2026-11-01-round12`; run `scripts/reproduce-02f00398.sh` with the pinned upstream. The separate eight-resource multilingual snapshot, per-resource attribution and exact-copy verification are under `multilingual/2026-11-01`. These snapshots do not imply any individual device has loaded them.

## 2026-11-01 second data publication

Chinese `9e926c40`: 701 reviewed new forms/readings, frozen inputs `inputs/2026-11-01-round13`, reproduce with `scripts/reproduce-9e926c40.sh`. Multilingual round 2 contains seven independently hashed resources and a complete baseline-plus-curation reproducer under `multilingual/2026-11-01-round2`; Vietnamese syllable data remains unchanged. Data published here does not imply any individual device has loaded it.


## 2026-11-03 T9 / next-word update

[Corresponding source, pinned inputs and byte-exact reproduction](updates/2026-11-03-t9/README.md). Independent GPL-3.0 data only; client runtime changes require an app update.

## 2026-11-13 Chinese and T9 paired update

Chinese 08ec8f18 adds 165 forms (including one homophone guard) and 47 existing-word explicit readings. Exact main inputs and the builder are in inputs/2026-11-13-t9-round2 and scripts/reproduce-08ec8f18.sh. The paired T9 source, original review rows, exact build toolchain and independent weights are in updates/2026-11-13-t9-round2; all prior lexemes/forms/weights and numeric keys are retained. Public data availability does not imply any device has loaded it.

## 2026-11-13 conversational ranking update

Chinese 8ce298b0 retunes existing conversational readings; paired T9 retains full prior coverage and makes room for initials recall. Exact frozen inputs and reproduction are under inputs/2026-11-13-t9-homocode, scripts/reproduce-8ce298b0.sh and updates/2026-11-13-t9-homocode. No new corpus or personal data.

## 2026-11-14 single-syllable calibration

Chinese 59b1df3f keeps every form and reading and lowers 366 entries so that words spelled as one syllable and readings missing from the bundled base table stop outranking common characters. Frozen inputs, the expected per-build calibration report and reproduction: inputs/2026-11-14-single-syllable, scripts/reproduce-59b1df3f.sh; paired T9 (body unchanged): updates/2026-11-14-single-syllable. No new corpus or personal data.

## 2026-11-27 everyday pinyin

Chinese ee249d04 adds 155 Ninan original everyday expressions and adjusts 16 weights from the live 54b0402f release. Pinned rime-ice 927e1cf1d3eeb9bf4be85e3f684dba4dd485b6f6. The Chinese data remains independently distributed under GPL-3.0. Frozen inputs and paired T9 sources and notices are in inputs/2026-11-27-everyday-pinyin and updates/2026-11-27-everyday-pinyin.

## 2026-11-27 T9 initials ranking

The standalone T9 update improves initials-only rankings for 72 everyday expressions. [Frozen source and reproduction instructions](updates/2026-11-27-t9-initials/README.md).

## 2026-12-01 everyday Chinese input

The Chinese dictionary adds 250 word–reading pairs and revises 89 weights. For the frozen inputs and both reproduction commands, see [the release notes](updates/2026-12-01-everyday-pinyin/README.md).

## 2026-12-01 Chinese phrases and nine-key initials

Ninan calibrated the weights after checking everyday vocabulary against WeType and Doubao, with Sogou Wubi spelling corroboration for part of the first batch. The full Chinese dictionary retains its rime-ice attribution and GPL-3.0 distribution. [Frozen inputs and reproduction instructions](updates/2026-12-01-bulk-everyday/README.md).

## 2026-12-01 Everyday Chinese expressions and nine-key initials

Ninan edited the new everyday expressions and calibrated the nine-key preferences. The full Chinese table retains its rime-ice attribution and GPL-3.0 distribution. [Frozen inputs and reproduction instructions](updates/2026-12-01-household-and-initials/README.md).

## 2026-12-01 Short conversations, household supplies and nine-key initials

Ninan edited the new everyday expressions and calibrated the nine-key preferences. The full Chinese table retains its rime-ice attribution and GPL-3.0 distribution. [Frozen inputs and reproduction instructions](updates/2026-12-01-short-chat-and-supplies/README.md).

## 2026-12-04 Chinese continuations and nine-key initials

[Release data, reviewed inputs and exact reproduction](updates/2026-12-04-continuations-t9/README.md).

## 2026-12-04 daily essentials

[Chinese main dictionary, continuation and nine-key reproduction instructions](updates/2026-12-04-daily-essentials/README.md).

## 2026-12-04 dialogue vocabulary

[Chinese main dictionary, continuation and nine-key reproduction instructions](updates/2026-12-04-reference-dialogue/README.md).

## 2026-12-04 everyday and office vocabulary

[Chinese main dictionary, continuation and nine-key reproduction instructions](updates/2026-12-04-office-and-three-digit/README.md).

## 2026-12-05 everyday conversation vocabulary

[Chinese main dictionary, continuation and nine-key reproduction instructions](updates/2026-12-05-daily-conversations/README.md).

## 2026-12-05 everyday vocabulary and homophone rankings

[Chinese main dictionary, continuation and nine-key reproduction instructions](updates/2026-12-05-bulk-coverage/README.md).

## 2026-12-05 everyday vocabulary, initials and public continuations

[Chinese main dictionary, continuation and nine-key reproduction instructions](updates/2026-12-05-scaled-lexicon/README.md).

## 2026-12-06 everyday vocabulary, initials and public continuations

[Chinese main dictionary, continuation and nine-key reproduction instructions](updates/2026-12-06-initials/README.md).
