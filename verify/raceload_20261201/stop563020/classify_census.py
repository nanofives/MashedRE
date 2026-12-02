# RACE-LOAD-STOP-00563020: class each wall-table target from the T2 census (instrumented ones) and this row's slot
# census arm (prov_anchor.json of census/<label>). A = called between the warp and the race anchor (race load);
# B = called only after the anchor (race tick); C = 0 calls on the whole arm; M = called only before the warp.
#   py -3.12 classify_census.py <label>
import json, sys
D = 'D:/MashedWT/RACE-LOAD-STOP-00563020_data/'
lab = sys.argv[1]
pa = json.load(open(D + 'census/%s/prov.json' % lab))
cnt = {int(r['rva'], 16): r for r in pa['rows']}
meta = json.load(open(D + 'census/%s/meta.json' % lab))
rows = [l.rstrip('\n').split('\t') for l in open(D + 'wall_table_class.tsv')]
hdr = rows[0] + ['arm_before_warp', 'arm_to_anchor', 'arm_total', 'class_final']
out = [hdr]
for p in rows[1:]:
    t = int(p[1], 16)
    r = cnt.get(t)
    cls = p[-1]
    if r is not None:
        bw, ta, tt = r['calls_before_warp'], r['calls_to_anchor'], r['calls_total']
        if ta > bw: cls = 'A'
        elif tt > ta: cls = 'B'
        elif tt == 0: cls = 'C'
        else: cls = 'M'
        out.append(p + [str(bw), str(ta), str(tt), cls])
    else:
        out.append(p + ['-', '-', '-', cls])
open(D + 'wall_table_final.tsv', 'w').write('\n'.join('\t'.join(x) for x in out) + '\n')
tot = {}
seen = set()
for x in out[1:]:
    if x[1] in seen: continue
    seen.add(x[1])
    c = x[-1]; tot.setdefault(c, [0, 0]); tot[c][0] += 1; tot[c][1] += int(x[2])
    print('\t'.join([x[0], x[1], x[2], x[-4], x[-3], x[-2], c]))
print('race', json.dumps(meta.get('race'))[:300], 'rc', meta.get('rc'), 'exit', json.dumps(meta.get('exit'))[:200])
print('totals (distinct targets):', tot)
