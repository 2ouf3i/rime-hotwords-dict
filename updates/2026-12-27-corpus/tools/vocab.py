#!/usr/bin/env python3
"""把随包和在线三张词表合成一份「词 TAB 线上权重」，给 train fit 当词表和先验。

用法：vocab.py <live shared 目录> <输出 vocab.tsv>
"""
import re, sys
live, out = sys.argv[1:3]
words = {}
# 在线词表的权重比随包小词库大约 77 倍，先缩到同一把尺子
for name, scale in (('pinyin_simp', 1), ('hotwords', .013), ('hotwords_auto', .013)):
    body = False
    for line in open(f'{live}/{name}.dict.yaml', encoding='utf8'):
        line = line.rstrip('\n')
        if not body: body = line == '...'; continue
        row = line.split('\t')
        if len(row) < 2 or not re.fullmatch('[\u4e00-\u9fff]+', row[0]): continue
        try: weight = float(row[-1]) * scale
        except ValueError: continue
        if len(row[0]) == 1 and name != 'pinyin_simp' and row[0] in words: continue  # 单字以随包的为准
        words[row[0]] = max(words.get(row[0], 0), weight)
with open(out, 'w', encoding='utf8') as f:
    f.writelines(f'{w}\t{x:.5g}\n' for w, x in words.items())
print(f'{len(words)} words')
