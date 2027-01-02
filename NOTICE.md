# Data sources and licenses

The [January 2 corpus update](updates/2027-01-02-qa-corpus/README.md) keeps the words, readings, sources, credits and licenses of dictionary 7347ac5a. Candidate weights and the Simplified Chinese phrase model are recomputed from word counts over the corpora of the December 27 update and over baike2018qa and webtext2019zh of NLP Chinese Corpus (Bright Xu, "NLP Chinese Corpus: Large Scale Chinese Corpus for NLP", 2019, https://doi.org/10.5281/zenodo.3402023, https://github.com/brightmart/nlp_chinese_corpus, MIT). No corpus sentences are included.

The [January 2 update](updates/2027-01-02-characters/README.md) keeps all sources, credits and licenses of the December 27 release and adds rare characters from the large character table of GPL-3.0 [rime-ice](https://github.com/iDvel/rime-ice/tree/31ab2d1b4d0b12e94ec7346d9994998c4b02ff25), whose characters come from Unihan (https://www.unicode.org/license.txt) and whose readings come from the zdic list of pinyin-data (https://github.com/mozillazg/pinyin-data, MIT), plus recent words chosen by Ninan.

The [December 27 update](updates/2026-12-27-corpus/README.md) keeps the words, readings, credits and licenses of the December 20 release, including GPL-3.0 [rime-ice](https://github.com/iDvel/rime-ice/tree/31ab2d1b4d0b12e94ec7346d9994998c4b02ff25). Candidate weights, the Simplified Chinese phrase model and the continuation table are computed from word counts over LCCC (Wang et al., "A Large-Scale Chinese Short-Text Conversation Dataset", NLPCC 2020, https://github.com/thu-coai/CDial-GPT) and OpenSubtitles 2024 (P. Lison and J. Tiedemann, 2016, "OpenSubtitles2016: Extracting Large Parallel Corpora from Movie and TV Subtitles", LREC 2016, via https://opus.nlpl.eu/, subtitles from http://www.opensubtitles.org/). No corpus sentences are included.

The [December 20 update](updates/2026-12-20-ranked/README.md) uses the same Chinese sources and licenses as the December 19 releases, including GPL-3.0 rime-ice. Ninan reviewed words, readings and candidate rankings. Zhuyin uses McBopomofo and libtabe with Ninan phrases. Include the [Zhuyin notices](updates/2026-12-20-ranked/NOTICE-Zhuyin.md) with copies.

The [December 19 evening update](updates/2026-12-19-evening/README.md) reuses the sources and license notices of the first December 19 release, including [rime-ice](https://github.com/iDvel/rime-ice/tree/31ab2d1b4d0b12e94ec7346d9994998c4b02ff25) under GPL-3.0. Ninan edited phrase readings and candidate weights.

The [December 19 update](updates/2026-12-19-ranking/README.md) reuses the December 16 and 18 sources, credits and licenses. The Chinese dictionary uses [rime-ice](https://github.com/iDvel/rime-ice/tree/31ab2d1b4d0b12e94ec7346d9994998c4b02ff25) under GPL-3.0. Ninan edited ranking weights, phrase readings and continuation pairs.

The [December 18 ranking update](updates/2026-12-18-ranking/README.md) reuses the December 16 sources, credits and licenses. The Chinese dictionary uses [rime-ice](https://github.com/iDvel/rime-ice/tree/31ab2d1b4d0b12e94ec7346d9994998c4b02ff25) under GPL-3.0. Ninan adjusted candidate weights using public frequency references and common usage.

## rime-ice — GPL-3.0

[rime-ice](https://github.com/iDvel/rime-ice), by iDvel and contributors. This release uses commit `da1fbe602e38f26db846fa10120ee64c2b0324c0`. Its dictionary source comments retain the original upstream credits. The generated derivative dictionaries and our build scripts are distributed under GPL-3.0; see LICENSE.

## Legacy pinyin dictionary — Apache-2.0

`vendor/pinyin_simp.dict.yaml` derives from Rime pinyin-simp and [AOSP PinyinIME](https://android.googlesource.com/platform/packages/inputmethods/PinyinIME/). Copyright 2009 The Android Open Source Project. Its AOSP source attribution remains in the file; the Apache license is included in `licenses/Apache-2.0.txt`. It is a build input; modern builds do not delete overlapping upstream entries.

## Everyday phrases — Tatoeba, CC BY 2.0 FR

Some short everyday expressions were selected from [Tatoeba contributors’ Chinese sentences](https://tatoeba.org/en/downloads), licensed under [CC BY 2.0 FR](https://creativecommons.org/licenses/by/2.0/fr/). The source export URL and SHA256 are documented in `scripts/mine-everyday-phrases.mjs`. The inputs contain short lexical expressions and occurrence-derived weight tiers rather than the complete sentence corpus. The transformation includes simplified-character normalization and manual selection. Attribution is retained in both generated dictionary headers.

## Place names — THUOCL and administrative data

Frequency evidence uses [THUOCL](https://github.com/thunlp/THUOCL), copyright 2018 THUNLP, under MIT; the complete notice is in `licenses/THUOCL-LICENSE`.

Place-name facts also use [Administrative-divisions-of-China](https://github.com/modood/Administrative-divisions-of-China), under WTFPL. The data is organized from published administrative division codes. `scripts/gen-place-names.mjs` documents exact source hashes and transformations. Readings are checked against existing dictionaries and our manually reviewed input.

## Ninan inputs and chat expressions

The hotword snapshot and manually prepared phrase/readings inputs are included to make the release reproducible. The 849 short common chat expressions were selected from lexical observations of a reference application provided by the user. The complete exported reference dictionary is not distributed. Pronunciations were independently checked using our existing dictionaries and pinyin-pro; weights were assigned independently. Reference frequencies, rankings, language models, prediction data, correction rules, and executable code are not included. The input file records source hashes and selection scope.

No personal user text or user learning database is included. Auxiliary generation may use opencc-js and pinyin-pro, which keep their own upstream licenses and are not bundled into generated data files.

## 2026-10-09 expansion

The 3,040-entry expansion contains reviewed everyday and work vocabulary plus complete chat expressions, using user-provided local WeChat and Doubao keyboard lexical observations to identify missing word forms. It also includes 220 expressions selected from the previously downloaded Tatoeba Chinese sentence export described above. The product owner is responsible for the reference-data usage rights. The complete reference exports are not distributed. Readings were independently cross-checked; weights and conflict adjustments were assigned by Ninan, without distributing reference frequency scores, model data, or executable code. The frozen selected input is included, so exact reproduction does not require those reference exports.

## 2026-10-09 second enrichment

The 451-entry second enrichment reuses the local reference lexical observations described above; no new source dataset was downloaded. Independently reviewed daily, work, food, and common product/application word forms were selected. The complete reference exports are not distributed. Readings were checked against existing dictionaries and pinyin-pro, and weights were assigned and conflict-adjusted by Ninan. The frozen final selected input is included, so exact reproduction does not require reference exports or private review tools. No personal user text or learning data is included.

## 2026-10-10 third enrichment

The 601 new word forms reuse the same locally available reference lexical observations, plus manually reviewed expressions; no new source dataset was downloaded. Forty-seven existing word-and-reading weights are adjusted using Ninan's candidate regression results. One additional reading is supplied explicitly; readings were cross-checked against independent existing compound entries and manually reviewed. Reference frequency scores and full reference exports are not distributed. The frozen normal-build inputs and builder reproduce the exact release independently from the fixed rime-ice commit. No personal learning database or user text is included.

## 2026-10-11 fourth enrichment

The fourth batch adds 317 distinct word forms: 175 reviewed idioms/expressions and 142 daily/work terms. It adjusts 110 existing word-and-reading weights, assigned by Ninan using full-pinyin and nine-key candidate regressions. The idioms were selected from a user-supplied word-form list (SHA256 `0d305c85ca8cd7d47b2a6a707b77a9240758df2b8b44595c8290a68956b87dd8`) and cross-checked against existing dictionary readings, pinyin-pro and [pwxcoo/chinese-xinhua](https://github.com/pwxcoo/chinese-xinhua/tree/fe6d6c2e8baa82187f4c96bbe042e43f96c05666). That project describes web-collected data; it is not an official pronunciation adjudication by Xinhua Publishing House. The downloaded idiom JSON has SHA256 `1d4b4f454ce1c416d6a1ab2369d6e66c0ff99e04390172eef70790499e21ce19`. Copyright (c) 2018 PWXCOO; its MIT license is included in `licenses/chinese-xinhua-MIT.txt`. No definitions, examples or complete source table are distributed.

The daily/work terms reuse the previously described user-provided local reference lexical observations. Complete reference exports and reference frequencies/scores are not distributed. All final readings were independently cross-checked, with explicit manual resolution of 市调/产调 (`diao`, referring to 调查). Frozen normal-build inputs reproduce the release without private source lists or review tools. No personal user text or learning data is included.

## 2026-10-13 next-word enrichment

The reviewed everyday contexts and successors are independently written and ordered by Ninan; no user messages, personal learning records or reference frequency scores are included. Five short, already-existing dictionary words (借钱, 人名, 信函, 信笺, 请柬) were suggested by pronunciation-explanation word-form observations in a locally supplied Sogou iOS 20.17.0 package. Their readings were independently confirmed using the pinned rime-ice/legacy dictionaries. Their successor words and order are Ninan's own work. No Sogou association model, decoded association-word pairs, application code, binary resources or complete export are distributed. The association resources were only decoded to internal word IDs and are not used by this build.

`inputs/2026-10-13-nextword` and `scripts/nextword-20261013` freeze the corresponding source inputs and builders. The generated full next-word table is distributed under GPL-3.0, following the rime-ice-derived release rules. The legacy dictionary's Apache-2.0 attribution is retained in this repository.

## 2026-10-14 public next-word enrichment

This batch independently writes and orders everyday continuations using the existing fixed inputs. It does not extract personal learning records or chat messages, download another corpus, or distribute reference applications, dictionary exports or model data. The complete public table remains GPL-3.0; the original conversational input is Apache-2.0. Frozen builders and inputs are in `scripts/nextword-20261014` and `inputs/2026-10-14-nextword`.

## 2026-10-17 fifth and sixth enrichment

This release adds 401 reviewed word forms and adjusts 18 existing word-and-reading weights. The candidate pool combines lexical observations from locally supplied WeChat 3.5.3 and Doubao 1.5.6 packages, the Sogou 20.17.0 Wubi word-form table, and the Typeless 2.7.0 simplified Rime table. The product owner is responsible for reference-data usage rights. Sogou Wubi supplies word forms, not pinyin or association mappings. The pool is only used to identify coverage gaps: complete exports, reference frequency scores, rankings, model data, application code and binary resources are not distributed. Readings are cross-checked independently; 重测 is explicitly reviewed as chong ce (re-testing). All weights and conflict caps are assigned by Ninan using candidate regressions. No personal user text or learning records are included. Frozen selected inputs and the builder reproduce the release without private reference exports. No new corpus was downloaded.

The latest authoritative admin hotword snapshot removes 不敌日本队; this removes exactly one auto-reading row relative to the offline candidate 043066f7, with the main table byte-for-byte unchanged. Frozen inputs in `inputs/2026-10-17-fusion` and `scripts/build-pinyin-dict-20261017.mjs` reproduce final version 1256dd19 via `scripts/reproduce-1256dd19.sh`. Full main and auto tables remain independently distributed under GPL-3.0. Emoji, next-word and language-model resources are unchanged.

## 2026-10-17 seventh enrichment and public-default filtering

This batch reuses the previously described local WeChat, Doubao, Sogou Wubi and Typeless lexical observations. It adds 98 reviewed word forms and independently adjusts 10 existing word-and-reading weights. Final readings and weights are included in the frozen build inputs. Complete reference exports, source scores, binaries, model data and personal learning records are not distributed. No new external source was downloaded. The product owner remains responsible for reference-data usage rights.

Public-default association filtering adds two short terms to Ninan's existing blocklist, following a limited review of locally supplied reference resources. It does not import a complete third-party blacklist or rule model. The main pinyin dictionary is not modified by this association filter. The exact blocklist, original conversational input and frozen builders are included for reproduction; application code, reverse-engineering disassemblies and original reference resources are not included in this public data repository. Full generated tables remain independently distributed under GPL-3.0, and legacy Apache-2.0 attribution is retained.

## 2026-10-18 eighth enrichment

This batch reuses the previously described local WeChat 3.5.3, Doubao 1.5.6, Sogou Wubi 20.17.0 and Typeless Simplified Chinese 2.7.0 lexical observations. It adds 101 reviewed word forms and independently adjusts 12 existing word-and-reading weights. Final readings and weights are included in frozen build inputs. Conflicting readings were held for review rather than accepted by source count. Complete reference exports, source scores, binaries, models, disassemblies and personal learning records are not distributed. No new external source was downloaded. The product owner remains responsible for reference-data usage rights. The complete generated dictionary remains independently distributed under GPL-3.0; existing attribution and license boundaries are preserved.

## 2026-10-19 ninth enrichment

This batch reuses the previously described local WeChat 3.5.3, Doubao 1.5.6, Sogou Wubi 20.17.0 and Typeless Simplified Chinese 2.7.0 lexical observations. Of 1,014 manually selected candidates, 19 were already present and 22 were held for reading, orthography, source or context review; 973 new word forms were retained. Each retained form occurred in at least two of these source observations, which does not imply independent ancestry or measured frequency. Final readings, collision limits and the 9 existing weight adjustments were specified by Ninan and are included in the frozen inputs. Complete reference exports, scores, binaries, models, disassemblies and personal learning records are not distributed. No new external source was downloaded. The product owner remains responsible for reference-data usage rights. Complete generated dictionary tables remain independently distributed under GPL-3.0 with existing attribution and license boundaries retained.

## 2026-10-22 tenth enrichment

Reuses the previously documented local WeChat 3.5.3, Doubao 1.5.6, Sogou Wubi 20.17.0 and Typeless Simplified Chinese 2.7.0 observations, without new downloads or personal input records. The 547 accepted expressions occur in one (448), two (98), or three (1) of these reference observations; source counts do not establish frequency or independent ancestry. Readings were checked using existing Rime data, segmentation and pinyin-pro paths and reviewed by meaning. Ninan assigned weights independently; reference scores, complete exports, models, binaries and personal learning data are not distributed. The product owner remains responsible for reference-data usage rights. Complete generated tables remain independently distributed under GPL-3.0 with existing attribution and licensing boundaries.

The final frozen hotword input also includes the two public admin-accepted terms 红果短剧 and 田柯宇, observed in the latest backend snapshot before release; they are not counted among the 547 manually reviewed reference expressions.

## 2026-10-22 eleventh enrichment

Reuses the previously described local lexical-observation pool without new source downloads. The 1,014 accepted forms occur in one (977) or two (37) observations; counts do not establish measured frequency or independent ancestry. Readings were cross-checked using existing Rime entries, segmentation, pinyin-pro and manual review by meaning. Ninan independently assigned all weights, collision caps and the 12 existing weight adjustments. The product owner remains responsible for reference-data usage rights. Complete reference exports, source frequency scores, models, binaries, disassemblies and personal input/learning data are not distributed. Frozen selected inputs reproduce the exact release without the private source pool. The complete generated tables remain independently distributed under GPL-3.0, with the existing attribution and license boundaries retained.

## 2026-11-01 twelfth Chinese enrichment and multilingual OTA snapshot

The Chinese update adds 237 reviewed word forms: 235 original everyday expressions written by Ninan and two forms corroborated by previously available local reference observations. Their readings and final weights were independently reviewed. 236 use weight 1000; 售后进度 uses weight 1 to preserve the existing T9 first choice 收购进度. Existing inputs are retained. Complete reference exports, scores, binaries, models and personal text/learning records are not distributed. No new source corpus was downloaded. The product owner remains responsible for the previously described reference-data usage rights. The full generated Chinese dictionary remains independently distributed under GPL-3.0 with existing attribution preserved. Frozen inputs in `inputs/2026-11-01-round12` and the unchanged frozen builder reproduce 02f00398.

The separate multilingual snapshot is documented in `multilingual/2026-11-01/README.md`, with full SHA-256 and per-resource source/license notices. It contains the already reviewed AOSP English/McBopomofo Zhuyin/FrequencyWords Korean-Vietnamese/OPUS next-word resources and Ninan curation, not new private reference exports. These data retain their respective licenses; the root GPL license does not relicense the resource-specific contents.

## 2026-11-01 thirteenth Chinese enrichment and multilingual round 2

Chinese `9e926c40` adds 701 word forms/readings: 698 original Ninan expressions including one old-first homophone guard, plus three forms corroborated by previously available local reference wordlists. Readings were independently reviewed, with editor weights 1 (700 entries) and 2 (one guard). These values are not reference scores. Existing readings and weights remain unchanged; complete reference exports, source frequencies, binaries, models, disassembly and personal text/learning records are not published. Frozen maintained inputs are under `inputs/2026-11-01-round13`; `scripts/reproduce-9e926c40.sh` and the existing frozen builder reproduce the exact main, auto and manifest with pinned rime-ice `da1fbe602e38f26db846fa10120ee64c2b0324c0`. The full Chinese dictionary remains independently distributed under GPL-3.0 with all prior attribution retained.

The separate seven-resource multilingual round-2 snapshot, source-specific licensing, frozen baseline, original overlays and exact data-generation tools are documented in `multilingual/2026-11-01-round2/README.md`. Those resource-specific notices and licenses remain applicable; they are not replaced by the repository root license. No new corpus or private user data was collected for this release.

## 2026-11-13 T9 everyday phrase round 2 and Chinese 08ec8f18

The Chinese update adds 164 Ninan-authored everyday expressions and one low-weight guard for an observed native-composition alternative, plus 47 explicit readings of existing auto-table words. Existing source attributions and GPL-3.0 independent Chinese distribution remain. No new corpus or private user data was collected. Frozen inputs and pinned upstream hashes are in inputs/2026-11-13-t9-round2. The paired T9 vocabulary uses the existing Apache-compatible base and original reviewed additions with independent editor weights; the main dictionary is checked only for membership/readings and binding, not frequency extraction. Exact tooling, notices and data are in updates/2026-11-13-t9-round2. Resource-specific notices remain applicable.

## 2026-11-13 conversational homocodes and T9 initials

Chinese 8ce298b0 adjusts 25 existing annotated readings and three auto entries using original editorial priorities, with corresponding supplemental readings aligned. Chinese remains independently distributed GPL-3.0 data. The separate T9 snapshot retains Apache-compatible base, original curation, Tatoeba and OpenCC notices. Its seven new review rows are already-known ordinary words; weights are independent Ninan editorial values. No source frequencies, new corpus, personal input, learning, application runtime or vendor binary is included. Exact data-only tooling and source-specific provenance: updates/2026-11-13-t9-homocode.

## 2026-11-14 single-syllable calibration

Chinese 59b1df3f is built from the same pinned rime-ice da1fbe60 and unchanged Ninan inputs; the builder adds a lower-only weight calibration derived from those inputs and the bundled base table already distributed here. No new source, corpus, personal input or vendor data. Chinese remains independently distributed GPL-3.0 data; the separate T9 snapshot keeps its existing resource notices. Details: updates/2026-11-14-single-syllable.

## 2026-11-27 everyday pinyin

Chinese ee249d04 adds 155 Ninan original everyday expressions and adjusts 16 weights from the live 54b0402f release. Pinned rime-ice 927e1cf1d3eeb9bf4be85e3f684dba4dd485b6f6. The Chinese data remains independently distributed under GPL-3.0. Frozen inputs and paired T9 sources and notices are in inputs/2026-11-27-everyday-pinyin and updates/2026-11-27-everyday-pinyin.

## 2026-11-27 T9 initials ranking

The independent T9 update includes Ninan original word selection and editorial weights. The existing base data, Tatoeba and OpenCC notices apply. The generator checks word forms and readings against the separately distributed GPL-3.0 ee249d04 Chinese dictionary. Frozen inputs and the generator are in updates/2026-11-27-t9-initials.

## 2026-12-01 everyday Chinese input

The two curated layers use WeType and Doubao vocabulary as references and Sogou Wubi for spelling corroboration. Ninan calibrated the weights. The Chinese dictionary retains rime-ice attribution and GPL-3.0. See [the release notes](updates/2026-12-01-everyday-pinyin/README.md).

## 2026-12-01 Chinese phrases and nine-key initials

Ninan calibrated the weights after checking everyday vocabulary against WeType and Doubao, with Sogou Wubi spelling corroboration for part of the first batch. The full Chinese dictionary retains its rime-ice attribution and GPL-3.0 distribution. [Frozen inputs and reproduction instructions](updates/2026-12-01-bulk-everyday/README.md).

## 2026-12-01 Everyday Chinese expressions and nine-key initials

Ninan edited the new everyday expressions and calibrated the nine-key preferences. The full Chinese table retains its rime-ice attribution and GPL-3.0 distribution. [Frozen inputs and reproduction instructions](updates/2026-12-01-household-and-initials/README.md).

## 2026-12-01 Short conversations, household supplies and nine-key initials

Ninan edited the new everyday expressions and calibrated the nine-key preferences. The full Chinese table retains its rime-ice attribution and GPL-3.0 distribution. [Frozen inputs and reproduction instructions](updates/2026-12-01-short-chat-and-supplies/README.md).

The 2026-12-04 continuation and nine-key release uses the same fixed rime-ice and Chinese main inputs. Sources, reviewed word lists and reproduction scripts are archived in `updates/2026-12-04-continuations-t9/`.

The 2026-12-04 daily essentials release uses the existing pinned rime-ice and base dictionary inputs with Ninan editorial additions. Sources and build instructions are in `inputs/2026-12-04-daily-essentials/` and `updates/2026-12-04-daily-essentials/`.

The 2026-12-04 dialogue vocabulary release uses the existing pinned rime-ice and base dictionary inputs with Ninan editorial additions. Sources and build instructions are in `inputs/2026-12-04-reference-dialogue/` and `updates/2026-12-04-reference-dialogue/`.

Additional sources for this batch include [Tatoeba contributors](https://tatoeba.org/) (CC BY 2.0 FR) and Cai & Brysbaert (2010), [SUBTLEX-CH](https://doi.org/10.1371/journal.pone.0010729). Subtitle counts and context diversity were consulted for ranking. The weights are editorial. Sources of examples can be identified in the accompanying sentence ID table.

The 2026-12-04 everyday and office vocabulary release uses the existing pinned rime-ice and base dictionary inputs with Ninan editorial additions. Sources and build instructions are in `inputs/2026-12-04-office-and-three-digit/` and `updates/2026-12-04-office-and-three-digit/`.

Additional sources for this batch include [Tatoeba contributors](https://tatoeba.org/) (CC BY 2.0 FR) and Cai & Brysbaert (2010), [SUBTLEX-CH](https://doi.org/10.1371/journal.pone.0010729). Subtitle counts and context diversity were consulted for ranking. The weights are editorial. Sources of examples can be identified in the accompanying sentence ID table.

The 2026-12-05 everyday conversation vocabulary release uses the existing pinned rime-ice and base dictionary inputs with Ninan editorial additions. Sources and build instructions are in `inputs/2026-12-05-daily-conversations/` and `updates/2026-12-05-daily-conversations/`.

Additional sources for this batch include [Tatoeba contributors](https://tatoeba.org/) (CC BY 2.0 FR). The weights are editorial. Sources of examples can be identified in the accompanying sentence ID table.

The 2026-12-05 everyday vocabulary and homophone rankings release uses the existing pinned rime-ice and base dictionary inputs with Ninan editorial additions. Sources and build instructions are in `inputs/2026-12-05-bulk-coverage/` and `updates/2026-12-05-bulk-coverage/`.

Additional sources for this batch include [Tatoeba contributors](https://tatoeba.org/) (CC BY 2.0 FR). The weights are editorial. Sources of examples can be identified in the accompanying sentence ID table.
Homophone ranking was also checked against Cai and Brysbaert (2010), SUBTLEX-CH (https://doi.org/10.1371/journal.pone.0010729). Sentence identifiers refer to https://tatoeba.org/en/sentences/show/ followed by the ID.

The 2026-12-05 everyday vocabulary, initials and public continuations release uses the existing pinned rime-ice and base dictionary inputs with Ninan editorial additions. Sources and build instructions are in `inputs/2026-12-05-scaled-lexicon/` and `updates/2026-12-05-scaled-lexicon/`.

Additional sources for this batch include [Tatoeba contributors](https://tatoeba.org/) (CC BY 2.0 FR). The weights are editorial. Sources of examples can be identified in the accompanying sentence ID table.
Cai and Brysbaert (2010), SUBTLEX-CH, was used to check usage. Readings were cross-checked with CC-CEDICT (MDBG, 2026-12-04, CC BY-SA 4.0, https://www.mdbg.net/chinese/dictionary?page=cedict). Sentence IDs refer to https://tatoeba.org/en/sentences/show/ followed by the ID.

The 2026-12-06 everyday vocabulary, initials and public continuations release uses the existing pinned rime-ice and base dictionary inputs with Ninan editorial additions. Sources and build instructions are in `inputs/2026-12-06-initials/` and `updates/2026-12-06-initials/`.
SUBTLEX-CH was used to check frequency. News usage references are listed in the accompanying attribution table. Weights and continuations are editorial.
