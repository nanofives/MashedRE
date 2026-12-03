"""BIND-ALIAS-EXISTING-118: append state/bulk/moved.tsv lines for every 'moved, not named' line a selftest log prints
(rva, old line, new line, cause). usage: py -3.12 moved_add.py <selftest log>"""
import os, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
MV = os.path.join(ROOT, 're', 'tools', 'bind', 'state', 'bulk', 'moved.tsv')
TAG = 'BIND-ALIAS-EXISTING-118 (run 63)'
mine = set()
with open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'order.tsv'), encoding='utf-8') as f:
    next(f)
    for line in f:
        mine.add(line.split('\t')[0])
out = []
for line in open(sys.argv[1], encoding='utf-8', errors='replace'):
    if 'moved, not named:' not in line:
        continue
    rest = line.split('moved, not named:', 1)[1].strip()
    rva, pair = rest.split(' | ', 1)
    old, new = pair.split(' -> ', 1)
    if rva == 'totals':
        cause = 'plan totals after the moves (%s: 128 bulk roots + 8 ddkcrt + 1 alias; supersedes the totals rows above)' % TAG
    elif rva in mine:
        sym = new.split()[2] if len(new.split()) > 2 else '?'
        cause = '%s: bulk root (race526 dry-run reuse / tick-1 exe body outside the plans): %s -> reuse, now bound as %s (RVA 0x%s)' % (
            TAG, 'stop' if old != '-' else '-', sym, rva)
    else:
        cause = ('%s: new listing line of the bulk plan with this row\'s roots (not a root of this row; plan.json %s); '
                 'absent from the head plan 1bd70d44b' % (TAG, new.split()[1]))
    out.append('\t'.join((rva, old, new, cause)))
with open(MV, 'a', encoding='utf-8', newline='\n') as f:
    for l in out:
        f.write(l + '\n')
print('appended', len(out))
