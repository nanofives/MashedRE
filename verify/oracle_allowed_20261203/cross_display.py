"""ORACLE-ALLOWED-SET-62, L0 ask on 0x00911f80 (case A / case B): does the display attached at game start reach any compared state?
Every pair of runs on DIFFERENT displays, scored strictly (verdict(a, b, b): masks + allowed set only, no reference-pair blocks), with
the board word 0x00911f80 read from each run's raw columns (record 0) and the display from its ctx.json when it has one.
    py -3.12 verify/oracle_allowed_20261203/cross_display.py name=dir [name=dir ...]
Also scored WITHOUT the BOARD-MODECOUNT row (the word alone unmasked): the only expected difference is block 0x00911c00.
Writes cross_display.tsv next to this file.
"""
import itertools, json, sys
from pathlib import Path

import numpy as np

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1] / "re" / "frida"))
import prov_compare as pc  # noqa: E402

runs = dict(a.split("=", 1) for a in sys.argv[1:])


def board(d):
    m = json.loads((Path(d) / "meta.json").read_text())
    t = m["ticks"]
    rv = [v for lo, hi in t["raw"] for v in range(lo, hi, 4)]
    if 0x00911f80 not in rv:
        return "n/a"
    raw = np.fromfile(Path(d) / t["file"], dtype="<u4", count=t["recw"])
    return hex(int(raw[2 + t["nblk"] + rv.index(0x00911f80)]))


def disp(d):
    c = Path(str(d) + ".ctx.json")
    if c.exists():
        x = json.loads(c.read_text()).get("display") or {}
        return ";".join(f"{a['device']}={a['adapter']}" for a in x.get("attached", [])) + f" {x.get('screen')}"
    return "-"


B = {n: board(d) for n, d in runs.items()}
rows = [["a", "b", "board_a", "board_b", "verdict", "identical_for", "first_blocks", "verdict_without_board_row", "first_blocks_2"]]
for a, b in itertools.combinations(runs, 2):
    if B[a] == B[b]:
        continue
    r = pc.verdict(runs[a], runs[b], runs[b])
    w, pw = pc.VARIANT_BLOCKS.pop(0x00911c00)
    pc.VARIANT_WORDS.difference_update(w)
    try:
        r2 = pc.verdict(runs[a], runs[b], runs[b])
    finally:
        pc.VARIANT_BLOCKS[0x00911c00] = (w, pw)
        pc.VARIANT_WORDS.update(w)
    fb = lambda x: ",".join(k[0] for k in ((x.get("first") or {}).get("blocks") or [])[:4])
    rows.append([a, b, B[a], B[b], r["verdict"], str(r["identical_for"]), fb(r), r2["verdict"] + " " + str(r2["identical_for"]), fb(r2)])
    print("\t".join(rows[-1]), flush=True)
out = HERE / "cross_display.tsv"
out.write_text("\n".join("\t".join(x) for x in rows) + "\n" + "\n".join(f"# {n}\tboard {B[n]}\tdisplay {disp(d)}\t{d}"
                                                                         for n, d in runs.items()) + "\n", encoding="utf-8")
print(f"{len(rows) - 1} cross-display pairs, IDENTICAL {sum(x[4].startswith('IDENTICAL') for x in rows[1:])}")
