"""widen.py RESULTS.json OUT.txt: lines for amend.py. A parameter declared as a small number although a caller hands on a whole one
that the game doesn't cut: it is a plain s32, and whoever gets it next will be asked the same."""
import glob, json, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import draft, names
db = draft.database()
r = json.load(open(sys.argv[1], encoding='utf-8'))
want, others = {}, 0
for a, v in r.items():
    note = v[1].split(' | typed: ')[-1]
    m = re.search(r'call \d+ \((\S+)\): argument (\d+) is 0x(\w+) in the game, 0x(\w+) in ours', note)
    if not m or not ('WRONG' in note or v[0] == 'WRONG'):
        continue
    x, y = int(m[3], 16), int(m[4], 16)
    if y not in (x & 0xFF, x & 0xFFFF, ((x & 0xFF ^ 0x80) - 0x80) & 0xFFFFFFFF, ((x & 0xFFFF ^ 0x8000) - 0x8000) & 0xFFFFFFFF, int(x != 0)):
        others += 1
        continue
    n = m[1]
    t = [int(n[5:], 16)] if n.startswith('func_') else [b for b, f in db.at.items() if (f['cls'] + '::' if f['cls'] else '') + f['name'] == n]
    for b in t:
        want.setdefault(b, {}).setdefault(int(m[2]), []).append((a, x, y))
out, done = [], set()
def place(f, reg):
    i = 0 if f['static'] or not f['cls'] else 1
    if f['ret'][0] == 'class' and db.size(f['ret']) > 4:
        i += 1
    for n, t in f['ps']:
        if t[0] == 'float':
            continue
        if t[0] == 'int' and t[1] == 8:
            i += i & 1
        if i == reg:
            return n, t
        i += 2 if t[0] == 'int' and t[1] == 8 else 1
    return None
todo = {}
for b, regs in want.items():
    f = db.at.get(b)
    for k in regs:
        p = f and place(f, k)
        if p and p[1][0] in ('int', 'enum') and (p[1][1] if p[1][0] == 'int' else db.size(p[1])) < 4 and p[1][0] == 'int':
            todo.setdefault(b, []).append(p[0])
        else:
            print(f'{b:08X}', f and f['cls'] + '::' + f['name'], 'argument', k, 'is', p, 'from', regs[k][0][0])
for p in sorted(glob.glob(names.PLACE + '/*.txt')):
    for l in open(p, encoding='utf-8'):
        l = l.rstrip('\n')
        m = re.match(r'(?:func|template) (\w{8}) ', l)
        if m and int(m[1], 16) in todo:
            s = l
            for n in todo[int(m[1], 16)]:
                s = re.sub(rf'(?<=[(,] )(?:u8|s8|u16|s16|bool) (?={n}[,)])|(?<=\()(?:u8|s8|u16|s16|bool) (?={n}[,)])', 's32 ', s)
            if s != l:
                out.append(f'{os.path.basename(p)}\t{l}\t{s}')
                done.add(int(m[1], 16))
for b, ns in todo.items():                                                  # virtual ones: their slot's line
    f = db.at[b]
    if b in done:
        continue
    hit = 0
    for p in sorted(glob.glob(names.PLACE + '/*.txt')):
        for l in open(p, encoding='utf-8'):
            l = l.rstrip('\n')
            m = re.match(r'slot (\S+) \w+ .*?\b' + re.escape(f['name']) + r'\(', l)
            if m and (m[1] == f['cls'] or m[1] in db.bases(f['cls'])):
                s = l
                for n in ns:
                    s = re.sub(rf'(?<=[(,] )(?:u8|s8|u16|s16|bool) (?={n}[,)])|(?<=\()(?:u8|s8|u16|s16|bool) (?={n}[,)])', 's32 ', s)
                if s != l:
                    out.append(f'{os.path.basename(p)}\t{l}\t{s}'); hit = 1
    if not hit:
        print(f'{b:08X}', f['cls'] + '::' + f['name'], ns, 'has no line')
out = list(dict.fromkeys(out))
open(sys.argv[2], 'w', encoding='utf-8', newline='\n').write('\n'.join(out) + '\n' * bool(out))
print(len(out), 'lines;', others, 'other differences')
