"""ORACLE-ALLOWED-SET-62 plant test, RAW path (parent condition 2, run 63). The new refs record the four allowed-set blocks raw every
tick (RAW_NEW of verify/refrefresh_20261203/ref_arms.py on orch/REF-REFRESH-ON-NEW-BOARD), so prov_compare decides them per dword.
Base: REF-REFRESH control p4 against p5 (both RAW_NEW, this boot's predecessor). Planted copies of p4 under
D:/MashedWT/ORACLE-ALLOWED-SET-62_data/plant_raw/: the word's raw column xored at every record plus its block hash xored at every
record (and the word xored in every checkpoint dump).
  in        every word of an entry          -> IDENTICAL
  neighbour the word just below / just above each contiguous run of entry words, alone -> DIVERGED in that block
    py -3.12 verify/oracle_allowed_20261203/plant_raw.py [base] [ref]
"""
import json, os, shutil, struct, sys
from pathlib import Path

import numpy as np

WT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(WT / "re" / "frida"))
import prov_compare as pc  # noqa: E402

C = Path("D:/MashedWT/REF-REFRESH-ON-NEW-BOARD_data")
BASE = Path(sys.argv[1]) if len(sys.argv) > 1 else C / "p4"
REF = Path(sys.argv[2]) if len(sys.argv) > 2 else C / "p5"
OUT = Path("D:/MashedWT/ORACLE-ALLOWED-SET-62_data/plant_raw")
OUT.mkdir(parents=True, exist_ok=True)
X = 0x5a5a5a5a


def plant(name, words):
    d = OUT / name
    if d.exists():
        shutil.rmtree(d)
    shutil.copytree(BASE, d)
    for f in d.glob("ckpt*.data.bin"):
        b = bytearray(f.read_bytes())
        for va in words:
            o = va - pc.DATA_LO
            if o + 4 <= len(b):
                b[o:o + 4] = struct.pack("<I", struct.unpack_from("<I", b, o)[0] ^ X)
        f.write_bytes(b)
    t = json.loads((d / "meta.json").read_text())["ticks"]
    raw = np.fromfile(d / t["file"], dtype="<u4")
    n = raw.size // t["recw"]
    recs = raw[: n * t["recw"]].reshape(n, t["recw"])
    raw_va = [v for lo, hi in t["raw"] for v in range(lo, hi, 4)]
    pos = {v: 2 + t["nblk"] + k for k, v in enumerate(raw_va)}
    blocks = set()
    for va in words:
        assert va in pos, f"{va:#x} not raw in the base run"
        recs[:, pos[va]] ^= np.uint32(X)
        blocks.add(va & ~0x3ff)
    for blk in blocks:
        recs[:, 2 + (blk - pc.DATA_LO) // t["block"]] ^= np.uint32(X)
    raw.tofile(d / t["file"])
    return d


def score(d):
    r = pc.verdict(str(d), str(REF), str(REF))
    blocks = [b[0] for b in (r.get("first") or {}).get("blocks", [])]
    return r["verdict"], r["identical_for"], blocks, ((r.get("first") or {}).get("raw") or [])[:2]


res, ok = [], True
v = score(BASE)
ok &= v[0].startswith("IDENTICAL")
res.append((f"base {BASE.name} vs {REF.name}", "IDENTICAL", v))
_m = json.loads((BASE / "meta.json").read_text())["ticks"]
_rawva = {v for lo, hi in _m["raw"] for v in range(lo, hi, 4)}
for eid, words in sorted(pc.ALLOWED["entries"].items()):
    if not set(words) <= _rawva:   # block not raw in this base: the checkpoint-path plant (plant_allowed.py) covers it
        res.append((f"{eid} ({len(words)} words)", "skip", ("not raw in the base run",)))
        continue
    v = score(plant(f"{eid}_in", words))
    ok &= v[0].startswith("IDENTICAL")
    res.append((f"{eid} in ({len(words)} words)", "IDENTICAL", v))
    ws = sorted(words)
    runs, cur = [], [ws[0]]
    for w in ws[1:]:
        if w == cur[-1] + 4:
            cur.append(w)
        else:
            runs.append(cur); cur = [w]
    runs.append(cur)
    for r in runs:
        for nb, side in ((r[0] - 4, "below"), (r[-1] + 4, "above")):
            if nb in pc.VARIANT_WORDS:
                res.append((f"{eid} neighbour {nb:#010x} ({side})", "skip", ("another entry's word",)))
                continue
            v = score(plant(f"nb_{nb:08x}", {nb}))
            good = v[0].startswith("DIVERGED") and hex(nb & ~0x3ff) in v[2]
            ok &= good
            res.append((f"{eid} neighbour {nb:#010x} ({side})", "DIVERGED", v))
lines = [f"{a}\twant {b}\tgot {c}" for a, b, c in res]
lines.append("RAW PLANT TEST " + ("PASS" if ok else "FAIL"))
lines.append(f"base {BASE} ref {REF}; allowed set sha256 {pc.ALLOWED['sha256']}")
Path(__file__).with_name(os.environ.get("PLANT_RAW_OUT", "plant_raw.txt")).write_text("\n".join(lines) + "\n", encoding="utf-8")
print("\n".join(lines))
sys.exit(0 if ok else 1)
