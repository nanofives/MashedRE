"""REF-REFRESH-ON-NEW-BOARD: re/frida/detorig_ticks.py (the RO-REF-NAME pair verdict, IDENTICAL-FOR-N over NEW blocks) for a list
of run pairs, with the RO-REF-NAME control rule: --masks re/frida/warp_normalize.tsv,re/frida/replay_masks.tsv
--ignore 0x00614400-0x00614800,0x00771800-0x00771c00. One TSV row per pair: verdict, NEW blocks (first tick), and the CONSTANT
blocks (differ at every compared tick; detorig_ticks does not end IDENTICAL-FOR-N on them, so they are listed apart).
    py -3.12 verify/refrefresh_20261203/pairs_ticks.py <out.tsv> name=dir [name=dir ...] [--pairs a:b,a:c]   (default: all pairs)"""
import itertools, json, subprocess, sys, tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
args = sys.argv[1:]
out = Path(args.pop(0))
sel = None
if "--pairs" in args:
    i = args.index("--pairs"); sel = [tuple(p.split(":")) for p in args[i + 1].split(",")]; del args[i:i + 2]
runs = dict(a.split("=", 1) for a in args)
pairs = sel or list(itertools.combinations(runs, 2))
rows = [["a", "b", "ticks", "identical_for_n", "dn_warp", "n_misalign_at", "new_blocks", "n_constant", "constant_blocks",
         "raw_first_diff"]]
for a, b in pairs:
    with tempfile.TemporaryDirectory() as td:
        j = Path(td) / "t.json"
        r = subprocess.run(["py", "-3.12", str(ROOT / "re/frida/detorig_ticks.py"), runs[a], runs[b], "--masks",
                            "re/frida/warp_normalize.tsv,re/frida/replay_masks.tsv", "--ignore",
                            "0x00614400-0x00614800,0x00771800-0x00771c00", "--json", str(j)],
                           cwd=ROOT, capture_output=True, text=True)
        if r.returncode or not j.exists():
            rows.append([a, b, "ERROR", r.stdout[-200:].replace("\n", " ") + r.stderr[-200:].replace("\n", " ")] + [""] * 6)
            continue
        d = json.loads(j.read_text())
    cb = d.get("constant_blocks") or []
    rows.append([a, b, str(d["ticks_compared"]), f"{d['identical_for_ticks']} of {d['ticks_compared']}", str(d.get("dn_warp")),
                 str(d.get("n_misalign_at")), " ".join(f"{x[0]}@{x[1]}" for x in d.get("new_blocks") or []), str(len(cb)),
                 " ".join(x[0] for x in cb), " ".join(f"{x[0]}@{x[1]}" for x in (d.get("raw_first_diff") or [])[:6])])
out.write_text("\n".join("\t".join(r) for r in rows) + "\n", encoding="utf-8")
for r in rows:
    print("\t".join(c[:160] for c in r))
