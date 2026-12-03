"""REPLAY-SIMRETURN-COMPARE-62: block-by-block compare of the two sim-return records (original detorig.py --simret, exe
MASHED_REPLAY_TRACE_SIMRET), each a one-record run directory <run>/simret (meta.json, ticks.bin, image dump).
    py -3.12 verify/raceload_20261203/simret62/simret_compare.py <orig>/simret <exe>/simret --md OUT.md --json OUT.json
Uses re/frida/detorig_firstdiv.py's loader (code-trap refusal included), block hashes, mask files and pointer-pair rule.
Record level: block hashes and raw words of the one record. Dword level: the two image dumps, each re-hashed against its
own record first, every dword of each divergent block that differs, classed MASK (mask file row) / PTR (both sides heap
pointers, detorig is_ptr_pair) / VALUE. Blocks whose 1 KB is fully masked are left out, as in detorig_firstdiv.py."""
import argparse, json, sys
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "re" / "frida"))
from detorig import DATA_LO, is_ptr_pair, load_norm, region_of  # noqa: E402
from detorig_firstdiv import DEF_MASKS, block_hashes, load_run, read_dump  # noqa: E402

ap = argparse.ArgumentParser()
ap.add_argument("ref"); ap.add_argument("run")
ap.add_argument("--masks", default=DEF_MASKS)
ap.add_argument("--md", default=""); ap.add_argument("--json", default="")
ap.add_argument("--max-dwords", type=int, default=400)
a = ap.parse_args()

A, B = load_run(a.ref), load_run(a.run)
ta, tb = A["t"], B["t"]
assert ta["recw"] == tb["recw"] and ta["block"] == tb["block"] and ta["nblk"] == tb["nblk"], "different record layout"
assert len(A["recs"]) == 1 and len(B["recs"]) == 1, "a simret dir holds one record"
blk, nblk = ta["block"], ta["nblk"]
ra, rb = A["recs"][0], B["recs"][0]
mk = load_norm(a.masks)["mask"] if a.masks else {}
va0 = lambda j: DATA_LO + j * blk
full_masked = np.array([all(va0(j) + 4 * w in mk for w in range(blk // 4)) for j in range(nblk)])
hd = ra[2: 2 + nblk] != rb[2: 2 + nblk]
div_blocks = [j for j in np.nonzero(hd & ~full_masked)[0]]
raw_va = []
for lo, hi in ta.get("raw") or []:
    raw_va += list(range(lo, hi, 4))
raw_div = []
for k, v in enumerate(raw_va):
    x, y = int(ra[2 + nblk + k]), int(rb[2 + nblk + k])
    if x != y:
        raw_div.append((v, x, y, "MASK" if v in mk else ("PTR" if is_ptr_pair(x, y) else "VALUE")))

out = []
P = out.append
sa, sb = A["meta"].get("simret", {}), B["meta"].get("simret", {})
P(f"# Sim-return record compare: {A['dir']} ({A['side']}) vs {B['dir']} ({B['side']})")
P("")
P(f"- original simret: tick {ra[0]} N {ra[1]}; meta {json.dumps({k: sa.get(k) for k in ('va', 'ret', 'ret_raw', 'arg0', 'calls', 'phase', 'tick', 'n')})}")
P(f"- exe simret: tick {rb[0]} N {rb[1]}; meta {json.dumps({k: sb.get(k) for k in ('va', 'site', 'ret_raw', 'arg0', 'phase', 'tick', 'n')})}")
P(f"- code_trap (exe): {B['meta'].get('code_trap')}")
P(f"- blocks: {nblk} x {blk} B; fully masked (left out) {int(full_masked.sum())}; differing {int(hd.sum())}; "
  f"differing and not fully masked {len(div_blocks)}")
P(f"- raw words: {len(raw_va)}; differing {len(raw_div)} (VALUE {sum(1 for r in raw_div if r[3] == 'VALUE')}, "
  f"PTR {sum(1 for r in raw_div if r[3] == 'PTR')}, MASK {sum(1 for r in raw_div if r[3] == 'MASK')})")
verdict = "IDENTICAL" if not div_blocks and not any(r[3] == "VALUE" for r in raw_div) else "DIVERGENT"
P(f"- **verdict: {verdict}**" + (f", first divergent block 0x{va0(div_blocks[0]):08x}..0x{va0(div_blocks[0]) + blk:08x} "
                                   f"({region_of(va0(div_blocks[0])) if callable(region_of) else ''})" if div_blocks else ""))

rep = {"ref": str(A["dir"]), "run": str(B["dir"]), "verdict": verdict, "nblk": nblk, "block": blk,
       "fully_masked": int(full_masked.sum()), "blocks_differing": int(hd.sum()),
       "blocks_divergent": [hex(va0(j)) for j in div_blocks], "raw_divergent": [[hex(v), hex(x), hex(y), c] for v, x, y, c in raw_div],
       "orig_simret": sa, "exe_simret": sb}

# dword level from the two dumps
da, db = A["dumps"], B["dumps"]
if da and db:
    pa, pb = next(iter(da.values())), next(iter(db.values()))
    wa, wb = read_dump(pa), read_dump(pb)
    for nm, w, rec in (("original", wa, ra), ("exe", wb, rb)):
        h = block_hashes(w, blk // 4, nblk)
        bad = int(np.count_nonzero(h != rec[2: 2 + nblk]))
        P(f"- {nm} dump {Path(nm == 'original' and pa or pb).name} re-hashed against its record: {bad} block(s) differ")
        rep[f"{nm}_dump_rehash_bad"] = bad
    rows = []
    cls_n = {"VALUE": 0, "PTR": 0, "MASK": 0}
    per_block = []
    for j in div_blocks:
        lo = j * (blk // 4)
        idx = [lo + i for i in range(blk // 4) if lo + i < wa.size and int(wa[lo + i]) != int(wb[lo + i])]
        bc = {"VALUE": 0, "PTR": 0, "MASK": 0}
        for i in idx:
            va = DATA_LO + 4 * i
            x, y = int(wa[i]), int(wb[i])
            c = "MASK" if va in mk else ("PTR" if is_ptr_pair(x, y) else "VALUE")
            bc[c] += 1; cls_n[c] += 1
            rows.append((va, x, y, c))
        per_block.append((va0(j), bc))
    first_val = next((r for r in rows if r[3] == "VALUE"), None)
    P(f"- dwords differing in the divergent blocks: VALUE {cls_n['VALUE']}, PTR {cls_n['PTR']}, MASK {cls_n['MASK']}")
    if first_val:
        P(f"- **first VALUE dword: 0x{first_val[0]:08x}** original 0x{first_val[1]:08x} exe 0x{first_val[2]:08x}")
    rep["dword_classes"] = cls_n
    rep["first_value_dword"] = [hex(first_val[0]), hex(first_val[1]), hex(first_val[2])] if first_val else None
    rep["per_block"] = [[hex(v), c] for v, c in per_block]
    P("")
    P("## Divergent blocks (dwords per class)")
    P("")
    P("| block | VALUE | PTR | MASK |")
    P("|---|---|---|---|")
    for v, c in per_block:
        P(f"| 0x{v:08x} | {c['VALUE']} | {c['PTR']} | {c['MASK']} |")
    P("")
    P(f"## First {a.max_dwords} VALUE dwords")
    P("")
    P("| va | original | exe |")
    P("|---|---|---|")
    vals = [r for r in rows if r[3] == "VALUE"]
    for va, x, y, c in vals[: a.max_dwords]:
        P(f"| 0x{va:08x} | 0x{x:08x} | 0x{y:08x} |")
    rep["value_dwords"] = [[hex(va), hex(x), hex(y)] for va, x, y, c in vals]
else:
    P("- dword level: a side has no dump")
P("")
P("## Raw-word differences")
P("")
for v, x, y, c in raw_div[:200]:
    P(f"- 0x{v:08x} original 0x{x:08x} exe 0x{y:08x} {c}")
text = "\n".join(out) + "\n"
print(text[:6000])
if a.md:
    Path(a.md).write_text(text)
if a.json:
    Path(a.json).write_text(json.dumps(rep, indent=1))
