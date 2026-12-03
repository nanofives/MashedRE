# RACE-TICK-MAP-62 (copy of verify/raceload_20261202/framewall/census_list.py, run 62): census counter list (rule 26): every wall the window anchor -> first race tick -> first render
# frame can reach on the port's top-down path, for the original-side count arm.
#   walls = named stops of the raceframe, renderframe and raceload plans (plan.json value "stop"), the RW core missing
#           bodies (mashedmod/src/mashed_re/RwCore/RwCore_Missing.cpp), the .rdata table-slot targets of
#           verify/raceload_20261201/stop563020/wall_table_classes.tsv;
#   markers = 0x004111c0 (race frame), 0x00492e90 (render frame), 0x00480100 (caller of 0x00487280).
# A counter is installed only on a Ghidra function entry listed in re/console/pc_funcs.csv or on a slot target (s1 counted
# all of them); the rest are written to
# not_instrumented.tsv with the reason.
#   py -3.12 census_list.py <out_dir>
import json, os, re, sys

W = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..'))
out = sys.argv[1]
os.makedirs(out, exist_ok=True)
src = {}


def add(rva, why):
    src.setdefault(int(rva, 16), []).append(why)


for p in ('raceframe', 'renderframe', 'raceload'):
    d = json.load(open(os.path.join(W, 're/tools/bind/state/%s/plan.json' % p)))
    for k, v in d.items():
        if v and v[0] == 'stop':
            add(k, p + '-stop')
for m in re.finditer(r'RwCoreMissing_([0-9a-f]{8})\(\)',
                     open(os.path.join(W, 'mashedmod/src/mashed_re/RwCore/RwCore_Missing.cpp')).read()):
    add(m.group(1), 'rwcore-missing')
# RACE-TICK-MAP-62: the audio-tick callee stops (Match/PortTop_AudioStops.cpp) and any extra RVA of EXTRA (comma list,
# e.g. image code pointer targets the mapping arm reached) join the list.
for m in re.finditer(r'PortTop_AudioCalleeStop\(0x([0-9a-f]{8})u',
                     open(os.path.join(W, 'mashedmod/src/mashed_re/Match/PortTop_AudioStops.cpp')).read()):
    add(m.group(1), 'audio-stop')
for x in filter(None, os.environ.get('EXTRA', '').split(',')):
    add(x.replace('0x', ''), 'mapped-extra')
rows = [l.rstrip('\n').split('\t') for l in open(os.path.join(W, 'verify/raceload_20261201/stop563020/wall_table_classes.tsv'))]
for r in rows[1:]:
    add(r[1], 'slot-target')
for k in ('004111c0', '00492e90', '00480100'):
    add(k, 'marker')
fn = {}
for l in open(os.path.join(W, 're/console/pc_funcs.csv')):
    if l.startswith('0x'):
        e, be, sz, name = l.rstrip('\n').split(',')[:4]
        fn[int(e, 16)] = int(sz)
cnt, ni = [], []
for r in sorted(src):
    why = ','.join(sorted(set(src[r])))
    if r in fn or 'slot-target' in why or 'mapped-extra' in why:   # slot targets: counted safely on RACE-LOAD-STOP-00563020's arm s1 (patch-window check)
        cnt.append((r, why))
    else:
        ni.append((r, why, 'no pc_funcs entry at this address'))
open(os.path.join(out, 'count_targets.txt'), 'w').write(''.join('0x%08x\n' % r for r, _ in cnt))
open(os.path.join(out, 'count_targets.tsv'), 'w').write('rva\tsource\n' + ''.join('0x%08x\t%s\n' % x for x in cnt))
open(os.path.join(out, 'not_instrumented.tsv'), 'w').write('rva\tsource\treason\n' + ''.join('0x%08x\t%s\t%s\n' % x for x in ni))
print('walls+markers', len(src), 'instrumented', len(cnt), 'not instrumented', len(ni))
