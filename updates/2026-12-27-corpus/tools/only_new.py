#!/usr/bin/env python3
"""标准输入里大份语料没有的那些对话。长句对得上就算这一段大份里已经有了，短句跟着前一条长句走。

用法：only_new.py <大份的句子文件> < 小份的句子 > 只有小份才有的
"""
import sys
LONG = 24  # 字节，八个字
have = {line for line in open(sys.argv[1], 'rb') if len(line) > LONG}
fresh = True
for line in sys.stdin.buffer:
    if len(line) > LONG: fresh = line not in have
    if fresh: sys.stdout.buffer.write(line)
