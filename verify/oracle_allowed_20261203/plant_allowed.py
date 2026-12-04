"""ORACLE-ALLOWED-SET-62 phase A plant test (offline, no game run; the RO-BOOT-BLOCK-MASK plant_test pattern).
Base: control c0 against control c1 (IDENTICAL-FOR-600 under the new compare). For every VARIANT block of
re/frida/oracle_allowed_set.tsv, three planted copies of c0 (D:/MashedWT/ORACLE-ALLOWED-SET-62_data/plant/):
  in      every word of the entry in that block xored in every checkpoint dump, and the block's tick hash xored at every
          record (the hash moves at the same ticks as before)          -> must stay IDENTICAL (words allowed)
  out     the first word of the block that is not an entry word xored in every dump, hash xored at every record
                                                                         -> must be DIVERGED in that block
  timing  as "in", plus the hash changed at record 300 alone (the block moves at a tick where c1's does not)
                                                                         -> must be DIVERGED in that block
Plus unit checks of the IOBUF rule (prov_compare.iobuf_ok) on synthetic records, and one plant in block 0x007dcc00 (MASK:audio
still drops it: must stay IDENTICAL, as at 1bd70d44b).
    py -3.12 verify/oracle_allowed_20261203/plant_allowed.py
"""
import json, shutil, struct, sys
from pathlib import Path

import numpy as np

WT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(WT / "re" / "frida"))
import prov_compare as pc  # noqa: E402

S = Path("D:/MashedWT/RACE-TICK-SRC-0053DEA0_data/orig")
BASE, REF = S / "c0", S / "c1"
OUT = Path("D:/MashedWT/ORACLE-ALLOWED-SET-62_data/plant")
OUT.mkdir(parents=True, exist_ok=True)
X = 0x5a5a5a5a


def plant(name, block, words, hash_all=True, extra_rec=None):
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
    m = json.loads((d / "meta.json").read_text())
    t = m["ticks"]
    raw = np.fromfile(d / t["file"], dtype="<u4")
    n = raw.size // t["recw"]
    recs = raw[: n * t["recw"]].reshape(n, t["recw"])
    j = 2 + (block - pc.DATA_LO) // t["block"]
    if hash_all:
        recs[:, j] ^= np.uint32(X)
    if extra_rec is not None:
        recs[extra_rec, j] ^= np.uint32(0x00c0ffee)
    raw.tofile(d / t["file"])
    return d


def score(d):
    r = pc.verdict(str(d), str(REF), str(REF))
    blocks = [b[0] for b in (r.get("first") or {}).get("blocks", [])]
    return r["verdict"], r["identical_for"], blocks, [n for n in r["notes"] if "BOOT-CLASS" not in n]


res, ok = [], True
base = score(BASE)
res.append(("base c0 vs c1", "IDENTICAL", base))
ok &= base[0].startswith("IDENTICAL")
for block, (words, _) in sorted(pc.VARIANT_BLOCKS.items()):
    outside = next(block + o for o in range(0, 0x400, 4) if block + o not in words)
    for kind, ws, extra, want in (("in", words, None, "IDENTICAL"), ("out", {outside}, None, "DIVERGED"),
                                  ("timing", words, 300, "DIVERGED")):
        v = score(plant(f"{block:08x}_{kind}", block, ws, True, extra))
        good = v[0].startswith(want) and (want == "IDENTICAL" or hex(block) in v[2])
        ok &= good
        res.append((f"{block:#010x} {kind} ({len(ws)} words{', +rec 300' if extra else ''})", want, v))
# MASK:audio block 0x007dcc00: planted hash change at record 303 alone must stay IDENTICAL (MASK row wins)
v = score(plant("007dcc00_maskaudio", 0x007dcc00, set(), False, 303))
ok &= v[0].startswith("IDENTICAL")
res.append(("0x007dcc00 hash at rec 303 (MASK:audio)", "IDENTICAL", v))

# Neighbour plants (parent condition 2, run 63): for every contiguous run of entry words, the word just below and the word just
# above, planted alone (dumps + that block's hash at every record): each must be caught in its block.
for eid, words in sorted(pc.ALLOWED["entries"].items()):
    ws = sorted(words)
    runs, cur = [], [ws[0]]
    for v in ws[1:]:
        if v == cur[-1] + 4:
            cur.append(v)
        else:
            runs.append(cur); cur = [v]
    runs.append(cur)
    for r in runs:
        for nb, side in ((r[0] - 4, "below"), (r[-1] + 4, "above")):
            if nb in pc.VARIANT_WORDS:
                res.append((f"{eid} neighbour {nb:#010x} ({side})", "skip", ("another entry's word",)))
                continue
            blk = nb & ~0x3ff
            v = score(plant(f"nb_{nb:08x}", blk, {nb}, True, None))
            good = v[0].startswith("DIVERGED") and hex(blk) in v[2]
            ok &= good
            res.append((f"{eid} neighbour {nb:#010x} ({side}, block {blk:#010x})", "DIVERGED", v))

# IOBUF unit checks on a synthetic entry (no IOBUF row is active in the set): block column 2, raw word w at column 3, k = 1
lo, w = 0x007dd000, 0x007dd010
pc.IOBUF_BLOCKS[lo] = ({w}, 1, "SYNTH")
pc.ALLOWED["entries"]["SYNTH"] = {w}
rawpos = {w: 3}
mk = lambda rows: [list(r) for r in rows]
ra = mk([[0, 0, 1, 7]] * 4)
cases = [("blip with raw diff, equal next record", mk([[0, 0, 1, 7], [0, 0, 2, 8], [0, 0, 1, 7], [0, 0, 1, 7]]), 1, True),
         ("blip without raw diff", mk([[0, 0, 1, 7], [0, 0, 2, 7], [0, 0, 1, 7], [0, 0, 1, 7]]), 1, False),
         ("two-record difference (k = 1)", mk([[0, 0, 1, 7], [0, 0, 2, 8], [0, 0, 2, 8], [0, 0, 1, 7]]), 1, False),
         ("difference at the last record", mk([[0, 0, 1, 7], [0, 0, 1, 7], [0, 0, 1, 7], [0, 0, 2, 8]]), 3, False)]
for name, rr, i, want in cases:
    got = pc.iobuf_ok(rr, ra, i, 2, lo, rawpos, 4)
    ok &= got == want
    res.append((f"iobuf_ok: {name}", str(want), (str(got),)))
del pc.IOBUF_BLOCKS[lo], pc.ALLOWED["entries"]["SYNTH"]

lines = [f"{a}\twant {b}\tgot {c}" for a, b, c in res]
lines.append("PLANT TEST " + ("PASS" if ok else "FAIL"))
lines.append(f"allowed set sha256 {pc.ALLOWED['sha256']}")
Path(__file__).with_name("plant_allowed.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")
print("\n".join(lines))
sys.exit(0 if ok else 1)
