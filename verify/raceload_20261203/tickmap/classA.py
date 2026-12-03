# RACE-TICK-MAP-62 (run 62): class-A table (rule 26) of the window race anchor -> end of the first race tick and the first
# render frame on ref1 (closed at 0x004111c0 enter#2), from the census arms w2 (window), w1 (600 ticks), w3 (first-call order
# snaps) of frame_census.py and the head states of wall_states.py (states_w2_w1.tsv).
# state: c4-bound (C4 and an exe body in some binder plan; stop_in names the plan whose path still stops), bound_not_c4,
#        c4_unbound, PROVISIONAL (re/match/PROVISIONAL.tsv row), source_not_c4 (match %), no_source, no_row.
# caller: static callers = re/match sources that call FUN_<rva> (file name = caller rva) + the callers named in the generated
#         stop files (Match/PortTop_*Stops.cpp); slot targets name their .rdata slot (wall_table_classes.tsv).
# order: seq of the snap <rva>:enter#(calls_to_anchor + 1) on w3 = the order of first calls inside the window on ref1.
#   py -3.12 classA.py <out tsv>
import glob, json, os, re, sys

H = os.path.dirname(os.path.abspath(__file__))
W = os.path.abspath(os.path.join(H, '..', '..', '..'))
D = 'D:/MashedWT/RACE-TICK-MAP-62_data/census/'
OWN = {0x0045ba10: 'orch/RACE-BIND-62 (stack worker)', 0x004b5750: 'orch/RACE-BIND-62 (stack worker)'}
st = [l.rstrip('\n').split('\t') for l in open(os.path.join(H, 'states_w2_w1.tsv'))]
hdr, st = st[0], st[1:]
ix = {k: i for i, k in enumerate(hdr)}
prov = {}
for l in open(os.path.join(W, 're/match/PROVISIONAL.tsv'), encoding='utf-8', errors='replace'):
    p = l.rstrip('\n').split('\t')
    if p and re.match(r'^(0x)?[0-9a-fA-F]{8}$', p[0]):
        prov[int(p[0], 16)] = p
w3 = json.load(open(D + 'w3/prov.json'))
order = {}
for k, v in w3['snaps'].items():
    r, ev = k.split(':')
    if ev.startswith('enter#') and int(r, 16) not in order:
        order.setdefault(int(r, 16), v['seq'])
order[0x004111c0] = 0
want = {int(r[0], 16) for r in st if r[ix['class']].endswith('A')}
callers = {r: set() for r in want}
pat = re.compile(r'FUN_([0-9a-fA-F]{8})\s*\(')
for fp in glob.glob(os.path.join(W, 're/match/**/*.c'), recursive=True):
    m = re.match(r'([0-9a-f]{8})\.c$', os.path.basename(fp))
    if not m:
        continue
    me = int(m.group(1), 16)
    for c in set(pat.findall(open(fp, encoding='utf-8', errors='replace').read())):
        c = int(c, 16)
        if c in callers and c != me:
            callers[c].add('0x%08x' % me)
for fp in glob.glob(os.path.join(W, 'mashedmod/src/mashed_re/Match/PortTop_*Stops.cpp')):
    for m in re.finditer(r'// stop rva ([0-9a-f]{8}): declared [^\n]*? by ([0-9a-fx ,]+);', open(fp).read()):
        r = int(m.group(1), 16)
        if r in callers:
            callers[r].update(x for x in re.split(r'[ ,]+', m.group(2)) if x.startswith('0x'))
slot = {}
for r in [l.rstrip('\n').split('\t') for l in open(os.path.join(W, 'verify/raceload_20261201/stop563020/wall_table_classes.tsv'))][1:]:
    slot.setdefault(int(r[1], 16), []).append('slot ' + r[0])
out = ['# RACE-TICK-MAP-62 class-A walls (rule 26), MAPPING row: ref1 census w2/w1/w3 (frame_census.py, ROOT D:\\MashedWT\\RACE-TICK-MAP-62_root, '
       'MASHED.exe b9977dab), window = race anchor (tick 300, N 3633) -> 0x004111c0 enter#2 (N 3644, tick 301) = end of the first race tick '
       'and the first render frame. States on head 50a1fec43. Markers (0x004111c0, 0x00492e90, 0x00480100) omitted.',
       'order\trva\tsize_bytes\tstate\tmatch_pct\tref1_window_calls\tref1_calls_600\tcaller\tstop_in\tbound_in\tsource_kind\towner']
rows = []
for r in st:
    if not r[ix['class']].endswith('A') or r[ix['class']].startswith('marker'):
        continue
    rva = int(r[0], 16)
    s = r[ix['state']]
    pct = r[ix['match_pct']]
    if rva in prov:
        s = 'PROVISIONAL'
    elif s == 'bound':
        s = 'c4-bound' if r[ix['confidence']] == 'C4' else 'bound_not_c4'
    elif s == 'source_not_c4':
        s = 'source_not_c4 (%s%%)' % pct
    cl = sorted(callers.get(rva, set())) + slot.get(rva, [])
    rows.append((order.get(rva, 999), [r[0], r[ix['size']], s, pct, r[ix['window_calls']], r[ix['full_total']],
                                       ' '.join(cl) or '-', r[ix['stop_in']] or '-', r[ix['bound_in']] or '-', r[ix['source']],
                                       OWN.get(rva, '-')]))
rows.sort(key=lambda x: x[0])
for o, x in rows:
    out.append('\t'.join([str(o)] + x))
open(sys.argv[1], 'w', newline='\n').write('\n'.join(out) + '\n')
tot = {}
for o, x in rows:
    k = x[2].split(' ')[0]
    t = tot.setdefault(k, [0, 0]); t[0] += 1; t[1] += int(x[1] or 0)
for k, (n, b) in sorted(tot.items()):
    print('%-14s %3d  %6d B' % (k, n, b))
print('total', len(rows), sum(int(x[1] or 0) for _, x in rows), 'B')
for o, x in rows:
    print(o, *x[:8], x[10], sep='  ')
