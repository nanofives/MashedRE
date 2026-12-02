# RACE-FRAME-WALL-00426030 census classes (rule 26) from the original-side arms of frame_census.py.
#   window arm (w2): counts at the race anchor (prov rows calls_to_anchor) and at the snap that closes the window
#     (default 0x004111c0:enter#2 = the start of the second race tick, i.e. after the first race tick and the first
#     render frame that follow the anchor);
#   full arm (w1, 600 ticks): calls_before_warp / calls_to_anchor / calls_total.
# Class per wall: L = called in the race load (warp -> anchor) ; A = called in the window anchor -> snap;
#   B = not in the window, called later on the full arm; C = 0 calls on the full arm; M = called only before the warp.
# A wall called both in the load and in the window counts as A (it is reached in the window).
#   py -3.12 classify.py <window_label> <full_label> [snap_key]
import json, sys
D = 'D:/MashedWT/RACE-FRAME-WALL-00426030_data/census/'
wl, fl = sys.argv[1], sys.argv[2]
key = sys.argv[3] if len(sys.argv) > 3 else '0x004111c0:enter#2'
pw = json.load(open(D + wl + '/prov.json'))
pf = json.load(open(D + fl + '/prov.json'))
names = [r['rva'] for r in pw['rows']]
snap = pw['snaps'][key]
win_end = dict(zip(names, snap['counts']))
anc = {r['rva']: r['calls_to_anchor'] for r in pw['rows']}
full = {r['rva']: r for r in pf['rows']}
src = {}
for l in open(D + 'count_targets.tsv').read().splitlines()[1:]:
    a, b = l.split('\t'); src[int(a, 16)] = b
out = ['rva\tsource\tfull_before_warp\tfull_to_anchor\tfull_total\twin_at_anchor\twin_at_end\twindow_calls\tclass']
tot = {}
for r in sorted(names, key=lambda x: int(x, 16)):
    f = full[r]
    w = win_end[r] - anc[r]
    if w > 0: c = 'A'
    elif f['calls_to_anchor'] > f['calls_before_warp']: c = 'L'
    elif f['calls_total'] > f['calls_to_anchor']: c = 'B'
    elif f['calls_total'] == 0: c = 'C'
    else: c = 'M'
    s = src.get(int(r, 16), '')
    if s == 'marker': c = 'marker:' + c
    tot[c] = tot.get(c, 0) + 1
    out.append('\t'.join([r, s, str(f['calls_before_warp']), str(f['calls_to_anchor']), str(f['calls_total']),
                          str(anc[r]), str(win_end[r]), str(w), c]))
open(D + 'classes_%s_%s.tsv' % (wl, fl), 'w').write('\n'.join(out) + '\n')
print('snap', key, {k: snap[k] for k in ('seq', 'n', 'tick')})
print('classes', tot)
for l in out[1:]:
    if l.split('\t')[-1].endswith('A'):
        print(l)
