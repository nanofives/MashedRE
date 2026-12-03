"""(copy of verify/match_20261203/src53dea0/block_records.py, ORACLE-REPEATABILITY-62, unchanged) ORACLE-REPEATABILITY-62 (b): for named blocks, every record at which their hash differs between two runs, for every pair given.
    py -3.12 verify/match_20261203/src53dea0/block_records.py <blocks hex, comma> name=dir [name=dir ...]
No masks, no allowed set: the raw block hash of ticks.bin."""
import itertools, json, sys
from pathlib import Path

import numpy as np

blocks = [int(x, 16) for x in sys.argv[1].split(",")]
runs = dict(a.split("=", 1) for a in sys.argv[2:])


def load(d):
    m = json.loads((Path(d) / "meta.json").read_text())
    t = m["ticks"]
    raw = np.fromfile(Path(d) / t["file"], dtype="<u4")
    return raw[: (raw.size // t["recw"]) * t["recw"]].reshape(-1, t["recw"]), t["block"]


R = {n: load(d) for n, d in runs.items()}
for a, b in itertools.combinations(R, 2):
    (A, blk), (B, _) = R[a], R[b]
    n = min(len(A), len(B))
    out = []
    for v in blocks:
        j = (v - 0x005ea000) // blk
        rr = np.nonzero(A[:n, 2 + j] != B[:n, 2 + j])[0]
        out.append(f"0x{v:08x}: {rr.size} records" + (f" {list(map(int, rr[:6]))}" if rr.size else ""))
    print(f"{a} {b}: " + "; ".join(out))
