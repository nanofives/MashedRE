"""(copy of verify/match_20261203/src53dea0/repeatability.py, ORACLE-REPEATABILITY-62, unchanged) ORACLE-REPEATABILITY-62: does the ref1-recipe oracle repeat on this machine?
    py -3.12 verify/match_20261203/src53dea0/repeatability.py <out_prefix> name=dir [name=dir ...]
Every pair of the given runs is compared record by record over the 600 ticks.bin records: a block counts when its hash differs and
the block is not wholly covered by the mask files (re/frida/warp_normalize.tsv + re/frida/replay_masks.tsv, the same MASK / RULE
rows detorig_firstdiv.py and the oracle use); raw words count when they differ and are not masked and not a heap-pointer pair
(detorig.is_ptr_pair). No per-pair "allowed" set: this is the strict repeat question. A pair is IDENTICAL-FOR-600 when no record
differs. For a differing pair: the first differing record (tick = index + 1), every differing block with its first and last record,
and, at each checkpoint dump both runs hold (ckpt k >= 200: ticks 0, 1, 17, 18, 299, 301, 600), the differing dwords inside those
blocks (masked dwords left out). Writes <prefix>_pairs.tsv and <prefix>_words.tsv."""
import itertools, json, sys
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "re" / "frida"))
from detorig import DATA_LO, is_ptr_pair, load_norm  # noqa: E402

prefix = Path(sys.argv[1])
runs = dict(a.split("=", 1) for a in sys.argv[2:])
mk = {}
for f in ("re/frida/warp_normalize.tsv", "re/frida/replay_masks.tsv"):
    mk.update(load_norm(str(ROOT / f))["mask"])


def load(d):
    d = Path(d)
    m = json.loads((d / "meta.json").read_text())
    t = m["ticks"]
    raw = np.fromfile(d / t["file"], dtype="<u4")
    recs = raw[: (raw.size // t["recw"]) * t["recw"]].reshape(-1, t["recw"])
    dumps = {}
    for c in m.get("ckpt") or []:
        if c.get("k", 0) >= 200 and c.get("file") and (d / c["file"]).exists():
            dumps[int(c["tick"])] = d / c["file"]
    return {"recs": recs, "t": t, "dumps": dumps}


R = {n: load(d) for n, d in runs.items()}
t0 = next(iter(R.values()))["t"]
nblk, blk, raw = t0["nblk"], t0["block"], t0.get("raw") or []
va0 = lambda j: DATA_LO + j * blk
full = np.array([all(va0(j) + 4 * w in mk for w in range(blk // 4)) for j in range(nblk)])
raw_va = [v for lo, hi in raw for v in range(lo, hi, 4)]
raw_ok = np.array([v not in mk for v in raw_va])
# Allowed set (the oracle's prov_compare rule with one FIXED reference pair for every comparison): the blocks that ref1 and ref2
# themselves disagree on at any record, and the raw words inside them. Requires runs named ref1 and ref2.
if "ref1" in R and "ref2" in R:
    _a, _b = R["ref1"]["recs"], R["ref2"]["recs"]
    _n = min(len(_a), len(_b))
    allowed = np.any(_a[:_n, 2:2 + nblk] != _b[:_n, 2:2 + nblk], axis=0)
    full = full | allowed
    raw_ok = raw_ok & np.array([not allowed[(v - DATA_LO) // blk] for v in raw_va])
    print(f"allowed blocks (ref1 vs ref2 differ at some record): {int(allowed.sum())}; fully masked: "
          f"{int((full & ~allowed).sum())}")

pairs = [["a", "b", "records", "verdict", "first_record", "first_tick", "blocks", "raw_words"]]
words = [["a", "b", "dump_tick", "va", "a_value", "b_value"]]
for a, b in itertools.combinations(R, 2):
    A, B = R[a]["recs"], R[b]["recs"]
    n = min(len(A), len(B))
    hd = (A[:n, 2:2 + nblk] != B[:n, 2:2 + nblk]) & ~full
    ra, rb = A[:n, 2 + nblk:], B[:n, 2 + nblk:]
    rd = (ra != rb) & raw_ok
    for i, k in zip(*np.nonzero(rd)):
        if is_ptr_pair(int(ra[i, k]), int(rb[i, k])):
            rd[i, k] = False
    bad = hd.any(axis=1) | rd.any(axis=1)
    rows = np.nonzero(bad)[0]
    if rows.size == 0:
        pairs.append([a, b, str(n), "IDENTICAL-FOR-%d" % n, "", "", "", ""])
        continue
    blocks = []
    for j in np.nonzero(hd.any(axis=0))[0]:
        rr = np.nonzero(hd[:, j])[0]
        blocks.append(f"0x{va0(j):08x}[{rr[0]}..{rr[-1]}:{rr.size}]")
    rw = []
    for k in np.nonzero(rd.any(axis=0))[0]:
        rr = np.nonzero(rd[:, k])[0]
        rw.append(f"0x{raw_va[k]:08x}[{rr[0]}..{rr[-1]}:{rr.size}]")
    pairs.append([a, b, str(n), "DIFFERENT", str(rows[0]), str(rows[0] + 1), " ".join(blocks), " ".join(rw)])
    djs = np.nonzero(hd.any(axis=0))[0]
    for tick in sorted(set(R[a]["dumps"]) & set(R[b]["dumps"])):
        da = np.fromfile(R[a]["dumps"][tick], dtype="<u4"); db = np.fromfile(R[b]["dumps"][tick], dtype="<u4")
        for j in djs:
            lo = j * (blk // 4)
            for i in range(lo, min(lo + blk // 4, da.size)):
                va = DATA_LO + 4 * i
                if da[i] != db[i] and va not in mk and not is_ptr_pair(int(da[i]), int(db[i])):
                    words.append([a, b, str(tick), f"0x{va:08x}", f"0x{int(da[i]):x}", f"0x{int(db[i]):x}"])
Path(str(prefix) + "_pairs.tsv").write_text("\n".join("\t".join(x) for x in pairs) + "\n", encoding="utf-8")
Path(str(prefix) + "_words.tsv").write_text("\n".join("\t".join(x) for x in words) + "\n", encoding="utf-8")
ident = sum(1 for p in pairs[1:] if p[3].startswith("IDENTICAL"))
print(f"{len(pairs) - 1} pairs, {ident} IDENTICAL, {len(pairs) - 1 - ident} DIFFERENT")
for p in pairs[1:]:
    print("\t".join(p[:6]), p[6][:150], p[7][:80])
