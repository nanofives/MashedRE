# Per-record raw-dword diff of one VA range between two replay tick traces (ticks.bin raw words).
# py -3.12 rawdiff.py DIR_REF DIR_RUN LO HI [NREC]
import json, sys
from pathlib import Path
import numpy as np
sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "re" / "frida"))
from detorig import is_ptr_pair

def load(d):
    d = Path(d); m = json.loads((d / "meta.json").read_text()); t = m["ticks"]
    raw = np.fromfile(d / t["file"], dtype="<u4"); n = raw.size // t["recw"]
    return m, t, raw[: n * t["recw"]].reshape(n, t["recw"])

a, b = sys.argv[1], sys.argv[2]
lo, hi = int(sys.argv[3], 16), int(sys.argv[4], 16)
nrec = int(sys.argv[5]) if len(sys.argv) > 5 else 6
ma, ta, ra = load(a); mb, tb, rb = load(b)
va = []
for x, y in ta["raw"]: va += list(range(x, y, 4))
base = 2 + ta["nblk"]
idx = [k for k, v in enumerate(va) if lo <= v < hi]
for r in range(min(nrec, len(ra), len(rb))):
    out = []
    for k in idx:
        x, y = int(ra[r, base + k]), int(rb[r, base + k])
        if x != y:
            out.append(f"{va[k]:#010x} ref={x:#010x} run={y:#010x}{' PTR' if is_ptr_pair(x, y) else ''}")
    print(f"record {r} tick ref {ra[r,0]} run {rb[r,0]}: {len(out)} differing")
    for s in out: print("   ", s)
