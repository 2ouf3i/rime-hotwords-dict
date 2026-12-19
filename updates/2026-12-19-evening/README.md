# Chinese candidate rankings, December 19, 2026, second release

Compared with 789f4306, release 02098136 adds five phrase readings and adjusts the weights of 483 existing entries in the main dictionary and one in the auxiliary dictionary. The 44,824 nine-key entries keep their existing rankings. The index now references the new main dictionary digest. The next-word table is unchanged.

Ninan reviewed competing readings in everyday phrases and sentences and assigned the weights. See the [previous release](../2026-12-19-ranking/README.md), [frequency sources](../2026-12-18-ranking/README.md) and [NOTICE](../../NOTICE.md) for sources, credits and licenses.

## Rebuild

Use [rime-ice revision 31ab2d1](https://github.com/iDvel/rime-ice/tree/31ab2d1b4d0b12e94ec7346d9994998c4b02ff25), Node 22 or later and OpenCC. From the repository root, run these commands with new output paths. The nine-key build reuses the frozen toolchain from the first December 19 release.

~~~sh
bash scripts/reproduce-02098136.sh /path/to/rime-ice/cn_dicts /tmp/evening-main
npm ci --prefix updates/2026-12-19-ranking/toolchain/backend --ignore-scripts
bash updates/2026-12-19-evening/reproduce-t9.sh /tmp/evening-nine /tmp/evening-main/out/hotwords.dict.yaml
~~~

Both scripts compare the rebuilt data with the expected bytes.
