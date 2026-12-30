"""Takes the function list and names of RedPepper (https://github.com/3dsdecomp/redpepper, GPL-3.0, a decompilation of the
European release) over to the North American release: config/functions.tsv, config/names/redpepper.txt, and what they
decompiled already, config/redpepper.tsv.

  redpepper.py CLONE
"""
import bisect
import collections
import glob
import json
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))).replace('\\', '/')
C = json.load(open(ROOT + '/config/game.json', encoding='utf-8'))
BASE, TEXT_END, DATA = int(C['base'], 16), int(C['text_end'], 16), int(C['data'], 16)


def ranges():
    """The European address ranges of the North American ones, turned around."""
    text = open(ROOT + '/../tools/nl/recomp/release_map_europe.inc', encoding='utf-8').read()
    r = [(int(a, 16), int(b, 16), int(d)) for a, b, d in re.findall(r'\{0x([0-9A-F]+)u, 0x([0-9A-F]+)u, (-?\d+)\}', text)]
    return sorted((a + d, b + d, -d) for a, b, d in r)


def main(clone):
    rs, code = ranges(), open(ROOT + '/orig/code.bin', 'rb').read()
    starts = [r[0] for r in rs]

    def here(a):
        i = bisect.bisect_right(starts, a) - 1
        return a + rs[i][2] if i >= 0 and a < rs[i][1] else a if a >= rs[-1][1] or a >= DATA else None
    rows, data = [], []
    for p in glob.glob(clone + '/Symbols/**/*.sym', recursive=True):
        for line in open(p, encoding='utf-8'):
            q = re.match(r'(.+?),([0-9a-fA-F]{8}),(\d+),(\w)', line)
            if q:
                rows.append((int(q[2], 16), int(q[3]), q[1], q[4]))
    for p in glob.glob(clone + '/DataSymbols/**/*.sym', recursive=True):
        for line in open(p, encoding='utf-8'):
            q = line.strip().rsplit(',', 1)
            if len(q) == 2:
                data.append((int(q[1], 16), q[0].replace('.constdata_', '').replace('.data_', '').replace('.bss_', '')))
    lost = [r for r in rows if here(r[0]) is None]
    at = {}
    for a, n, name, grade in sorted(rows):
        if here(a) is not None and BASE <= here(a) < TEXT_END:
            at[here(a)] = n, name, grade
    print(len(rows), 'functions,', len(at), 'here,', len(lost), 'without a counterpart:', ' '.join(f'{a:08X}+{n}' for a, n, _, _ in lost)[:400])
    st = sorted(at)
    gaps = [(a + at[a][0], b) for a, b in zip(st, st[1:] + [TEXT_END]) if a + at[a][0] < b]
    over = [(a, b) for a, b in zip(st, st[1:]) if a + at[a][0] > b]
    print('between them:', sum(b - a for a, b in gaps), 'bytes in', len(gaps), 'places; overlapping:', len(over))
    print('gap sizes', collections.Counter(min(b - a, 64) for a, b in gaps).most_common(8))
    words = struct.unpack(f'<{(TEXT_END - BASE) // 4}I', code[:(TEXT_END - BASE) // 4 * 4])
    ends = collections.Counter()
    for a, b in gaps:
        w = words[(a - BASE) // 4]
        ends['push' if w >> 16 == 0xE92D else 'zero' if not w else 'other'] += 1
    print('what the gaps begin with', dict(ends))
    named = [(a, at[a][1]) for a in st if not re.match(r'(FUN|fn|sub|func)_|thunk', at[a][1])]
    print(len(named), 'named;', len(data), 'data names')
    json.dump({'at': {f'{a:08X}': at[a] for a in st}, 'gaps': gaps}, open(ROOT + '/build/redpepper.json', 'w'))
    os.makedirs(ROOT + '/config/names', exist_ok=True)
    for what, rows in (('functions', named), ('data', sorted({(here(a), n) for a, n in data if here(a) is not None}))):
        with open(f'{ROOT}/config/names/redpepper_{what}.txt', 'w', encoding='utf-8', newline='\n') as f:
            f.write('# Names from the RedPepper project (https://github.com/3dsdecomp/redpepper), with the addresses of the USA version (rev 1).\n')
            f.writelines(f'{a:08X} {n}\n' for a, n in rows if re.fullmatch(r'[\w$.]+', n))
    return at, named, data


if __name__ == '__main__':
    main(sys.argv[1])
