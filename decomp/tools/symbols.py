"""Real names (config/names, mangled) say more than what a function is called: whose it is, what it gets, which place in the tables of
virtual functions it takes. Writes that as lines of config/types (tools/names.py says how they look).

  symbols.py FILE.txt      writes config/types/FILE.txt
"""
import collections
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check  # noqa: E402
import classes  # noqa: E402
import decl  # noqa: E402
import draft  # noqa: E402
import names  # noqa: E402
from game import ROOT, the_game  # noqa: E402

INTS = {'int': 's32', 'unsigned int': 'u32', 'long': 's32', 'unsigned long': 'u32', 'float': 'f32', 'double': 'f64', 'bool': 'bool', 'char': 'char', 'unsigned char': 'u8', 'signed char': 's8',
        'short': 's16', 'unsigned short': 'u16', 'void': 'void', 'wchar_t': 'char16', 'long long': 's64', 'unsigned long long': 'u64'}
SAME = (('sead::SafeStringBase<char>', 'sead::SafeString'), ('sead::Vector3<float>', 'sead::Vector3f'), ('sead::SafeStringBase<wchar_t>', 'sead::WSafeString'))


def split(s):
    out, depth, cur = [], 0, ''
    for c in s:
        depth += (c in '<(') - (c in '>)')
        if c == ',' and not depth:
            out.append(cur.strip())
            cur = ''
        else:
            cur += c
    return out + ([cur.strip()] if cur.strip() else [])


def main(to):
    into = f'{names.PLACE}/{to}'
    if os.path.exists(into):
        os.remove(into)
    db, game = draft.database(), the_game()
    sym = [(a, n) for a, n in game.symbols if n.startswith('_Z')]
    text = subprocess.run([check.FILT], input='\n'.join(n for _, n in sym), capture_output=True, text=True).stdout.split('\n')
    fs, ns = {}, {n: o for o, n in names.classes().items()}
    for (a, m), s in zip(sym, text):
        for x, y in SAME:
            s = s.replace(x, y)
        q = re.fullmatch(r'(?:non-virtual thunk to )?(.*?)\((.*)\)( const)?', s)
        if q and a in db.at and 'thunk' not in s and '<' not in q[1] and 'operator' not in q[1] and '(' not in q[1]:
            fs[a] = q[1], [p for p in split(q[2]) if p != 'void']
    votes = collections.defaultdict(collections.Counter)                    # our class -> the real one's name

    def bare(p):
        return re.sub(r'\bconst\b|[*&]', '', p).strip()

    def vote(t, name, n=1):
        while t and t[0] in ('ptr', 'ref'):
            t = t[1]
        if t and t[0] == 'class' and re.match(r'[CS]_', t[1]) and re.fullmatch(r'(\w+::)*[A-Z]\w*', name):
            votes[t[1]][name] += n
    known = set()
    for a, (n, ps) in fs.items():
        f, (cls, _, last) = db.at[a], n.rpartition('::')
        mine = [('ptr', ('class', f['cls']))] * (bool(f['cls']) and not f['static']) + [t for _, t in f['ps']]
        if cls and last.lstrip('~') == cls.split('::')[-1] and mine:
            vote(mine[0], cls, 5)
        whole = ([cls + '*'] if cls and len(mine) == len(ps) + 1 and last[:1] != '~' else []) + ps
        known |= {bare(p) for p in ps}
        if len(whole) == len(mine):
            for p, t in zip(whole, mine):
                if '*' in p or '&' in p:
                    vote(t, bare(p))
    out, taken = [], set(db.classes)
    pairs = sorted(((c, k, n) for k, v in votes.items() for n, c in v.items()), reverse=True)
    real, spaces = {}, {'sead', 'al', 'rp', 'nn'}
    for c, k, n in pairs:
        if k in real or n in taken or n in real.values() or votes[k].most_common(1)[0][0] != n:
            continue
        if '::' in n and n.split('::')[0] not in spaces:
            continue
        real[k] = n
    if 'C_00336F64' in db.classes:
        real['C_00336F64'] = 'al::Nerve'
        real = {c: m for c, m in real.items() if m != 'al::Nerve' or c == 'C_00336F64'}
    out += [f'class {k} {n}' for k, n in sorted(real.items())]
    have = {**{n: n for n in db.classes if n not in real}, **{n: k for k, n in real.items()}}

    def typed(p, t):
        """The real type if everything in it is known, else ours."""
        b, stars = bare(p), ''.join(re.findall(r'[*&]', p))
        if b in INTS or b in have:
            return ('const ' if p.startswith('const ') or ' const' in p.split('*')[0] else '') + INTS.get(b, b) + stars
        return decl.text(t)
    slots = {}
    said = {int(key, 16) for file, _, k, key, _ in names.lines() if k == 'func'}
    for a, (n, ps) in sorted(fs.items()):
        if a in said:                                                       # somebody knows more
            continue
        f, (cls, _, last) = db.at[a], n.rpartition('::')
        space = cls and cls not in have and re.fullmatch(r'[a-z]\w*(::[a-z]\w*)*', cls)          # functions of a namespace
        cls_ = cls if cls in have else ''
        mine = [t for _, t in f['ps']]
        member = bool(f['cls']) and not f['static']
        if f['kind'] or last[:1] == '~':
            if f['kind'] == 'ctor' and len(ps) == len(mine) and cls_:
                out.append(f'func {a:08X} {cls}::{last}({", ".join(typed(p, t) + f" a{i + 1}" for i, (p, t) in enumerate(zip(ps, mine)))})')
            continue
        if cls and cls not in have and last == cls.split('::')[-1]:         # the constructor of a class that nobody knows yet
            continue
        if cls_ and not member and len(mine) == len(ps) + 1:
            mine = mine[1:]
        elif len(mine) != len(ps):
            mine = [None] * len(ps) if all(bare(p) in INTS or bare(p) in have for p in ps) and len(ps) < len(mine) + 2 else None
        if mine is None:
            continue
        args = ', '.join(typed(p, t) + f' a{i + 1}' for i, (p, t) in enumerate(zip(ps, mine)))
        if f['virtual'] and f['cls']:
            i = next((i for i, s in enumerate(db.slots(f['cls'])) if s[0] == f['name']), None)
            if i is not None:
                root = db.root(f['cls'], i)
                if root in db.made and re.match(r'[vs]f[0-9A-F]+', f['name']):
                    slots.setdefault((real.get(root, root), i), f'{decl.text(f["ret"])} {last}({args})')
                continue
        static = 'static ' if cls_ and not member and len(db.at[a]['ps']) == len(ps) else ''
        out.append(f'func {a:08X} {static}{decl.text(f["ret"])} {cls + "::" if cls_ or space else ""}{last}({args})')
    out += [f'slot {c} {i * 4:02X} {s}' for (c, i), s in sorted(slots.items())]
    with open(into, 'w', encoding='utf-8', newline='\n') as f:
        f.write('# Made from the real names in config/names by tools/symbols.py.\n' + '\n'.join(out) + '\n')
    while True:                                                             # what doesn't fit goes out again
        r = subprocess.run([sys.executable, ROOT + '/tools/names.py'], capture_output=True, text=True, encoding='utf-8', env={**os.environ, 'PYTHONIOENCODING': 'utf-8'})
        wrong = {int(m[1]): m[2] for m in re.finditer(rf'^{re.escape(to)}:(\d+): (.*)', r.stdout, re.M)}
        if not wrong:
            break
        print(*list(wrong.values())[:40], sep='\n')
        lines = open(into, encoding='utf-8').read().split('\n')
        with open(into, 'w', encoding='utf-8', newline='\n') as f:
            f.write('\n'.join(s for i, s in enumerate(lines, 1) if i not in wrong))
    print(r.stdout[-300:], r.stderr[-1500:], len(fs), 'functions,', len(real), 'classes')


if __name__ == '__main__':
    main(sys.argv[1])
