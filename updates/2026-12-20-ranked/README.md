# Chinese candidate rankings and Zhuyin, December 20, 2026

Chinese dictionary 5da846e1 adds 577 words to 02098136. Ninan adjusted 1,416 weights in the main table and 19 in the auxiliary table. The paired nine-key index changes 1,577 weights and keeps all 44,824 readings and 40,951 keys. The Zhuyin dictionary adds 921 phrases to reach 173,113 readings. The public continuation table is unchanged.

Ninan checked everyday vocabulary gaps against local dictionaries including Chatterfly 1.3.0 and reviewed pronunciations and rankings independently. No third-party app binaries or extracted tables are included. See the [prior release](../2026-12-19-evening/README.md), [phrase credits](../2026-12-18-ranking/README.md) and [NOTICE](../../NOTICE.md). The Chinese tables use [rime-ice](https://github.com/iDvel/rime-ice/tree/31ab2d1b4d0b12e94ec7346d9994998c4b02ff25) under GPL-3.0, with Tatoeba source credits retained in the inputs. Zhuyin uses [McBopomofo](https://github.com/openvanilla/McBopomofo/tree/be6564acad6c4d3265c34a2e1a872d80f9db6068/Source/Data) with Ninan phrases. Preserve the [MIT and BSD notices](NOTICE-Zhuyin.md) with Zhuyin copies.

## Rebuild

Use the pinned source trees above, Node 22 or later and OpenCC. Run from the repository root with fresh output paths.

~~~sh
bash scripts/reproduce-5da846e1.sh /path/to/rime-ice/cn_dicts /tmp/ranked-main
pkg=updates/2026-12-20-ranked
npm ci --prefix "$pkg/toolchain/backend" --ignore-scripts
bash "$pkg/reproduce-t9.sh" /tmp/ranked-nine /tmp/ranked-main/out/hotwords.dict.yaml
bash "$pkg/reproduce-zhuyin.sh" /path/to/McBopomofo/Source/Data /tmp/ranked-zhuyin
~~~

Each script compares the result with the frozen release bytes or checksums.
