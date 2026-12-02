"""MATCH-RAISE-00487280: replay bisect over intermediate sources of 0x00487280 (same harness as run_all.py).
    test-slot py -3.12 verify/match_20261202/raise487280/replay_bisect.py LABEL=path/to/source.c [...]
Each source is linked with provlink (plus the admitted callback 0x00487180), run as one arm and compared to c0."""
import json, pathlib, subprocess, sys
WT = pathlib.Path(__file__).resolve().parents[3]
sys.path.insert(0, str(WT / "re/tools/prov")); sys.path.insert(0, str(WT / "re/tools/match"))
import provlink, match as M
D = "D:/MashedWT/MATCH-RAISE-00487280_data"
ARM = str(pathlib.Path(__file__).resolve().parent / "run_arm.py")
for spec in sys.argv[1:]:
    lab, src = spec.split("=", 1)
    bodies = []
    for rva, s in (("0x00487280", pathlib.Path(src)), ("0x00487180", WT / "re/match/racepath/00487180.c")):
        res = provlink.link(s, int(rva, 16))
        res.update({"rva": rva, "source": str(s), "pct": 0.0, "equiv": "-", "orig_size": M.ghidra_size(int(rva, 16))})
        bodies.append(res)
        print(lab, rva, res["status"], res.get("size"), res.get("unresolved"), flush=True)
    pj = f"{D}/prov_{lab}.json"
    pathlib.Path(pj).write_text(json.dumps({"bodies": bodies}, indent=0))
    rc = subprocess.call(["py", "-3.12", ARM, lab, "--prov", pj], cwd=WT)
    out = subprocess.run(["py", "-3.12", "re/frida/prov_compare.py", f"{D}/insitu/{lab}", f"{D}/insitu/c0", f"{D}/insitu/c0",
                          "--json", f"{D}/insitu/cmp_strict_{lab}_c0.json"], cwd=WT, capture_output=True, text=True).stdout
    print(lab, "arm rc", rc, "|", out.splitlines()[0] if out else "no compare output", flush=True)
