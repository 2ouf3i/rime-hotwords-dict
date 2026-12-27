#!/usr/bin/env python3
"""LCCC 的对话，一行一句写到标准输出。考题里出现过的句子所在的对话整段不要，留给评测。

用法：lccc.py <放着 train.jsonl.gz 和 test.jsonl.gz 的目录>     LCCC-base，考题 = 它自己的测试集
      lccc.py --large <lccc_large.jsonl.gz> <考题句子，一行一句>  LCCC-large，它没有单独的测试集
"""
import gzip, json, re, sys
HAN = re.compile('[\u4e00-\u9fff]+')
han = lambda s: ''.join(HAN.findall(s))
if sys.argv[1] == '--large':
    source = sys.argv[2]
    held = set(open(sys.argv[3], encoding='utf8').read().split())
    # 考题多半是一整句话里的一小句，所以按标点断开后也要查
    used = lambda u: han(u) in held or any(x in held for x in HAN.findall(u))
else:
    source = sys.argv[1] + '/train.jsonl.gz'
    held = {han(u) for line in gzip.open(sys.argv[1] + '/test.jsonl.gz', 'rt') for u in json.loads(line)}
    held = {x for x in held if len(x) >= 5}
    used = lambda u: han(u) in held
dropped = 0
for line in gzip.open(source, 'rt', encoding='utf8'):
    turns = json.loads(line)
    if any(used(u) for u in turns): dropped += 1; continue
    sys.stdout.write('\n'.join(turns) + '\n')
print(f'dropped {dropped}', file=sys.stderr)
