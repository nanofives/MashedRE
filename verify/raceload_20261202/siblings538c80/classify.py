# RACE-TICK-SIBLINGS-538C80 census classes (rule 26) from one sib_census.py arm (tick cap 600).
# Window = race anchor -> 0x004111c0:enter#2 (the start of the second race frame, i.e. the end of the first race tick
# after the anchor; the RACE-FRAME-WALL-00426030 window, verify/raceload_20261202/framewall/classify.py).
# Class per RVA: A = called in the window; L = called in the race load (warp -> anchor) but not in the window;
#   B = not in the window, called later on the arm; C = 0 calls on the arm; M = called only before the warp.
#   py -3.12 classify.py <label> [snap_key]
import json, sys
D = 'D:/MashedWT/RACE-TICK-SIBLINGS-538C80_data/census/'
lab = sys.argv[1]
key = sys.argv[2] if len(sys.argv) > 2 else '0x004111c0:enter#2'
p = json.load(open(D + lab + '/prov.json'))
m = json.load(open(D + lab + '/meta.json'))
names = [r['rva'] for r in p['rows']]
rows = {r['rva']: r for r in p['rows']}
snaps = p.get('snaps') or {}
if key not in snaps or 'counts' not in snaps[key]:
    raise SystemExit('window snap %s missing: %s' % (key, json.dumps(snaps)[:400]))
win_end = dict(zip(names, snaps[key]['counts']))
out = ['rva\tcalls_before_warp\tcalls_to_anchor\tcalls_at_window_end\twindow_calls\tcalls_total\tfirst_call_tick\tfirst_call_n\tclass']
for r in names:
    f = rows[r]
    w = win_end[r] - f['calls_to_anchor']
    if w > 0: c = 'A'
    elif f['calls_to_anchor'] > f['calls_before_warp']: c = 'L'
    elif f['calls_total'] > f['calls_to_anchor']: c = 'B'
    elif f['calls_total'] == 0: c = 'C'
    else: c = 'M'
    fs = snaps.get('%s:enter' % r, {})
    out.append('\t'.join([r, str(f['calls_before_warp']), str(f['calls_to_anchor']), str(win_end[r]), str(w),
                          str(f['calls_total']), str(fs.get('tick', '-')), str(fs.get('n', '-')), c]))
open(D + 'classes_%s.tsv' % lab, 'w').write('\n'.join(out) + '\n')
race = m.get('race') or {}
print('race anchor n', race.get('n'), 'tick', race.get('tick'), 'dn_warp', race.get('dn_warp'), 'rc', m.get('rc'))
print('installed', p.get('installed'), 'of', len(names), 'stage', p.get('stage'))
for k in sorted(snaps, key=lambda k: snaps[k].get('seq', 99)):
    s = snaps[k]
    print('snap', k, {x: s.get(x) for x in ('seq', 'n', 'tick', 'err')})
for l in out:
    print(l)
