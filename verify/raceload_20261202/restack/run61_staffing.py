# RESTACK-RUN60-END (run 60): run-61 staffing table. Rows = framewall/reached_walls_mp6.tsv (41 walls, call order) + the four
# named stops RACE-TICK-SRC-00487280 introduced. State is derived from THIS tree (binder plan.json of every profile,
# state/*/rules.tsv, CODEPTR_IMAGE.tsv, hooks.csv plus pending re/promotions/*.tsv, re/match sources, match_ledger.tsv):
#   bound                                   an exe body: bind / reuse in any plan, a RwCore_<rva>.cpp exe body, or a
#                                           CODEPTR_IMAGE row with bind=bound (image slot rows)
#   c4_unbound_blocked_BIND-C-EMIT-MGLOBAL  C4 (hooks.csv or a pending promotion TSV), not bound, and a rules.tsv
#                                           stop_reason for the rva that names the C emit / MGLOBAL failure
#   c4_unbound_compiles                     C4, not bound, no such stop_reason (no recorded compile block)
#   source_not_c4 (pct)                     a re/match source, not C4; pct = match_ledger best_pct
#   no_source / no_row                      hooks.csv row without source / no hooks.csv row and no source
# label: "honest" on the rows the scored arm actually reached (argv[2]: comma list of rvas, in the arm's own call order, the
# last one being its stop), "MAPPING" on every other row (known only from the mapping arm mp6, past the honest stop).
# The mp6 order and the arm's call order differ: the arm reaches appended row 42 (0x00538d60) inside row 2's call.
#   py -3.12 run61_staffing.py <out tsv> <rva,rva,...|none>
import csv, glob, json, os, re, sys

W = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..'))
FW = os.path.join(W, 'verify/raceload_20261202/framewall')
out_tsv, honest_arg = sys.argv[1], sys.argv[2].lower()
honest = [] if honest_arg == 'none' else honest_arg.split(',')


def tsv(p):
    return [l.rstrip('\r\n').split('\t') for l in open(p, encoding='utf-8', errors='replace') if l.strip() and not l.startswith('#')]


rows = tsv(os.path.join(FW, 'reached_walls_mp6.tsv'))[1:]
walls = [dict(order=r[0], rva=r[1].lower(), kind=r[2], caller=r[3], cls=r[5], calls=r[6]) for r in rows]
assert len(walls) == 41, len(walls)
cls = {r[0].lower(): (r[8], r[7]) for r in tsv(os.path.join(FW, 'classes_w2_w1.tsv'))[1:]}
for i, (rva, caller) in enumerate([('0x00538d60', '0x00538c80'), ('0x00539900', '0x00538c80'), ('0x00539ec0', '0x00538c80'),
                                   ('0x00547230', '0x00487280')]):
    c, n = cls.get(rva, ('-', '-'))
    walls.append(dict(order=str(42 + i), rva=rva, kind='race-load stop (named by RACE-TICK-SRC-00487280)', caller=caller, cls=c, calls=n))

size = {}
for r in tsv(os.path.join(FW, 'classA_walls.tsv'))[1:]:
    size[r[0].lower()] = r[1]
for l in open(os.path.join(W, 're/console/pc_funcs.csv')):
    if l.startswith('0x'):
        e, _, sz = l.split(',')[:3]
        size.setdefault('0x%08x' % int(e, 16), sz)
hooks = {}
with open(os.path.join(W, 'hooks.csv'), encoding='utf-8', errors='replace') as f:
    for r in csv.reader(f):
        if r and re.match(r'^(0x)?[0-9a-fA-F]{8}$', r[0]):
            hooks['0x%08x' % int(r[0], 16)] = r[3]
pending = {}
for p in glob.glob(os.path.join(W, 're/promotions/*.tsv')):
    if p.endswith('-refresh.tsv'):
        continue
    for r in tsv(p)[1:]:
        pending['0x%08x' % int(r[0], 16)] = os.path.basename(p)
led = {}
for r in tsv(os.path.join(W, 're/analysis/match_ledger.tsv'))[1:]:
    if r[0].startswith('0x'):
        led['0x%08x' % int(r[0], 16)] = r[3]
srcs = {}
for fp in glob.glob(os.path.join(W, 're/match/**/*.c'), recursive=True):
    m = re.match(r'([0-9a-f]{8})\.c$', os.path.basename(fp))
    if m:
        srcs.setdefault('0x' + m.group(1), []).append(os.path.relpath(fp, W).replace('\\', '/'))
plans = {}
for fp in glob.glob(os.path.join(W, 're/tools/bind/state/*/plan.json')):
    plans[os.path.basename(os.path.dirname(fp))] = json.load(open(fp))
blocked = {}
for fp in glob.glob(os.path.join(W, 're/tools/bind/state/*/rules.tsv')):
    for r in tsv(fp):
        if len(r) >= 3 and r[0] == 'stop_reason' and re.search(r'MGLOBAL|C emit', r[2]):
            blocked['0x' + r[1].lower()] = os.path.basename(os.path.dirname(fp))
img = {}
for r in tsv(os.path.join(W, 're/tools/image/CODEPTR_IMAGE.tsv'))[1:]:
    img.setdefault(r[1].lower(), []).append((r[0].lower(), r[7], r[6]))
rwcore = {'0x' + m.group(1).lower() for m in (re.match(r'RwCore_([0-9a-fA-F]{8})\.cpp$', os.path.basename(f))
                                              for f in glob.glob(os.path.join(W, 'mashedmod/src/mashed_re/RwCore/RwCore_*.cpp'))) if m}


def state(rva):
    k = rva[2:]
    where = sorted('%s:%s' % (p, d[k][0]) for p, d in plans.items() if k in d and d[k] and d[k][0] in ('bind', 'reuse'))
    if where:
        return 'bound', ','.join(where)
    if rva in rwcore:
        return 'bound', 'RwCore/RwCore_%s.cpp' % k
    for slot, b, sym in img.get(rva, []):
        if b == 'bound':
            return 'bound', 'CODEPTR_IMAGE %s -> %s' % (slot, sym)
    stops = sorted(p for p, d in plans.items() if k in d and d[k] and d[k][0] == 'stop')
    note = ('stop in ' + ','.join(stops)) if stops else 'in no plan'
    for slot, b, _ in img.get(rva, []):
        note += '; CODEPTR_IMAGE %s bind=%s' % (slot, b)
    conf = hooks.get(rva, '')
    c4 = conf == 'C4' or rva in pending
    if rva in pending and conf != 'C4':
        note += '; C4 pending in re/promotions/%s' % pending[rva]
    if c4:
        if rva in blocked:
            return 'c4_unbound_blocked_BIND-C-EMIT-MGLOBAL', note + '; stop_reason in state/%s/rules.tsv' % blocked[rva]
        return 'c4_unbound_compiles', note
    if rva in srcs:
        return 'source_not_c4 (%s)' % (led.get(rva) or '-'), note + '; ' + ';'.join(srcs[rva])
    if rva in hooks:
        return 'no_source', note
    return 'no_row', note


out = [['order', 'rva', 'kind', 'caller_or_slot', 'ref1_class', 'ref1_window_calls', 'size_B', 'state', 'state_detail', 'label']]
for w in walls:
    st, det = state(w['rva'])
    lab = ('honest (arm step %d of %d%s)' % (honest.index(w['rva']) + 1, len(honest), ', its stop' if w['rva'] == honest[-1] else '')
           if w['rva'] in honest else 'MAPPING')
    out.append([w['order'], w['rva'], w['kind'], w['caller'], w['cls'], w['calls'], size.get(w['rva'], '-'), st, det, lab])
open(out_tsv, 'w', newline='\n').write('# RESTACK-RUN60-END run-61 staffing (generator verify/raceload_20261202/restack/run61_staffing.py, '
                                       'honest rvas %s)\n' % honest_arg + '\n'.join('\t'.join(x) for x in out) + '\n')
from collections import Counter
print(Counter(x[7].split(' (')[0] for x in out[1:]))
for x in out[1:]:
    print('\t'.join(x[:2] + x[6:8] + x[9:]))
