"""RACE-TICK-SRC-00538D60: provlink bodies JSON for re/match/rwl03/00538d60.c (0x00538d60), same link and JSON shape as
verify/raceload_20261202/ticksrc487280/provlink_pair.py.
    py -3.12 verify/raceload_20261202/ticksrc538d60/provlink_one.py <out.json>"""
import json, pathlib, sys
ROOT = pathlib.Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "re/tools/prov")); sys.path.insert(0, str(ROOT / "re/tools/match"))
import provlink, match as M
bodies = []
for rva, src in (("0x00538d60", "re/match/rwl03/00538d60.c"),):
    res = provlink.link(ROOT / src, int(rva, 16))
    res.update({"rva": rva, "source": src, "pct": 0.0, "equiv": "-", "orig_size": M.ghidra_size(int(rva, 16))})
    bodies.append(res)
    print(rva, res["status"], res.get("size"), res.get("unresolved"), {k: (len(v) if hasattr(v, "__len__") else v) for k, v in (res.get("writes") or {}).items()})
pathlib.Path(sys.argv[1]).write_text(json.dumps({"bodies": bodies}, indent=0))
