#!/usr/bin/env python3
"""往主表里补两样东西：打不出来的生僻字，和 new-words.tsv 里的新词。只加，不动已有的词和权重。

  python3 extras.py <现在的 hotwords.dict.yaml> <随包的 pinyin_simp.dict.yaml> <上游大字表 cn_dicts/41448.dict.yaml> <输出的 hotwords.dict.yaml>

生僻字：上游大字表里有、两张表里都没有的字，只收基本区（U+4E00–9FFF，各家字体都有、三个字节），读音只收表里已经有的音节
（多一个音节，全拼和九宫格怎么切就跟着变）。权重给到最低，排在同音字的最后，只为了「打得出来」。
"""
import sys
from pathlib import Path

RARE = 0.0001      # 比表里现有的最小值（0.001）还低
FRESH = 0.39       # 没在语料里数到过的新词，表里原来就用这个数


def rows(path):
    for line in Path(path).read_text(encoding="utf-8").split("\n"):
        if line.startswith("#") or "\t" not in line:
            continue
        yield line.split("\t")


def main(main_path, base_path, big_path, out_path):
    have, readings, syllables = set(), {}, set()
    for path in (main_path, base_path):
        for p in rows(path):
            have.add(p[0])
            if len(p) > 1 and p[1] and not p[1][0].isdigit():
                syllables.update(p[1].split(" "))
                if len(p[0]) == 1:
                    readings.setdefault(p[0], set()).add(p[1])
    big = {}
    for p in rows(big_path):
        if len(p[0]) == 1 and len(p) > 1:
            big.setdefault(p[0], []).append(p[1])

    added, seen = [], set()

    def add(word, reading, weight):
        if (word, reading) in seen:
            return
        seen.add((word, reading))
        added.append(f"{word}\t{reading}\t{weight:g}")

    lifted = set()
    words = Path(__file__).with_name("new-words.tsv")
    for n, line in enumerate(words.read_text(encoding="utf-8").split("\n"), 1):
        if not line or line.startswith("#"):
            continue
        p = line.split("\t")
        word, reading = p[0], p[1] if len(p) > 1 else ""
        weight = float(p[2]) if len(p) > 2 and p[2] else FRESH
        if not all("\u4e00" <= c <= "\u9fff" for c in word):
            sys.exit(f"new-words.tsv 第 {n} 行：只收基本区的汉字：{word}")
        if word in have:
            continue
        if not reading:
            if len(word) != 1 or word not in big:
                sys.exit(f"new-words.tsv 第 {n} 行：{word} 要写读音")
            for r in big[word]:
                if r in syllables:
                    add(word, r, weight)
            lifted.add(word)
            continue
        parts = reading.split(" ")
        if len(parts) != len(word) or any(s not in syllables for s in parts):
            sys.exit(f"new-words.tsv 第 {n} 行：{word} 的读音对不上字数，或者有表里没有的音节：{reading}")
        add(word, reading, weight)
    fresh = len(added)

    rare = 0
    for char, all_readings in big.items():
        if char in have or char in lifted or not "\u4e00" <= char <= "\u9fff":
            continue
        for r in all_readings:
            if r in syllables:
                add(char, r, RARE)
                rare += 1

    text = Path(main_path).read_text(encoding="utf-8")
    note = "# 另含:两张表里都没有的生僻字取自 rime-ice 的大字表(cn_dicts/41448,字来自 Unihan、音来自汉典),排在同音字最后;近年的新词见 scripts/pinyin-corpus/new-words.tsv\n"
    head, mark, body = text.partition("\n...\n")
    if not mark:
        sys.exit("主表没有文件头")
    if note not in head:
        head += "\n" + note.rstrip("\n")
    if not body.endswith("\n"):
        body += "\n"
    Path(out_path).write_text(head + mark + body + "\n".join(added) + "\n", encoding="utf-8")
    print(f"新词和往前提的字 {fresh} 条，生僻字 {rare} 条（{len({a.split(chr(9))[0] for a in added[fresh:]})} 个字）")


if __name__ == "__main__":
    if len(sys.argv) != 5:
        sys.exit(__doc__)
    main(*sys.argv[1:])
