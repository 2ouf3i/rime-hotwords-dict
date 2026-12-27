#!/usr/bin/env python3
"""上屏联想表：语料里「上文 → 下一个词」的比例，融合线上那张表里人工整理过的实词。

用法：next_words.py <语料统计 next.tsv> <词频 unigram.tsv> <线上 next_word.tsv> <输出>
next.tsv 每行：上文 TAB 总次数 TAB 「词:次数 …」。需要本机有 opencc（只用来剔除繁体写法）。
"""
import collections, re, subprocess, sys
TOKENS = 146.8e6                      # 语料的总词数，把词频换回次数
KEYS, PER_KEY = 83000, 6
MIN_TOTAL, MIN_SHARE = 60, .01       # 上文至少见过这么多次；下一个词至少占这么多
LIVE_BONUS, SINGLE = .2, .3           # 线上表里人工挑过的加一截；单字（的、了、我）省不了几个键，往后放
BAD = re.compile('[肏屌逼骚婊淫嫖妓奸尸]|操你|操他|裸体|裸照|鸡巴|妈的|他妈|做爱|强暴|傻|去死|滚蛋|变态|自杀|老子|贱人|混蛋|王八|狗屁|放屁|屁眼|手枪|毒品|习近平|江泽民|共产党')

# 打得出来，但不该主动推荐的
RUDE = re.compile('死|丑|白痴|笨蛋|蠢|智障|脑残|神经病|废物|垃圾|胖|炸弹|疱疹|性病|自残|割腕|约炮|睡你|脱了|经济损失|责任人员|人民政府|抄袭|屁|屎|尿(?!布)|性交|口交|肛交|射精|阴道|阴茎|自慰|乳房|奶子|几把|射你|撸|处女|上床|胸(?![口怀针有])|'
                  '分手|离婚|出轨|小三|讨厌|恶心|有病|骗子|滚(?![动滚烫筒])|枪|杀(?![菌青价])|恐怖|爆炸|歹毒|屠|葬|赌|癌|湿疣|同性恋|总统|主席|革命|政府')
# 语料里粉丝聊天多，明星名不主动推荐
STARS = re.compile('刘昊然|千玺|王俊凯|王源|鹿晗|吴亦凡|凡凡|花花|春春|杨洋|李易峰|张艺兴|黄子韬|胡歌|陈伟霆|宋仲基|杨幂|赵丽颖|热巴|灿烈|薛之谦|周杰伦|林俊杰|陈学冬|张继科|黄景瑜|井柏然|张一山|关晓彤|唐嫣|刘诗诗|范冰冰|邓超|王嘉尔|华晨宇|张杰|谢娜|李宇春|张翰|娜扎|蔡徐坤|吴磊|高圆圆|梅西|普京|詹姆斯')

def main():
    counts, unigram, live_path, out = sys.argv[1:5]
    live = {}
    for line in open(live_path, encoding='utf8'):
        if line.startswith('#') or '\t' not in line: continue
        key, words = line.rstrip('\n').split('\t'); live[key] = words.split(' ')
    seen, total = {}, {}
    for line in open(counts, encoding='utf8'):
        key, n, words = line.rstrip('\n').split('\t')
        seen[key] = [(w, int(c)) for w, c in (x.rsplit(':', 1) for x in words.split(' '))]; total[key] = int(n)
    # 「谢谢你」在语料里算一个词，所以「谢谢 → 你」要从词的内部补出来
    often = {}
    for line in open(unigram, encoding='utf8'):
        word, value = line.rstrip('\n').split('\t'); often[word] = float(value) / 1e8 * TOKENS
    inside = collections.defaultdict(collections.Counter)
    for word, n in often.items():
        if n < 30 or not 2 <= len(word) <= 5: continue
        for cut in range(1, len(word)):
            head, tail = word[:cut], word[cut:]
            if often.get(head, 0) >= 300 and often.get(tail, 0) >= 300: inside[head][tail] += n * .3  # 打折：一口气打完整个词的人更多
    for head, tails in inside.items():
        merged = collections.Counter(dict(seen.get(head, []))); merged.update(tails)
        seen[head] = [(w, int(c)) for w, c in merged.items()]; total[head] = total.get(head, 0) + int(sum(tails.values()))
    forms = sorted({w for v in seen.values() for w, _ in v} | set(seen))
    simple = subprocess.run(['opencc', '-c', 't2s.json'], input='\n'.join(forms), text=True, capture_output=True, check=True).stdout.split('\n')
    traditional = {a for a, b in zip(forms, simple) if a != b}
    table = {}
    for key in set(seen) | set(live):
        if key in traditional or BAD.search(key): continue
        value, chosen = collections.Counter(), {}
        if total.get(key, 0) >= MIN_TOTAL:
            for word, n in seen[key]:
                if word != key and word not in traditional and not BAD.search(word) and not RUDE.search(word) and not STARS.search(word) and n / total[key] >= MIN_SHARE:
                    value[word] += n / total[key]
        for i, word in enumerate(live.get(key, [])[:8]):
            if word != key and not BAD.search(word) and not RUDE.search(word) and not STARS.search(word): chosen[word] = LIVE_BONUS / (i + 2)
        picked, singles = [], 0
        rate = lambda w: value[w] * (len(w) if len(w) > 1 else SINGLE) + chosen.get(w, 0) * max(len(w), 2)
        for word in sorted({*value, *chosen}, key=lambda w: (-rate(w), w)):
            if len(word) > 1 and any(p.startswith(word) for p in picked): continue
            if len(word) == 1:
                if singles == 2: continue
                singles += 1
            picked.append(word)
            if len(picked) == PER_KEY: break
        if picked: table[key] = picked
    rank = lambda k: (-(total.get(k, 0) + (1e5 if k in live and k in seen else 200 if k in live else 0)), k)
    keys = sorted(sorted(table, key=rank)[:KEYS], key=lambda k: k.encode())
    with open(out, 'w', encoding='utf8') as f:
        f.write('#next-word v1\n')  # 没有这一行，键盘会把整份拒收
        for key in keys: f.write(key + '\t' + ' '.join(table[key]) + '\n')
    print(f'{len(keys)} keys, {sum(len(table[k]) for k in keys)} pairs, live words kept {sum(w in table.get(k, []) for k in live for w in live[k])}/{sum(map(len, live.values()))}')
main()
