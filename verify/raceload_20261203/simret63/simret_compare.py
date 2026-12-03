"""REPLAY-SIMRETURN-COMPARE-62 (run 63 copy: the two sides may carry different --tick-raw lists; block hashes need the same
block layout, raw words are compared on the VAs both lists hold): block-by-block compare of the two sim-return records (original detorig.py --simret, exe
MASHED_REPLAY_TRACE_SIMRET), each a one-record run directory <run>/simret (meta.json, ticks.bin, image dump).
    py -3.12 verify/raceload_20261203/simret62/simret_compare.py <orig>/simret <exe>/simret --exe-map mashed_re_ddk.map
        --ref-main <orig> --run-main <exe> --md OUT.md --json OUT.json
Uses re/frida/detorig_firstdiv.py's loader (code-trap refusal included), block hashes, mask files, pointer-pair rule and
IMGPTR rule (reference value inside MASHED.exe's image 0x00400000..0x00995000, run value inside the exe image from the map).
Record level: block hashes and raw words of the one record. Dword level: the two image dumps, each re-hashed against its
own record first; every dword of each divergent block that differs, classed MASK / PTR / IMGPTR / VALUE. A block whose
differing dwords are all MASK / PTR / IMGPTR is "explained". Blocks whose 1 KB is fully masked are left out.
With --ref-main / --run-main: each side's ticks.bin record at the simret record's tick (the last tick record before the
call) splits the divergent blocks into "already different at that record" and "new at the sim return" (equal at that
record on both sides, different at the return)."""
import argparse, json, sys
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "re" / "frida"))
from detorig import DATA_LO, is_ptr_pair, load_norm  # noqa: E402
from detorig_firstdiv import DEF_MASKS, ExeMap, block_hashes, load_run, read_dump  # noqa: E402

ap = argparse.ArgumentParser()
ap.add_argument("ref"); ap.add_argument("run")
ap.add_argument("--masks", default=DEF_MASKS)
ap.add_argument("--exe-map", default="")
ap.add_argument("--ref-main", default=""); ap.add_argument("--run-main", default="")
ap.add_argument("--md", default=""); ap.add_argument("--json", default="")
ap.add_argument("--max-dwords", type=int, default=200)
a = ap.parse_args()

A, B = load_run(a.ref), load_run(a.run)
ta, tb = A["t"], B["t"]
assert ta["block"] == tb["block"] and ta["nblk"] == tb["nblk"], "different record layout"
assert len(A["recs"]) == 1 and len(B["recs"]) == 1, "a simret dir holds one record"
blk, nblk, bw = ta["block"], ta["nblk"], ta["block"] // 4
ra, rb = A["recs"][0], B["recs"][0]
mk = load_norm(a.masks)["mask"] if a.masks else {}
em = ExeMap(a.exe_map)
va0 = lambda j: DATA_LO + j * blk


def cls(va, x, y):
    if va in mk:
        return "MASK"
    if is_ptr_pair(x, y):
        return "PTR"
    if (0x00400000 <= x < 0x00995000 and em.in_image(y)) or (0x00400000 <= y < 0x00995000 and em.in_image(x)):
        return "IMGPTR"
    return "VALUE"


full_masked = np.array([all(va0(j) + 4 * w in mk for w in range(bw)) for j in range(nblk)])
hd = ra[2: 2 + nblk] != rb[2: 2 + nblk]
div_blocks = [int(j) for j in np.nonzero(hd & ~full_masked)[0]]
def raw_index(t):
    out = {}
    for lo, hi in t.get("raw") or []:
        for v in range(lo, hi, 4):
            out.setdefault(v, len(out))
    return out


ia, ib = raw_index(ta), raw_index(tb)
raw_va = sorted(set(ia) & set(ib))
raw_div = [(v, int(ra[2 + nblk + ia[v]]), int(rb[2 + nblk + ib[v]])) for v in raw_va if ra[2 + nblk + ia[v]] != rb[2 + nblk + ib[v]]]
raw_div = [(v, x, y, cls(v, x, y)) for v, x, y in raw_div]

# the record at the same tick in each main run (the last tick record before the call)
prev = None
if a.ref_main and a.run_main:
    MA, MB = load_run(a.ref_main), load_run(a.run_main)
    ia = np.nonzero(MA["recs"][:, 0] == ra[0])[0]; ib = np.nonzero(MB["recs"][:, 0] == rb[0])[0]
    if ia.size and ib.size:
        pa, pb = MA["recs"][ia[-1]], MB["recs"][ib[-1]]
        prev = {"tick_ref": int(pa[0]), "tick_run": int(pb[0]), "index_ref": int(ia[-1]), "index_run": int(ib[-1]),
                "eq": pa[2: 2 + nblk] == pb[2: 2 + nblk],
                "ref_moved": pa[2: 2 + nblk] != ra[2: 2 + nblk], "run_moved": pb[2: 2 + nblk] != rb[2: 2 + nblk]}

out = []
P = out.append
sa, sb = A["meta"].get("simret", {}), B["meta"].get("simret", {})
ret_b = int(sb.get("ret_raw", "0x0"), 16) if sb.get("ret_raw") else 0
P(f"# Sim-return record compare: {A['dir']} ({A['side']}) vs {B['dir']} ({B['side']})")
P("")
P(f"- original simret: tick {ra[0]} N {ra[1]}; call site return {sa.get('ret')} (inside 0x00492d30), arg0 {sa.get('arg0')}, "
  f"calls entered after the anchor {sa.get('calls')}, phase byte 0x00771968 = {sa.get('phase')}")
P(f"- exe simret: tick {rb[0]} N {rb[1]}; {sb.get('site')}, wrapper return 0x{ret_b:x} = {em.label(ret_b) if ret_b else '-'}, "
  f"arg0 {sb.get('arg0')}, phase {sb.get('phase')}")
P(f"- N differs by scope (exe N = the knob's wrapped clock reads, detorig N = every main-thread clock call): compare with --n-ok")
P(f"- code_trap (exe): {B['meta'].get('code_trap')}")
P(f"- blocks: {nblk} x {blk} B; fully masked (left out) {int(full_masked.sum())}; hash differs {int(hd.sum())}; "
  f"differs and not fully masked {len(div_blocks)}")
rc = {c: sum(1 for r in raw_div if r[3] == c) for c in ("VALUE", "PTR", "IMGPTR", "MASK")}
P(f"- raw words: {len(raw_va)}; differing {len(raw_div)} {rc}")

rep = {"ref": str(A["dir"]), "run": str(B["dir"]), "nblk": nblk, "block": blk,
       "fully_masked": int(full_masked.sum()), "blocks_hash_differ": int(hd.sum()),
       "raw_classes": rc, "orig_simret": sa, "exe_simret": sb, "exe_ret_label": em.label(ret_b) if ret_b else None}

da, db = A["dumps"], B["dumps"]
if not (da and db):
    raise SystemExit("a side has no dump")
pa_f, pb_f = next(iter(da.values())), next(iter(db.values()))
wa, wb = read_dump(pa_f), read_dump(pb_f)
for nm, w, rec, f in (("original", wa, ra, pa_f), ("exe", wb, rb, pb_f)):
    bad = int(np.count_nonzero(block_hashes(w, bw, nblk) != rec[2: 2 + nblk]))
    P(f"- {nm} dump {Path(f).name} re-hashed against its record: {bad} block(s) differ")
    rep[f"{nm}_dump_rehash_bad"] = bad

blocks = []
for j in div_blocks:
    lo = j * bw
    c = {"VALUE": [], "PTR": 0, "IMGPTR": 0, "MASK": 0}
    for i in range(lo, min(lo + bw, wa.size)):
        x, y = int(wa[i]), int(wb[i])
        if x == y:
            continue
        k = cls(DATA_LO + 4 * i, x, y)
        if k == "VALUE":
            c["VALUE"].append((DATA_LO + 4 * i, x, y))
        else:
            c[k] += 1
    st = None
    if prev is not None:
        st = "new" if prev["eq"][j] else "already"
    blocks.append({"j": j, "va": va0(j), "c": c, "state": st,
                   "ref_moved": None if prev is None else bool(prev["ref_moved"][j]),
                   "run_moved": None if prev is None else bool(prev["run_moved"][j])})
unexpl = [b for b in blocks if b["c"]["VALUE"]]
expl = [b for b in blocks if not b["c"]["VALUE"]]
verdict = "IDENTICAL" if not unexpl and not rc["VALUE"] else "DIVERGENT"
P(f"- divergent blocks explained (only MASK / PTR / IMGPTR dwords): {len(expl)}; with VALUE dwords: {len(unexpl)}")
rep["verdict"] = verdict
rep["blocks_explained"] = [hex(b["va"]) for b in expl]
if prev is not None:
    P(f"- record at the same tick: original index {prev['index_ref']} (tick {prev['tick_ref']}), exe index {prev['index_run']} "
      f"(tick {prev['tick_run']}); blocks equal at that record on both sides {int(prev['eq'].sum())} of {nblk}")
    P(f"- blocks the sim call moved (record at that tick -> sim return): original {int(prev['ref_moved'].sum())}, "
      f"exe {int(prev['run_moved'].sum())}")
    new = [b for b in unexpl if b["state"] == "new"]
    old = [b for b in unexpl if b["state"] == "already"]
    P(f"- VALUE blocks **new at the sim return** (equal at the tick record, different at the return): {len(new)}; "
      f"already different at the tick record: {len(old)}")
    rep["value_blocks_new"] = [hex(b["va"]) for b in new]
    rep["value_blocks_already"] = [hex(b["va"]) for b in old]
    if new:
        b = new[0]
        v = b["c"]["VALUE"][0]
        P(f"- **first VALUE block new at the sim return: 0x{b['va']:08x}..0x{b['va'] + blk:08x}**, first VALUE dword 0x{v[0]:08x} "
          f"original 0x{v[1]:08x} exe 0x{v[2]:08x} (moved by the call: original {b['ref_moved']}, exe {b['run_moved']})")
        rep["first_new_value_block"] = hex(b["va"]); rep["first_new_value_dword"] = [hex(v[0]), hex(v[1]), hex(v[2])]
P(f"- **verdict: {verdict}**" + (f", first divergent block with a VALUE dword 0x{unexpl[0]['va']:08x}..0x{unexpl[0]['va'] + blk:08x}, "
                                   f"first VALUE dword 0x{unexpl[0]['c']['VALUE'][0][0]:08x} original 0x{unexpl[0]['c']['VALUE'][0][1]:08x} "
                                   f"exe 0x{unexpl[0]['c']['VALUE'][0][2]:08x}" if unexpl else ""))
P("")
P("## Divergent blocks with VALUE dwords")
P("")
P("| block | state at the tick record | moved by the call (orig / exe) | VALUE | PTR | IMGPTR | MASK | first VALUE dword (orig / exe) |")
P("|---|---|---|---|---|---|---|---|")
for b in unexpl:
    c = b["c"]; v = c["VALUE"][0]
    P(f"| 0x{b['va']:08x} | {b['state']} | {b['ref_moved']} / {b['run_moved']} | {len(c['VALUE'])} | {c['PTR']} | {c['IMGPTR']} | {c['MASK']} | "
      f"0x{v[0]:08x}: 0x{v[1]:08x} / 0x{v[2]:08x} |")
P("")
P("## Blocks new at the sim return: VALUE dwords")
P("")
P("| va | original | exe |")
P("|---|---|---|")
nv = [v for b in unexpl if b["state"] == "new" for v in b["c"]["VALUE"]]
for va, x, y in nv[: a.max_dwords]:
    P(f"| 0x{va:08x} | 0x{x:08x} | 0x{y:08x} |")
rep["value_dwords_new"] = [[hex(va), hex(x), hex(y)] for va, x, y in nv]
rep["blocks"] = [{"va": hex(b["va"]), "state": b["state"], "ref_moved": b["ref_moved"], "run_moved": b["run_moved"],
                  "VALUE": len(b["c"]["VALUE"]), "PTR": b["c"]["PTR"], "IMGPTR": b["c"]["IMGPTR"], "MASK": b["c"]["MASK"],
                  "value_dwords": [[hex(va), hex(x), hex(y)] for va, x, y in b["c"]["VALUE"][:64]]} for b in blocks]
P("")
P("## Raw-word differences (VALUE only)")
P("")
for v, x, y, c in raw_div:
    if c == "VALUE":
        P(f"- 0x{v:08x} original 0x{x:08x} exe 0x{y:08x}")
text = "\n".join(out) + "\n"
print(text[:7000])
if a.md:
    Path(a.md).write_text(text)
if a.json:
    Path(a.json).write_text(json.dumps(rep, indent=1))
