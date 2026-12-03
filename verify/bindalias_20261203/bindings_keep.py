"""BIND-ALIAS-EXISTING-118: `bindings --profile bulk` re-tags every bulk row with this step (rule 14 drift). Keep the
base commit's BINDINGS.tsv rows and take the tool's row only for the rvas this row binds (order.tsv). Prints counts.
usage: py -3.12 bindings_keep.py <base commit>"""
import os, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
B = 'verify/porttop_20261108/BINDINGS.tsv'
mine = set()
with open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'order.tsv'), encoding='utf-8') as f:
    next(f)
    for line in f:
        mine.add('0x' + line.split('\t')[0])
base = subprocess.run(['git', 'show', '%s:%s' % (sys.argv[1], B)], cwd=ROOT, capture_output=True, text=True,
                      encoding='utf-8', check=True).stdout.splitlines()
with open(os.path.join(ROOT, B), encoding='utf-8') as f:
    new = f.read().splitlines()
newrow = {l.split('\t')[0]: l for l in new[1:] if l.strip()}
out, seen, took = [base[0]], set(), 0
for l in base[1:]:
    k = l.split('\t')[0]
    seen.add(k)
    if k in mine and k in newrow and newrow[k] != l:
        out.append(newrow[k]); took += 1
    else:
        out.append(l)
added = [newrow[k] for k in newrow if k not in seen]
out += added
with open(os.path.join(ROOT, B), 'w', encoding='utf-8', newline='\n') as f:
    f.write('\n'.join(out) + '\n')
print('kept base rows', len(base) - 1, 'replaced (this row\'s rvas)', took, 'added', len(added),
      'of them not this row\'s', sum(1 for l in added if l.split('\t')[0] not in mine))
