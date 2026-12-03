"""RACE-TICK-SRC-0053DEA0: per-record compare of a body run against a no-body pair with one named block set aside.
    py -3.12 verify/match_20261203/src53dea0/ticks_ignore_block.py <run> <ctrlA> <ctrlB> <ignore block va hex>
Same record format and allowed-block rule as re/frida/prov_compare.py (blocks that differ between the two controls at any record
are allowed); additionally the named 1 KB block is left out. Prints the records where another block differs (first 5) and the count."""
import json, sys
from pathlib import Path

import numpy as np


def load(d):
    m = json.loads((Path(d) / "meta.json").read_text())
    t = m["ticks"]
    raw = np.fromfile(Path(d) / t["file"], dtype="<u4")
    return raw[: (raw.size // t["recw"]) * t["recw"]].reshape(-1, t["recw"]), t["nblk"]


run, a, b, ign = sys.argv[1], sys.argv[2], sys.argv[3], int(sys.argv[4], 16)
R, nblk = load(run)
A, _ = load(a)
B, _ = load(b)
n = min(len(R), len(A), len(B))
allowed = np.any(A[:n, 2:2 + nblk] != B[:n, 2:2 + nblk], axis=0)
j = (ign - 0x005ea000) // 1024
allowed[j] = True
diff = (R[:n, 2:2 + nblk] != A[:n, 2:2 + nblk]) & ~allowed
rows = np.nonzero(diff.any(axis=1))[0]
print(f"{run}: records {n}, allowed blocks {int(allowed.sum())} (incl. 0x{ign:08x}), records with another differing block: {rows.size}")
for i in rows[:5]:
    print("  record", int(i), "blocks", [hex(0x005ea000 + 1024 * int(k)) for k in np.nonzero(diff[i])[0][:6]])
