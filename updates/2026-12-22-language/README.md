# Simplified Chinese phrase scoring and public continuations, 2026-12-22

Ninan modified the [upstream model](https://github.com/lotem/rime-octagram-data/releases/tag/20260712) on 2026-12-22. The file zh-hans-t-essay-bgw-compact.gram is from lotem/rime-octagram-data. The modified model remains under [LGPL v3](LGPL-3.0.txt) with the [GPL v3 text](../../LICENSE). See the [upstream project](https://github.com/lotem/rime-octagram-data) for model generation. The local transformation reads that file and joins.tsv. It adds 219 keys and raises two scores. Existing binaries can load the standalone result.

The continuation table has 82,924 keys and 216,047 ordered pairs. It retains all previous suggestions in their original order. The three next-word input lists contain editorial continuations, exclusion rules and regression checks. See the [source notices](../../NOTICE.md) and [GPL v3](../../LICENSE) for the table, its scripts and the inherited dictionaries. The main dictionary and nine-key index have not changed.

## Reproduce

Use Node 22, OpenCC, a C++17 compiler and the Darts header from [librime 1.16.1](https://github.com/rime/librime/tree/1.16.1/include). Check out [rime-ice 31ab2d1](https://github.com/iDvel/rime-ice/tree/31ab2d1b4d0b12e94ec7346d9994998c4b02ff25). Run the following command from this directory using an empty output directory. The script verifies the model input and both output SHA-256 digests.

    bash rebuild.sh /path/to/rime-ice/cn_dicts /path/to/zh-hans-t-essay-bgw-compact.gram /path/to/librime/include /path/to/output
