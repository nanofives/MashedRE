"""RACE-TICK-SRC-00539EC0: provlink bodies JSON for the hand source re/match/racepath/00539ec0.c (copy of
ticksrc487280/provlink_pair.py: provlink.py --rvas would take the 12.4% g2s source re/match/rwl03/00539ec0.c from
measure_v4.tsv). Same link, same JSON shape.
    py -3.12 verify/raceload_20261202/ticksrc539ec0/provlink_pair.py <out.json>"""
import json, pathlib, sys
ROOT = pathlib.Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "re/tools/prov")); sys.path.insert(0, str(ROOT / "re/tools/match"))
import provlink, match as M
bodies = []
for rva, src in (("0x00539ec0", "re/match/racepath/00539ec0.c"),):
    res = provlink.link(ROOT / src, int(rva, 16))
    res.update({"rva": rva, "source": src, "pct": 0.0, "equiv": "-", "orig_size": M.ghidra_size(int(rva, 16))})
    bodies.append(res)
    print(rva, res["status"], res.get("size"), res.get("unresolved"), {k: (len(v) if hasattr(v, "__len__") else v) for k, v in (res.get("writes") or {}).items()})
pathlib.Path(sys.argv[1]).write_text(json.dumps({"bodies": bodies}, indent=0))
