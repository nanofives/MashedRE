# RACE-FRAME-WALL-00426030: state of every census wall (classes from classify.py) on the head tree, same state names as
# cut_join.py (verify/raceload_20261202/cut_walls.tsv): bound (an exe body in any binder plan: bind / reuse), c4_unbound
# (hooks.csv C4, a named stop in every plan that lists it), source_not_c4 (a re/match source, not C4), no_source (hooks.csv
# row, no source), no_row (no hooks.csv row). Size = re/console/pc_funcs.csv body_size, else the slot table's flow-walk size.
# Match % = best_pct of re/analysis/match_ledger.tsv, else the highest PROVISIONAL.tsv percentage, else '-'.
#   py -3.12 wall_states.py <classes tsv> <out tsv> [plan_dir_override]
import csv, glob, json, os, re, sys

W = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..'))
cls_tsv, out_tsv = sys.argv[1], sys.argv[2]
rows = [l.rstrip('\n').split('\t') for l in open(cls_tsv)]
hdr, rows = rows[0], rows[1:]
size = {}
for l in open(os.path.join(W, 're/console/pc_funcs.csv')):
    if l.startswith('0x'):
        e, be, sz = l.split(',')[:3]; size[int(e, 16)] = int(sz)
for r in [l.rstrip('\n').split('\t') for l in open(os.path.join(W, 'verify/raceload_20261201/stop563020/wall_table_classes.tsv'))][1:]:
    size.setdefault(int(r[1], 16), int(r[2]))
hooks = {}
with open(os.path.join(W, 'hooks.csv'), encoding='utf-8', errors='replace') as f:
    for r in csv.reader(f):
        if r and re.match(r'^(0x)?[0-9a-fA-F]{8}$', r[0]):
            hooks[int(r[0], 16)] = r
led = {}
for l in open(os.path.join(W, 're/analysis/match_ledger.tsv'), encoding='utf-8', errors='replace'):
    p = l.rstrip('\n').split('\t')
    if p[0].startswith('0x'):
        led[int(p[0], 16)] = (p[1], p[3])
prov = {}
for l in open(os.path.join(W, 're/match/PROVISIONAL.tsv'), encoding='utf-8', errors='replace'):
    p = l.rstrip('\n').split('\t')
    if p and re.match(r'^(0x)?[0-9a-fA-F]{8}$', p[0]):
        prov[int(p[0], 16)] = p
srcs = {}
for fpath in glob.glob(os.path.join(W, 're/match/**/*.c'), recursive=True):
    m = re.match(r'([0-9a-f]{8})\.c$', os.path.basename(fpath))
    if m:
        srcs.setdefault(int(m.group(1), 16), []).append(os.path.relpath(fpath, W).replace('\\', '/'))
plans = {}
for p in ('raceload', 'raceframe', 'renderframe', 'audio', 'bulk', 'gates'):
    fp = os.path.join(W, 're/tools/bind/state/%s/plan.json' % p)
    if os.path.exists(fp):
        plans[p] = json.load(open(fp))
out = [hdr + ['size', 'confidence', 'state', 'bound_in', 'stop_in', 'match_pct', 'source']]
for r in rows:
    rva = int(r[0], 16)
    k = '%08x' % rva
    bound = [p + ':' + v[0] for p, d in plans.items() for kk, v in d.items() if kk == k and v and v[0] in ('bind', 'reuse')]
    stops = [p for p, d in plans.items() for kk, v in d.items() if kk == k and v and v[0] == 'stop']
    h = hooks.get(rva)
    conf = h[3] if h else ''
    src = ';'.join(sorted(srcs.get(rva, [])))
    pct = led[rva][1] if rva in led else '-'
    if bound:
        st = 'bound'
    elif not h:
        st = 'no_row' if not src else 'source_not_c4'
    elif conf == 'C4':
        st = 'c4_unbound'
    elif src:
        st = 'source_not_c4'
    else:
        st = 'no_source'
    out.append(r + [str(size.get(rva, '')), conf, st, ','.join(bound), ','.join(stops), pct, src])
open(out_tsv, 'w').write('\n'.join('\t'.join(x) for x in out) + '\n')
ci = len(hdr) - 1
tot = {}
for x in out[1:]:
    if not x[ci].endswith('A') or x[ci].startswith('marker'):
        continue
    s = x[ci + 3]
    t = tot.setdefault(s, [0, 0, []]); t[0] += 1; t[1] += int(x[ci + 1] or 0); t[2].append(x)
for s, (n, b, xs) in sorted(tot.items()):
    pcts = [float(x[ci + 6]) for x in xs if x[ci + 6] not in ('-', '')]
    rng = ('%.1f-%.1f' % (min(pcts), max(pcts))) if pcts else '-'
    print('%-14s n %3d bytes %6d match%% %s' % (s, n, b, rng))
    for x in sorted(xs, key=lambda x: -int(x[ci + 1] or 0)):
        print('    %s %5s B %-4s calls %4s stop_in %-30s %s %s' % (x[0], x[ci + 1], x[ci + 2], x[ci - 1], x[ci + 5], x[ci + 6], x[ci + 4]))
