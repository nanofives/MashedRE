# RACE-TICK-CENSUS-NOROW-WEAK: rule-26 classes from one original-side arm (norow_census.py, 600 ticks, snaps of w3).
# Same class rules as verify/raceload_20261202/framewall/classify.py, with the window and the full counts read from the
# same arm (that row used w2 for the window and w1 for the full counts; its w3 trackslot arm did the same as here):
#   window = calls at snap 0x004111c0:enter#2 minus calls_to_anchor (race anchor -> end of the first render frame);
#   A = window > 0 ; L = called warp -> anchor only ; B = later only ; C = 0 calls in 600 ticks ; M = before the warp only.
# A wall called in both the load and the window counts as A (classify.py rule).
#   py -3.12 classify_norow.py <label> <out tsv>
import json, sys
D = 'D:/MashedWT/RACE-TICK-CENSUS-NOROW-WEAK_data/census/'
lab, out_tsv = sys.argv[1], sys.argv[2]
p = json.load(open(D + lab + '/prov.json'))
snap = p['snaps']['0x004111c0:enter#2']
rows = p['rows']
end = dict(zip([r['rva'] for r in rows], snap['counts']))
out = ['rva\tcalls_boot\tcalls_before_warp\tcalls_to_anchor\tcalls_at_window_end\tcalls_total\twindow_calls\tclass']
for r in sorted(rows, key=lambda x: int(x['rva'], 16)):
    w = end[r['rva']] - r['calls_to_anchor']
    if w > 0: c = 'A'
    elif r['calls_to_anchor'] > r['calls_before_warp']: c = 'L'
    elif r['calls_total'] > r['calls_to_anchor']: c = 'B'
    elif r['calls_total'] == 0: c = 'C'
    else: c = 'M'
    out.append('\t'.join([r['rva'], str(r['calls_boot']), str(r['calls_before_warp']), str(r['calls_to_anchor']),
                          str(end[r['rva']]), str(r['calls_total']), str(w), c]))
hdr = '# RACE-TICK-CENSUS-NOROW-WEAK arm %s (norow_census.py, original MASHED.exe, ref1 recipe, 600 ticks); snap 0x004111c0:enter#2 %s\n' % (
    lab, {k: snap[k] for k in ('seq', 'n', 'tick') if k in snap})
open(out_tsv, 'w', newline='\n').write(hdr + '\n'.join(out) + '\n')
print(hdr + '\n'.join(out))
