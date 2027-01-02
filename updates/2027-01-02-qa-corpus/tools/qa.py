#!/usr/bin/env python3
"""问答语料（nlp_chinese_corpus 的 baike2018qa、webtext2019zh），一行一段写到标准输出，后面接 train clauses。

用法：python3 -I qa.py <train.json>...
一行一个 JSON。题目、补充说明、回答各一行；同一个问题有好几个回答时，题目和补充说明只出一次；
题目只是补充说明的开头时不重复出。文件是网上下来的，只当数据读（所以用 -I 跑）。
"""
import json, re, sys
TAG = re.compile('<[^>]{0,40}>')
seen = set()
for path in sys.argv[1:]:
    with open(path, encoding='utf8', errors='replace') as f:
        for line in f:
            try: row = json.loads(line)
            except ValueError: continue
            if not isinstance(row, dict): continue
            text = lambda k: TAG.sub(' ', row[k]).strip() if isinstance(row.get(k), str) else ''
            title, desc, answer = text('title'), text('desc'), text('answer') or text('content')
            out = []
            qid = row.get('qid')
            if qid not in seen:
                seen.add(qid)
                if title and title[:8] not in desc: out.append(title)
                if desc: out.append(desc)
            if answer: out.append(answer)
            if out: sys.stdout.write('\n'.join(x.replace('\n', ' ').replace('\r', ' ') for x in out) + '\n')
