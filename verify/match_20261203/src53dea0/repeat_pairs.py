"""ORACLE-REPEATABILITY-62: the oracle's IDENTICAL-FOR-N verdict for every pair of runs.
    py -3.12 verify/match_20261203/src53dea0/repeat_pairs.py <out.tsv> name=dir [name=dir ...]
For each pair runs re/frida/detorig_firstdiv.py A B --no-statics --json (default masks: warp_normalize.tsv + replay_masks.tsv) and
keeps its NEW-block verdict (`identical_for_n_new_blocks`, the detorig_ticks.py rule: a block counts once it differs after having
been equal), the first NEW block and its record, the first divergent record (any counted block), and the number of blocks that
differ at every record. IDENTICAL-FOR-600 = identical_for_n_new_blocks == records."""
import itertools, json, subprocess, sys, tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
out = Path(sys.argv[1])
runs = dict(a.split("=", 1) for a in sys.argv[2:])
rows = [["a", "b", "records", "identical_for_n_new", "verdict", "first_new_block", "first_new_record", "first_divergent_record",
         "always_differ_blocks"]]
tmp = Path(tempfile.mkdtemp())
pairs = list(itertools.combinations(runs, 2))
for k, (a, b) in enumerate(pairs, 1):
    js = tmp / f"{a}_{b}.json"
    r = subprocess.run(["py", "-3.12", str(ROOT / "re/frida/detorig_firstdiv.py"), runs[a], runs[b], "--no-statics", "--json", str(js)],
                       cwd=ROOT, capture_output=True, text=True)
    if not js.exists():
        rows.append([a, b, "-", "-", "ERROR", r.stderr.strip().splitlines()[-1][:120] if r.stderr.strip() else "", "", "", ""])
        print(f"[{k}/{len(pairs)}] {a} {b} ERROR", flush=True)
        continue
    d = json.loads(js.read_text())
    n, idn = d.get("records"), d.get("identical_for_n_new_blocks")
    fnb = d.get("first_new_block") or ["", ""]
    v = "IDENTICAL-FOR-%s" % n if idn == n else "DIVERGED"
    rows.append([a, b, str(n), str(idn), v, str(fnb[0]), str(fnb[1]), str(d.get("first_divergent_record")),
                 str(len(d.get("constant_blocks_explained") or []))])
    print(f"[{k}/{len(pairs)}] {a} {b} {v} {idn} of {n} first NEW {fnb[0]} @ record {fnb[1]}", flush=True)
out.write_text("\n".join("\t".join(x) for x in rows) + "\n", encoding="utf-8")
