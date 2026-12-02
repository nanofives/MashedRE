"""MATCH-RAISE-00487280 (copy of verify/raceload_20261202/ticksrc487280/provlink_pair.py): provlink bodies JSON for the two racepath sources (0x00487280, 0x00487180).
provlink.py --rvas picks 0x00487180's source from verify/equivcheck_20261111/measure_v4.tsv (re/match/tlr, the 11.7%
g2s near miss), so this calls provlink.link() with the new files directly. Same link, same JSON shape.
    py -3.12 verify/match_20261202/raise487280/provlink_pair.py <out.json>"""
import json, pathlib, sys
ROOT = pathlib.Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "re/tools/prov")); sys.path.insert(0, str(ROOT / "re/tools/match"))
import provlink, match as M
bodies = []
for rva, src in (("0x00487280", "re/match/racepath/00487280.c"), ("0x00487180", "re/match/racepath/00487180.c")):
    res = provlink.link(ROOT / src, int(rva, 16))
    res.update({"rva": rva, "source": src, "pct": 0.0, "equiv": "-", "orig_size": M.ghidra_size(int(rva, 16))})
    bodies.append(res)
    print(rva, res["status"], res.get("size"), res.get("unresolved"), {k: (len(v) if hasattr(v, "__len__") else v) for k, v in (res.get("writes") or {}).items()})
pathlib.Path(sys.argv[1]).write_text(json.dumps({"bodies": bodies}, indent=0))
