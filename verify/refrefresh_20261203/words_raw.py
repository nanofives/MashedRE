"""REF-REFRESH-ON-NEW-BOARD: every differing dword (no mask, no pointer-pair filter) between two runs' tick checkpoint dumps
(detorig.py --ckpt-ticks, k >= 200) inside the given VA ranges, with its class: MASK (warp_normalize / replay_masks), PTR (both
values heap pointers, detorig.is_ptr_pair) or value. The strict scorer (repeatability.py) leaves MASK and PTR words out of its word
list, so a block whose hash differs with no listed word is read here.
    py -3.12 verify/refrefresh_20261203/words_raw.py <out.tsv> <lo-hi[,lo-hi]> a=dir b=dir [c=dir ...] [--pairs a:b,...]"""
import itertools, json, sys
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "re" / "frida"))
from detorig import DATA_LO, is_ptr_pair, load_norm  # noqa: E402

args = sys.argv[1:]
out = Path(args.pop(0))
rng = [tuple(int(x, 16) for x in r.split("-")) for r in args.pop(0).split(",")]
sel = None
if "--pairs" in args:
    i = args.index("--pairs"); sel = [tuple(p.split(":")) for p in args[i + 1].split(",")]; del args[i:i + 2]
runs = dict(a.split("=", 1) for a in args)
mk = {}
for f in ("re/frida/warp_normalize.tsv", "re/frida/replay_masks.tsv"):
    mk.update(load_norm(str(ROOT / f))["mask"])


def dumps(d):
    d = Path(d)
    m = json.loads((d / "meta.json").read_text())
    return {int(c["tick"]): d / c["file"] for c in m.get("ckpt") or []
            if c.get("k", 0) >= 200 and c.get("file") and (d / c["file"]).exists()}


D = {n: dumps(p) for n, p in runs.items()}
rows = [["a", "b", "tick", "va", "a_value", "b_value", "class"]]
for a, b in (sel or itertools.combinations(runs, 2)):
    for t in sorted(set(D[a]) & set(D[b])):
        da = np.fromfile(D[a][t], dtype="<u4"); db = np.fromfile(D[b][t], dtype="<u4")
        for lo, hi in rng:
            for i in range((lo - DATA_LO) // 4, min((hi - DATA_LO) // 4, da.size, db.size)):
                if da[i] != db[i]:
                    va = DATA_LO + 4 * i
                    cls = "MASK" if va in mk else ("PTR" if is_ptr_pair(int(da[i]), int(db[i])) else "value")
                    rows.append([a, b, str(t), f"0x{va:08x}", f"0x{int(da[i]):08x}", f"0x{int(db[i]):08x}", cls])
out.write_text("\n".join("\t".join(r) for r in rows) + "\n", encoding="utf-8")
# compact view: one line per (pair, va) with the ticks where it differs
seen = {}
for r in rows[1:]:
    seen.setdefault((r[0], r[1], r[3]), []).append((r[2], r[4], r[5], r[6]))
for (a, b, va), v in seen.items():
    print(a, b, va, v[0][3], f"ticks {','.join(x[0] for x in v)}", f"{v[0][1]} vs {v[0][2]}")
