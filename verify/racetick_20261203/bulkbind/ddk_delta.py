# RACE-TICK-BULK-BIND-62: ddkobj summary of this tree against a previous summary (the head's or the last checkpoint's):
# counts, refusals, units that left IDENTICAL, newly DIFFERENT / not-in-map with their BYTECHECK row and hooks.csv c4 route.
# Usage (worktree root): py -3.12 verify/racetick_20261203/bulkbind/ddk_delta.py <prev summary json> <out txt>
import csv, json, re, sys

prev, out = json.load(open(sys.argv[1])), sys.argv[2]
cur = json.load(open('mashedmod/build/ddkobj/ddkobj_summary.json'))
bc = {r['rva']: r for r in csv.DictReader(open('mashedmod/build/ddkobj/BYTECHECK.tsv'), delimiter='\t')}
c4 = {}
for r in csv.reader(open('hooks.csv', encoding='utf-8', errors='replace')):
    if r:
        m = re.search(r'c4=([a-z-]+)', ' '.join(r))
        c4['0x' + r[0]] = m.group(1) if m else ''
L = []
for k in ('identical', 'different', 'not_in_map', 'functions', 'units', 'units_linked'):
    L.append('%s %s -> %s' % (k, prev.get(k), cur.get(k)))
L.append('refusals %s -> %s' % (prev.get('refusals'), cur.get('refusals')))
ident_prev = set()
# a function that was IDENTICAL before is one not DIFFERENT and not not-in-map then; only rvas in both runs are compared
for name, a, b in (('newly DIFFERENT', set(cur['different_rvas']), set(prev['different_rvas'])),
                   ('no longer DIFFERENT', set(prev['different_rvas']), set(cur['different_rvas'])),
                   ('newly not-in-map', set(cur['not_in_map_rvas']), set(prev['not_in_map_rvas'])),
                   ('no longer not-in-map', set(prev['not_in_map_rvas']), set(cur['not_in_map_rvas']))):
    d = sorted(a - b)
    L.append('%s: %d' % (name, len(d)))
    for r in d:
        x = bc.get(r, {})
        L.append('  %s c4=%s size %s diff_bytes %s first_diff %s src %s' % (r, c4.get(r, '-'), x.get('size'),
                                                                         x.get('diff_bytes'), x.get('first_diff'), x.get('src')))
open(out, 'w', newline='\n').write('\n'.join(L) + '\n')
print('\n'.join(L))
