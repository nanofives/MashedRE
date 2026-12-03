"""BIND-ALIAS-EXISTING-118: order the 118 + 12 rvas in census order and append the new ones to the bulk roots.

Census order (the RACE-TICK-BULK-BIND-62-B convention, bulk roots.txt:532): verify/census_tick1_20261203/tick1_ordered.tsv
(first_order), then ticks1_300_set.tsv, then the rest by rva. Writes order.tsv (rva, source list, census key) and, with
--apply, appends the rvas not already in state/bulk/roots.txt under one comment line.
"""
import csv, os, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OUT = os.path.dirname(os.path.abspath(__file__))
C = os.path.join(ROOT, 'verify', 'census_tick1_20261203')
ROOTS = os.path.join(ROOT, 're', 'tools', 'bind', 'state', 'bulk', 'roots.txt')


def rows(p):
    with open(p, newline='', encoding='utf-8') as f:
        return list(csv.DictReader(f, delimiter='\t'))


def norm(v):
    return v.strip().lower().replace('0x', '').zfill(8)


want = {}
for r in rows(os.path.join(OUT, 'roots_118.tsv')):
    want[norm(r['rva'])] = 'race526'
for r in rows(os.path.join(OUT, 'tick1_12.tsv')):
    want.setdefault(norm(r['rva']), 'tick1')
key = {}
for r in rows(os.path.join(C, 'tick1_ordered.tsv')):
    v = norm(r['rva'])
    if v in want and v not in key:
        key[v] = (0, int(r['first_order']))
for i, r in enumerate(rows(os.path.join(C, 'ticks1_300_set.tsv'))):
    v = norm(r['rva'])
    if v in want and v not in key:
        key[v] = (1, i)
order = sorted(want, key=lambda v: key.get(v, (2, int(v, 16))))
have = set()
with open(ROOTS, encoding='utf-8') as f:
    for line in f:
        s = line.strip()
        if s and not s.startswith('#'):
            have.add(norm(s))
new = [v for v in order if v not in have]
with open(os.path.join(OUT, 'order.tsv'), 'w', encoding='utf-8', newline='\n') as f:
    f.write('rva\tlist\tcensus_key\tin_bulk_roots\n')
    for v in order:
        f.write('%s\t%s\t%s\t%s\n' % (v, want[v], key.get(v, (2, 'rva')), 'yes' if v in have else 'no'))
print('wanted', len(want), 'already bulk roots', len(want) - len(new), 'new', len(new),
      'by key', {k: sum(1 for v in order if key.get(v, (2,))[0] == k) for k in (0, 1, 2)})
if '--apply' in sys.argv and new:
    with open(ROOTS, 'a', encoding='utf-8', newline='\n') as f:
        f.write('# BIND-ALIAS-EXISTING-118 (run 63): race526 never-attempted dry-run reuse rows (verify/tick1_distance_20261203/'
                'race526_reconcile.tsv @ d326eb381) plus the 12 tick-1 rows with an exe body outside the plans, census order\n')
        for v in new:
            f.write(v + '\n')
    print('appended', len(new))
