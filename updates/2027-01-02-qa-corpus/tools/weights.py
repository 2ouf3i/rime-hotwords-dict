#!/usr/bin/env python3
"""用语料统计重估在线词表（hotwords / hotwords_auto）的权重。只改权重，不增删词、不改读音。

用法：weights.py <live shared 目录> <corpus unigram.tsv> <输出目录> [seen.tsv] [上一版草稿目录]
seen.tsv（`train seen` 的输出）是每个词在语料原文里连着出现的次数，不受切词影响；给了才做「首选不轻易换」那一步。
上一版草稿（同样两张表）给了，就对着它再保一遍：两个词咬得很紧时，换一批语料会让首选来回翻。
new-words.tsv 里的词（近两年的新词、特意往前提的生僻字）也对着它：不低于上一版里的权重。语料旧，这些词多半数不到，照语料算会掉到底。

随包的 pinyin_simp 不动（老版本 App 里就在）。同一个词音两张表都有时引擎取权重大的那份，
所以下面凡是要让某个词排前，比的都是「两份取大」之后的权重。
"""
import collections, itertools, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
FLOOR = float(os.environ.get('FLOOR', '0.3'))  # 两字以上的词最多掉到线上的几成；掉太低会被纠错来的词压过
LIVE_SCALE = 0.013  # 线上在线词表比随包小词库大约 77 倍，先缩到同一把尺子
VULGAR = re.compile('[肏屌骚婊淫嫖妓]|傻逼|装逼|牛逼|逼逼|鸡巴|鸡吧|几把|妈的|他妈|做爱|强奸|口交|肛交|阴道|阴茎|自慰|射精|乳房|奶子|性交|操你|日你|卖淫|裸体|强暴|傻逼|傻b|大胸|贱货|贱男|贱狗|贱人|贱贱|去死|我操')

def table(path):
    head, rows, body = [], [], False
    for line in open(path, encoding='utf8'):
        if not body:
            head.append(line); body = line.rstrip() == '...'; continue
        rows.append(line.rstrip('\n').split('\t'))
    return head, rows

def key_of(row):
    # hotwords_auto 没有注音列（引擎自己注），只有「词、权重」两列
    return (row[0], row[1]) if len(row) > 2 else (row[0], '') if len(row) == 2 else None

def number(row):
    try: return float(row[-1])
    except ValueError: return 0.0

def pairs(name):
    for line in open(os.path.join(HERE, name), encoding='utf8'):
        if line.strip() and not line.startswith('#'):
            yield line.rstrip('\n').split('\t')

def keep_first(by_code, weight, effective, live, corpus, seen, alone, capped):
    """线上排第一的词，新词要「词频」和「原文里出现的次数」都更多才让位，不够格就把线上那个保回来。
    （只保，不主动换：小词库的旧权重也在护着「会议」「优惠」这类书面词，放开了会被「回忆」「又会」顶掉。）

    两个毛病都出在这里：随包小词库的旧权重混进来（片子压过骗子、姚明压过要命）；
    「你有」「坏了」常被切成两个字来数，词频偏低，输给「你又」「怀了」。"""
    kept = 0
    for code in sorted(by_code):  # 按固定顺序走，谁跑都一样
        keys = [k for k in sorted(by_code[code]) if len(k[0]) > 1 and k[0] not in capped and not VULGAR.search(k[0])]
        if len(keys) < 2: continue
        first = max(keys, key=live)
        # 「看到的」里全是「到的」，光看原文次数会冤枉「道德」，所以单独成句的次数赢了也算
        if any(k[0] in corpus and corpus[k[0]] >= 1.5 * corpus.get(first[0], 0) and
               (seen[k[0]] >= seen[first[0]] or alone[k[0]] > alone[first[0]]) for k in keys if k != first): continue  # 有够格的，照新词频排；这里只管把不该丢的首选保回来
        top = max((effective(k) for k in keys if k[0] != first[0]), default=0)
        if first in weight and effective(first) <= top * 1.1: weight[first] = top * 1.15; kept += 1
    return kept

def main():
    live, unigram, out = sys.argv[1:4]
    seen_file = sys.argv[4] if len(sys.argv) > 4 else ''
    os.makedirs(out, exist_ok=True)
    corpus = {}
    for line in open(unigram, encoding='utf8'):
        word, value = line.rstrip('\n').split('\t'); corpus[word] = float(value)
    base = collections.defaultdict(float)
    for row in table(f'{live}/pinyin_simp.dict.yaml')[1]:
        if len(row) > 2: base[row[0], row[1]] = max(base[row[0], row[1]], number(row))
    files, weight, old = {}, {}, {}
    for name in ('hotwords', 'hotwords_auto'):
        head, rows = table(f'{live}/{name}.dict.yaml'); files[name] = head, rows
        total = collections.Counter()
        for row in rows:
            if key_of(row): total[row[0]] += number(row) + 1e-3
        for row in rows:
            key = key_of(row)
            if not key or not row[0]: continue
            w = number(row)
            if w < 1e-3: continue  # extras.py 补的生僻字：故意排在同音字最后，只为打得出来，不跟着语料动
            seen = corpus.get(row[0]); old[key] = w * LIVE_SCALE
            # 多音词：语料只知道字面，按线上几个读音原来的比例分
            weight[key] = seen * (w + 1e-3) / total[row[0]] if seen else w * LIVE_SCALE
            if len(row[0]) > 1: weight[key] = max(weight[key], FLOOR * old[key])
    draft = {}
    if len(sys.argv) > 5:
        draft = {key_of(row): number(row) for name in files for row in table(f'{sys.argv[5]}/{name}.dict.yaml')[1] if key_of(row)}
        fresh = {word for word, *_ in pairs('new-words.tsv')}
        for key in weight:
            if key[0] in fresh and draft.get(key, 0) > weight[key]: weight[key] = draft[key]
    effective = lambda key: max(weight.get(key, 0), base.get(key, 0))
    # 写错的词压到写对的后面
    wrong = [(a, b) for a, b in pairs('spelling.tsv') if a != b]
    exempt = {a for a, b in pairs('spelling.tsv') if a == b}
    typos = 0; capped = set()
    for key in list(weight):
        word = key[0]
        if any(e in word for e in exempt): continue
        right = word
        for a, b in wrong: right = right.replace(a, b)
        if right != word:
            cap = 0.1 * effective((right, key[1])) if (right, key[1]) in weight or (right, key[1]) in base else 0.1 * weight[key]
            if weight[key] > cap: weight[key] = cap; typos += 1
            capped.add(word)
    vulgar = 0
    for key in weight:
        if VULGAR.search(key[0]) and weight[key] > old[key]: weight[key] = old[key]; vulgar += 1
    # 人工审过的首选
    by_code = collections.defaultdict(set)
    for key in set(weight) | set(base):
        if key[1]: by_code[key[1].replace(' ', '')].add(key)
    # hotwords_auto 里的词没有注音，引擎按单字的读音推；钉首选时两边都要算上它们
    sounds = collections.defaultdict(set)
    for word, sound in base:
        if len(word) == 1: sounds[word].add(sound)
    wanted = {code for code, *_ in pairs('reviewed-first.tsv')} | {code for code, *_ in pairs('exact-guard.tsv')}
    if seen_file: wanted |= {code for code, keys in by_code.items() if len(next(iter(keys))[0]) > 1}
    for word, sound in list(weight):
        if sound or not 2 <= len(word) <= 5: continue
        for code in {''.join(x) for x in itertools.product(*(sounds[c] for c in word))} & wanted: by_code[code].add((word, ''))
    kept = 0
    if seen_file:
        seen, alone = collections.Counter(), collections.Counter()
        for line in open(seen_file, encoding='utf8'):
            word, solo, times = line.split('\t'); seen[word] = int(times); alone[word] = int(solo)
        kept = keep_first(by_code, weight, effective, lambda key: max(old.get(key, 0) / LIVE_SCALE, base.get(key, 0)), corpus, seen, alone, capped)
        if draft:
            kept += keep_first(by_code, weight, effective, lambda key: max(draft.get(key, 0), base.get(key, 0)), corpus, seen, alone, capped)
    pinned = 0; missing = []; log = []
    for code, word in pairs('reviewed-first.tsv'):
        mine = [k for k in sorted(by_code[code]) if k[0] == word and k in weight]
        if not mine:
            fixed = max((base[k] for k in by_code[code] if k[0] == word), default=0)
            if not fixed: missing.append(word); continue
            # 只在随包小词库里，抬不动，改成把压过它的在线词降下来
            for k in by_code[code]:
                if k[0] != word and k in weight: weight[k] = min(weight[k], fixed / 1.3)
            pinned += 1; continue
        rival = max((effective(k) for k in by_code[code] if k[0] != word), default=0)
        key = max(mine, key=lambda k: old[k])
        if weight[key] <= rival * 1.15: log.append((rival * 1.3 / max(weight[key], 1), word, round(weight[key]), round(rival * 1.3))); weight[key] = rival * 1.3; pinned += 1
    if os.environ.get('PINLOG'): print(' '.join(f'{w}:{a}→{b}' for _, w, a, b in sorted(log, key=lambda x: x[2] - x[3])[:70]))
    # 引擎有个怪癖：纠错来的词比拼对的词分高时，会硬拼一个不是词的放第一（加急 → 家及）。表里是要保到多高
    guarded = 0
    for code, word, floor in pairs('exact-guard.tsv'):
        for key in by_code[code]:
            if key[0] == word and key in weight and weight[key] < float(floor): weight[key] = float(floor); guarded += 1
    # 不雅的词：线上排在它前面的正常词，现在也得排在它前面（只压它自己不够，同音的正常词降了它就冒上来）
    sunk = 0
    live_first = lambda key: max(old.get(key, 0) / LIVE_SCALE, base.get(key, 0))
    for code in sorted(by_code):
        bad = [k for k in sorted(by_code[code]) if VULGAR.search(k[0])]
        for key in bad:
            ahead = sorted((k for k in by_code[code] if k[0] != key[0] and not VULGAR.search(k[0]) and live_first(k) > live_first(key)),
                           key=effective, reverse=True)
            if not ahead: continue
            low = 0.9 * effective(ahead[-1])
            if key in weight and weight[key] > low: weight[key] = low; sunk += 1
            # 随包小词库里自带的压不低，就把原来排它前面的头三个抬到它上面，彼此的先后不变
            for place, k in enumerate(reversed(ahead[:3])):
                need = base.get(key, 0) * (1.1 + 0.05 * place)
                if k in weight and effective(k) < need: weight[k] = need
    print(f'guarded {guarded} vulgar sunk {sunk}')
    for name, (head, rows) in files.items():
        with open(f'{out}/{name}.dict.yaml', 'w', encoding='utf8') as f:
            f.writelines(head)
            for row in rows:
                key = key_of(row)
                if key in weight: row = row[:-1] + [f'{max(weight[key], 1e-3):.6g}']
                f.write('\t'.join(row) + '\n')
    print(f'words {len(weight)} kept first {kept} typos capped {typos} vulgar held {vulgar} pinned {pinned} not-a-word {len(missing)} {" ".join(missing)}')
main()
