# T2-CONTROLLED-ORIGINAL-STUDY (run 62): state on the head of every function the ORIGINAL executes in the race.
# Input: re/coverage/reach.tsv (INT3 census of the original, refreshed e0ae04bea 2026-11-11, scenario warp track 0
# mode 10, race_run = phase 3 held 45 s). State names and rules are the ones of
# verify/raceload_20261202/framewall/wall_states.py (bound = an exe body in any binder plan, bind or reuse).
# Class: crt / rw / rwphys / lua / other-lib from the hooks.csv subsystem label, else game.
#   py -3.12 verify/t2_study_20261203/race_run_states.py <repo root> <out tsv>
import csv, glob, json, os, re, sys
from collections import defaultdict

W, out_tsv = sys.argv[1], sys.argv[2]
size = {}
for l in open(os.path.join(W, 're/console/pc_funcs.csv')):
    if l.startswith('0x'):
        e, be, sz = l.split(',')[:3]
        size[int(e, 16)] = int(sz)
hooks = {}
with open(os.path.join(W, 'hooks.csv'), encoding='utf-8', errors='replace') as f:
    for r in csv.reader(f):
        if r and re.match(r'^(0x)?[0-9a-fA-F]{8}$', r[0]):
            hooks[int(r[0], 16)] = r
srcs = defaultdict(list)
for fpath in glob.glob(os.path.join(W, 're/match/**/*.c'), recursive=True):
    m = re.match(r'([0-9a-f]{8})\.c$', os.path.basename(fpath))
    if m:
        srcs[int(m.group(1), 16)].append(fpath)
prov = set()
for l in open(os.path.join(W, 're/match/PROVISIONAL.tsv'), encoding='utf-8', errors='replace'):
    p = l.split('\t')
    if p and re.match(r'^(0x)?[0-9a-fA-F]{8}$', p[0]):
        prov.add(int(p[0], 16))
plans = {}
for p in ('raceload', 'raceframe', 'renderframe', 'audio', 'bulk', 'gates'):
    fp = os.path.join(W, 're/tools/bind/state/%s/plan.json' % p)
    if os.path.exists(fp):
        plans[p] = json.load(open(fp))
bound, stop = set(), set()
for p, d in plans.items():
    for k, v in d.items():
        if v and v[0] in ('bind', 'reuse'):
            bound.add(int(k, 16))
        elif v and v[0] == 'stop':
            stop.add(int(k, 16))


def klass(h):
    s = (h[2] if h else '').lower()
    if 'crt' in s or 'msvc' in s:
        return 'crt'
    if 'physics' in s:
        return 'rwphys'
    if 'renderware' in s or s.startswith('rw') or 'rw-' in s:
        return 'rw'
    if 'lua' in s:
        return 'lua'
    if 'third-party' in s:
        return 'other-lib'
    return 'game'


rows = []
with open(os.path.join(W, 're/coverage/reach.tsv')) as f:
    for r in csv.DictReader(f, delimiter='\t'):
        if r['reached_race_run'] != '1' and r['reached_race_load'] != '1':
            continue
        rva = int(r['rva'], 16)
        h = hooks.get(rva)
        conf = h[3] if h else ''
        if rva in bound:
            st = 'bound'
        elif not h:
            st = 'no_row' if not srcs.get(rva) else 'source_not_c4'
        elif conf == 'C4':
            st = 'c4_unbound'
        elif srcs.get(rva):
            st = 'source_not_c4'
        else:
            st = 'no_source'
        ph = 'run' if r['reached_race_run'] == '1' else 'load_only'
        rows.append(['0x%08x' % rva, ph, klass(h), st, conf, str(size.get(rva, '')), 'y' if rva in prov else '',
                     'y' if rva in stop else '', h[2] if h else ''])
with open(out_tsv, 'w') as f:
    f.write('rva\tphase\tclass\tstate\tconfidence\tsize\tprovisional\tnamed_stop\tsubsystem\n')
    for x in rows:
        f.write('\t'.join(x) + '\n')
tot = defaultdict(lambda: [0, 0])
for x in rows:
    for key in ((x[1], x[3]), (x[1], 'ALL'), ('run+load', x[3])):
        tot[key][0] += 1
        tot[key][1] += int(x[5] or 0)
    tot[(x[1] + ':' + x[2], x[3])][0] += 1
    tot[(x[1] + ':' + x[2], x[3])][1] += int(x[5] or 0)
print('reach.tsv race functions (race_run, or race_load only); state on this tree')
for k in sorted(tot):
    print('%-22s %-14s n %5d bytes %8d' % (k[0], k[1], tot[k][0], tot[k][1]))
