# Chinese dictionary and typing suggestions, 2026-12-19

Compared with 507ba586, Chinese dictionary 789f4306 adds three phrase readings and updates 1,644 existing weights. The paired nine-key index adds 2,620 entries and changes 98 weights. The public continuation table adds 2,222 pairs. No entries were removed from these tables. The auxiliary dictionary is unchanged.

Ninan reviewed candidate rankings, edited everyday continuations and added short phrases to distinguish 还行 from 高兴 in sentences. The underlying dictionaries, public frequency references, sentence credits and licenses are described in the [December 18 update](../2026-12-18-ranking/README.md), [December 16 update](../2026-12-16-daily-phrases/README.md) and [NOTICE](../../NOTICE.md).

## Rebuild

Use [rime-ice revision 31ab2d1](https://github.com/iDvel/rime-ice/tree/31ab2d1b4d0b12e94ec7346d9994998c4b02ff25), Node 22 or later and OpenCC. From the repository root, use fresh output paths and run the following commands.

~~~sh
bash scripts/reproduce-789f4306.sh /path/to/rime-ice/cn_dicts /tmp/ranking-main
cd updates/2026-12-19-ranking
npm ci --prefix toolchain/backend --ignore-scripts
bash reproduce-t9.sh /tmp/ranking-nine /tmp/ranking-main/out/hotwords.dict.yaml
bash reproduce-next.sh /path/to/rime-ice /tmp/ranking-next
~~~

The scripts verify the pinned inputs, dictionary bytes, the dictionary digest used by the nine-key index and the continuation table digest.
