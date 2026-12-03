# RACE-TICK-CENSUS-TICK1-ORIG: census_<stage>.bin (detorig.js censusArm records, u32 x 12 per site) -> tick1_ordered.tsv,
# ticks1_300_set.tsv, summary.txt. State per function on the tree <W> with the rules of
# verify/raceload_20261202/framewall/wall_states.py: bound (bind / reuse in any re/tools/bind/state/<plan>/plan.json),
# no_row (no hooks.csv row, no re/match source), source_not_c4 (a re/match/**/<rva>.c, not C4; also no row + source),
# c4_unbound (hooks.csv C4, not bound), no_source (hooks.csv row, no source). Size = re/console/pc_funcs.csv body_size,
# else the wall_table_classes.tsv flow-walk size. Match % = re/analysis/match_ledger.tsv best_pct, else '-'.
# hooks.csv base-relative rows (rva < 0x00400000) are looked up at rva + 0x00400000 (wall_states.py does not; noted).
#   py -3.12 analyze.py <W> <run dir> <stage: final|end|t1> <out dir>
import bisect, csv, glob, json, os, re, struct, sys
from collections import defaultdict

W, run, stage, od = sys.argv[1:5]
IMG = 0x00400000
NR = 12
meta = json.load(open(os.path.join(run, 'census_%s.json' % stage)))
raw = open(os.path.join(run, 'census_%s.bin' % stage), 'rb').read()
n = meta['n']
recs = [struct.unpack_from('<12I', raw, i * NR * 4) for i in range(n)]
st = meta['stats']
arm = json.load(open(os.path.join(run, 'census_arm.json')))
skipped = {int(x[0], 16) for x in arm['skipped']}

size, bodies = {}, []
for l in open(os.path.join(W, 're/console/pc_funcs.csv')):
    if l.startswith('0x'):
        e, be, sz, nm = l.rstrip('\n').split(',')[:4]
        size[int(e, 16)] = int(sz); bodies.append((int(e, 16), int(be, 16), nm))
bodies.sort()
for r in [l.rstrip('\n').split('\t') for l in open(os.path.join(W, 'verify/raceload_20261201/stop563020/wall_table_classes.tsv'))][1:]:
    size.setdefault(int(r[1], 16), int(r[2]))
hooks = {}
with open(os.path.join(W, 'hooks.csv'), encoding='utf-8', errors='replace') as f:
    for r in csv.reader(f):
        if r and re.match(r'^(0x)?[0-9a-fA-F]{8}$', r[0]):
            v = int(r[0], 16); hooks[v + IMG if v < IMG else v] = r
led = {}
for l in open(os.path.join(W, 're/analysis/match_ledger.tsv'), encoding='utf-8', errors='replace'):
    p = l.rstrip('\n').split('\t')
    if p[0].startswith('0x'):
        led[int(p[0], 16)] = p[3]
prov = set()
for l in open(os.path.join(W, 're/match/PROVISIONAL.tsv'), encoding='utf-8', errors='replace'):
    p = l.split('\t')
    if p and re.match(r'^(0x)?[0-9a-fA-F]{8}$', p[0]):
        prov.add(int(p[0], 16))
srcs = defaultdict(list)
for fpath in glob.glob(os.path.join(W, 're/match/**/*.c'), recursive=True):
    m = re.match(r'([0-9a-f]{8})\.c$', os.path.basename(fpath))
    if m:
        srcs[int(m.group(1), 16)].append(os.path.relpath(fpath, W).replace('\\', '/'))
plans = {}
for p in ('raceload', 'raceframe', 'renderframe', 'audio', 'bulk', 'gates'):
    fp = os.path.join(W, 're/tools/bind/state/%s/plan.json' % p)
    if os.path.exists(fp):
        plans[p] = json.load(open(fp))


def state(va):
    k = '%08x' % va
    bound = [p + ':' + d[k][0] for p, d in plans.items() if k in d and d[k] and d[k][0] in ('bind', 'reuse')]
    stops = [p for p, d in plans.items() if k in d and d[k] and d[k][0] == 'stop']
    h = hooks.get(va)
    conf = h[3] if h else ''
    src = ';'.join(sorted(srcs.get(va, [])))
    if bound: s = 'bound'
    elif not h: s = 'no_row' if not src else 'source_not_c4'
    elif conf == 'C4': s = 'c4_unbound'
    elif src: s = 'source_not_c4'
    else: s = 'no_source'
    return s, conf, ','.join(bound), ','.join(stops), (led.get(va, '-')), src, (h[2] if h else ''), (h[1] if h else '')


def owner(a):
    i = bisect.bisect_right(bodies, (a, 0xffffffff, '')) - 1
    if i >= 0 and bodies[i][0] <= a < bodies[i][1]:
        return '0x%08x' % bodies[i][0]
    if not (0x00401000 <= a < 0x005cb451):
        return 'ext'
    return ('~0x%08x' % bodies[i][0]) if i >= 0 else '?'   # outside every pc_funcs body: nearest preceding entry


def fmt_state(x):
    tn, it, mn = x >> 2, (x >> 1) & 1, x & 1
    where = 'pre' if tn == 0 else ('tick%d' % tn if it else 'after_tick%d' % tn)
    return where + ('' if mn else ':other_thread')


os.makedirs(od, exist_ok=True)
H = ['first_order', 'rva', 'name', 'calls_pre_tick1', 'calls_tick1', 'first_caller_fn', 'first_return_addr', 'first_where',
     'first_tid', 'size', 'state', 'confidence', 'match_pct', 'provisional', 'bound_in', 'stop_in', 'subsystem', 'source']
t1 = []
for r in recs:
    va = r[0]
    if not r[7]: continue
    tn, it, mn = r[10] >> 2, (r[10] >> 1) & 1, r[10] & 1
    # main-thread calls before enter#1 or inside tick 1, or a first call on another thread inside that window
    if r[2] or r[3] or (not mn and (tn == 0 or (tn == 1 and it))):
        t1.append(r)
t1.sort(key=lambda r: r[7])
rows1 = []
for i, r in enumerate(t1, 1):
    s, conf, b, sp, pct, src, sub, nm = state(r[0])
    rows1.append([str(i), '0x%08x' % r[0], nm, str(r[2]), str(r[3]), owner(r[8]), '0x%08x' % r[8], fmt_state(r[10]), str(r[9]),
                  str(size.get(r[0], '')), s, conf, pct, 'y' if r[0] in prov else '', b, sp, sub, src])
with open(os.path.join(od, 'tick1_ordered.tsv'), 'w', newline='\n') as f:
    f.write('\t'.join(H) + '\n')
    for x in rows1: f.write('\t'.join(x) + '\n')
H2 = ['rva', 'name', 'calls_in_ticks_1_300', 'calls_span_enter1_leave300', 'calls_between_ticks', 'calls_tick1', 'calls_pre_tick1',
      'calls_other_threads', 'first_order', 'first_where', 'size', 'state', 'confidence', 'match_pct', 'provisional', 'bound_in', 'stop_in', 'subsystem', 'source']
rows2 = []
for r in sorted((r for r in recs if r[7]), key=lambda r: r[7]):
    s, conf, b, sp, pct, src, sub, nm = state(r[0])
    rows2.append(['0x%08x' % r[0], nm, str(r[4]), str(r[5]), str(r[11]), str(r[3]), str(r[2]), str(r[6]), str(r[7]), fmt_state(r[10]),
                  str(size.get(r[0], '')), s, conf, pct, 'y' if r[0] in prov else '', b, sp, sub, src])
with open(os.path.join(od, 'ticks1_300_set.tsv'), 'w', newline='\n') as f:
    f.write('\t'.join(H2) + '\n')
    for x in rows2: f.write('\t'.join(x) + '\n')


def tot(rows, si, szi, pick):
    t = defaultdict(lambda: [0, 0])
    for x in rows:
        if pick(x):
            t[x[si]][0] += 1; t[x[si]][1] += int(x[szi] or 0)
            t['ALL'][0] += 1; t['ALL'][1] += int(x[szi] or 0)
    return t


L = []
L.append('RACE-TICK-CENSUS-TICK1-ORIG census, run %s stage %s (clock N %s)' % (os.path.basename(run), stage, meta['n_clock']))
L.append('stats: ' + ', '.join('%s=%d' % (k, st[i]) for i, k in enumerate(
    ['armed', 'seq', 'tick_enters', 'in_tick', 'tick_va', 'retbp', 'retbp_byte', 'retbp_active', 'main_tid', 'done', 'limit', 'seq_leave1',
     'foreign_int3', 'stray_ss', 'pend_overflow', 'gtid', 'ixlo', 'ixhi', 'sites', 'hits', 't1_done', 'nested', 'retbp_other', 'last_stray_eip',
     'seq_done', 'hits_after_done', 'seq_enter1', 'skipped']) if k not in ('gtid', 'ixlo', 'ixhi', 'retbp_byte')))
L.append('sites %d, armed %d, skipped (agent Interceptor hooks, live byte != disk byte, not counted): %s' % (arm['sites'], arm['armed'], ' '.join(x[0] for x in arm['skipped'])))
for title, rows, si, szi, pick in (
        ('tick 1 window (anchor -> leave of 0x004111c0 enter#1), main thread or first seen there', rows1, 10, 9, lambda x: True),
        ('  of which called inside tick 1 (main thread)', rows1, 10, 9, lambda x: int(x[4]) > 0),
        ('ticks 1-300 (inside 0x004111c0 enter#k..leave#k, main thread)', rows2, 11, 10, lambda x: int(x[2]) > 0),
        ('span enter#1 -> leave#300 (main thread, in or between ticks)', rows2, 11, 10, lambda x: int(x[3]) > 0),
        ('anywhere after the anchor, any thread', rows2, 11, 10, lambda x: True)):
    t = tot(rows, si, szi, pick)
    L.append(title)
    for k in ('bound', 'c4_unbound', 'source_not_c4', 'no_source', 'no_row', 'ALL'):
        L.append('  %-14s n %5d bytes %8d' % (k, t[k][0], t[k][1]))
STOPS = [0x00538d60, 0x0046b1c0, 0x00412190, 0x00559ee0, 0x00454a20, 0x0045ba10, 0x004b5750]
L.append('run 61 stops in the tick-1 list (first_order / calls_pre_tick1 / calls_tick1 / first_where / state):')
o1 = {int(x[1], 16): x for x in rows1}
o2 = {int(x[0], 16): x for x in rows2}
for v in STOPS:
    x = o1.get(v)
    if x: L.append('  0x%08x order %s pre %s tick1 %s %s %s caller %s' % (v, x[0], x[3], x[4], x[7], x[10], x[5]))
    else:
        y = o2.get(v)
        L.append('  0x%08x not in the tick-1 window%s' % (v, (' (first seen %s, ticks1-300 calls %s)' % (y[9], y[2])) if y else ', not executed after the anchor'))
open(os.path.join(od, 'summary.txt'), 'w', newline='\n').write('\n'.join(L) + '\n')
print('\n'.join(L))
