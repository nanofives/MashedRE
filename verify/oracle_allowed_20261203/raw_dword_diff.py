"""HB-ORACLE-RWPAD-CLASS: per-tick per-dword compare of the raw columns (same RAW layout) of a body run against several controls.
Lists every raw dword where the body differs from the controls at some record while the controls agree among themselves there,
with the first record and the count of records; and separately the dwords where the controls disagree.
    py -3.12 verify/oracle_allowed_20261203/raw_dword_diff.py <body> <ctl> [<ctl> ...] [--lo 0x.. --hi 0x..]
"""
import argparse, json
from pathlib import Path
import numpy as np

ap = argparse.ArgumentParser(); ap.add_argument("body"); ap.add_argument("ctl", nargs="+")
ap.add_argument("--lo", default="0x0"); ap.add_argument("--hi", default="0xffffffff")
a = ap.parse_args()
lo, hi = int(a.lo, 16), int(a.hi, 16)


def load(d):
    m = json.loads((Path(d) / "meta.json").read_text())["ticks"]
    r = np.fromfile(Path(d) / m["file"], dtype="<u4")
    n = r.size // m["recw"]
    va = [v for l, h in m["raw"] for v in range(l, h, 4)]
    return r[: n * m["recw"]].reshape(n, m["recw"])[:, 2 + m["nblk"]:], va


B, va = load(a.body)
C = [load(c)[0] for c in a.ctl]
n = min(x.shape[0] for x in [B, *C])
B, C = B[:n], [c[:n] for c in C]
agree = np.all([c == C[0] for c in C], axis=0)
diffb = agree & (B != C[0])
for j, v in enumerate(va):
    if not (lo <= v < hi):
        continue
    rows = np.nonzero(diffb[:, j])[0]
    crow = np.nonzero(~agree[:, j])[0]
    if rows.size:
        print(f"BODY 0x{v:08x} first rec {rows[0]} recs {rows.size} ctl {C[0][rows[0], j]:08x} body {B[rows[0], j]:08x}")
    if crow.size:
        print(f"CTLS 0x{v:08x} controls disagree at {crow.size} recs, first {crow[0]}")
print(f"# {Path(a.body).name} vs {[Path(c).name for c in a.ctl]}: {n} records, {len(va)} raw dwords")
