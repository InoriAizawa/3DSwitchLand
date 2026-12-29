"""layout.py: whether every class of all.hpp has the size and every field the place that the names say. Needs TYPES and DRAFTS."""
import re, subprocess, sys
sys.path.insert(0, sys.path[0])
import check, decl, draft
db = decl.database()
path = f'{draft.DRAFTS}/layout.cpp'
hpp = open(f'{draft.DRAFTS}/all.hpp', encoding='utf-8').read()
there = set(re.findall(r'^(?:class|struct) ([\w:]+)[^;\n]*$', hpp, re.M)) | set(re.findall(r'^(?:class|struct) ([\w:]+)\s*(?::[^\n]*)?\n\{', hpp, re.M))
lines = ['#include "all.hpp"', '#include "Raw.hpp"']
for n, d in db.classes.items():
    if n.split('::')[-1] not in {x.split('::')[-1] for x in there} or '<' in n:
        continue
    if d['size']:
        lines.append(f'_Static_assert(sizeof({n}) == {d["size"]:#x}, "{n} size {d["size"]:X}");')
    for f in d['fields']:
        if f[0] and re.fullmatch(r'\w+', f[1]):
            lines.append(f'_Static_assert(__builtin_offsetof({n}, {f[1]}) == {f[0]:#x}, "{n}.{f[1]} at {f[0]:X}");')
import concurrent.futures as cf


def ask(k):
    p = path.replace('.cpp', f'{k}.cpp')
    open(p, 'w', encoding='utf-8', newline='\n').write('\n'.join(lines[:2] + lines[2 + k::12]) + '\n')
    return subprocess.run([check.CLANG, *check.FLAGS, *check.INCLUDE, '-w', '-ferror-limit=0', '-fno-access-control', '-fno-caret-diagnostics', '-I', draft.DRAFTS, '-fsyntax-only', p],
                          capture_output=True, text=True, encoding='utf-8', errors='replace').stderr


with cf.ThreadPoolExecutor(12) as ex:
    err = '\n'.join(ex.map(ask, range(12)))
seen, what = [], None
for x in err.split('\n'):
    if m := re.search(r'static assertion failed[^:]*: (.*)$', x):
        what = m[1]
    elif what and (m := re.search(r"evaluates to '(\d+) == (\d+)'", x)):
        seen.append((what, m[1], m[2]))
        what = None
other = [x for x in err.split('\n') if 'error:' in x and 'static assertion' not in x]
print(len(lines), 'checks;', len(seen), 'wrong;', len(other), 'could not be asked')
for what, a, b in seen:
    print(f'  {what}: is {int(a):X}')
for x in other[:int(sys.argv[1]) if len(sys.argv) > 1 else 5]:
    print('   ', x[-160:])
