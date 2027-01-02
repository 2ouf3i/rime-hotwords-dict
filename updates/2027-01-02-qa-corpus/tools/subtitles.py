#!/usr/bin/env python3
"""字幕：考题里的长句不要；同一部片子有好几份字幕，长句只留一份；混进来的繁体不要。

用法：subtitles.py <考题句子，一行一句> [几个字起算重复，默认 6] < 句子 > 留下的
问答语料也用它（照抄的长段只留一份），那边重复从 10 个字算起：六七个字的口头话本来就会反复出现。
"""
import re, sys
TRADITIONAL = re.compile('[體這們說會來個為嗎對時沒過還後麼樣請謝讓給誰兒點開關車見認識話語從無間問題與業東馬鳥魚龍門頭]')
held = {x for x in open(sys.argv[1], encoding='utf8').read().split() if len(x) >= 8}
repeat = int(sys.argv[2]) if len(sys.argv) > 2 else 6
seen = set()
for line in sys.stdin:
    text = line.rstrip('\n')
    if len(text) >= 8 and text in held: continue
    if len(text) >= repeat:
        if text in seen: continue
        seen.add(text)
    if not TRADITIONAL.search(text): sys.stdout.write(line)
