"""HB-EQUIVDYN-SUMORDER: re-run equiv_dyn on every ADMITTED.tsv row.

Per row: the default and seeded legs with the base tool (equiv_dyn.py at 50a1fec43) and with this branch's tool (same
run count as recorded in ADMITTED.tsv, seed 1), and the branch's float-mix leg (64 runs). The base and branch legs
must give identical tallies (the float-mix changes are gated on FLOATMIX); each is also compared with the counts the
row recorded at admission.

    py -3.12 verify/equivdyn_sumorder_20261203/rerun_admitted.py [--jobs 8] [--only 0x...] [--out <tsv>]
"""
import argparse
import concurrent.futures as cf
import pathlib
import re
import subprocess
import sys
import types

ROOT = pathlib.Path(__file__).resolve().parents[2]
MD = ROOT / "re/tools/match"
BASE = "50a1fec43"
FLOAT_RUNS = 64


def load_modules():
    sys.path.insert(0, str(MD))
    import equiv_dyn as new  # noqa: E402
    src = subprocess.run(["git", "-C", str(ROOT), "show", f"{BASE}:re/tools/match/equiv_dyn.py"],
                         capture_output=True, text=True, check=True).stdout
    base = types.ModuleType("equiv_dyn_base")
    base.__file__ = str(MD / "equiv_dyn.py")
    exec(compile(src, "equiv_dyn_base", "exec"), base.__dict__)
    return base, new


def tally_str(t):
    return f"same={t['same']} inc={t['inconclusive']} diff={t['differs']}"


def recorded(cell):
    m = re.search(r"same=(\d+) inc=(\d+) diff=(\d+)", cell)
    return (int(m.group(1)), int(m.group(2)), int(m.group(3))) if m else None


def work(row):
    rva, src, verdict, rdef, rseed = row
    base, new = load_modules()
    m = re.search(r"IGNORE\(([^)]*)\)", verdict)
    ign = tuple(x.strip().lower() for x in m.group(1).split(",")) if m else ()
    rd = recorded(rdef)
    runs = sum(rd) if rd else 16
    out = {"rva": rva, "src": src, "runs": runs, "ign": ",".join(ign)}
    try:
        for name, mod in (("base", base), ("new", new)):
            layout, bA, bB = mod.bodies_for(str(ROOT / src), int(rva, 16))
            for leg, seeded in (("def", False), ("seed", True)):
                mod.SEEDED = seeded
                t, first = mod.check(layout, bA, bB, runs, seed=1, ignore=ign, rva=int(rva, 16))
                out[f"{name}_{leg}"] = tally_str(t)
                out[f"{name}_{leg}_first"] = first or ""
            mod.SEEDED = False
        new.SEEDED = False
        t, first = new.check_float(layout, bA, bB, FLOAT_RUNS, seed=1, ignore=ign, rva=int(rva, 16))
        out["float"] = tally_str(t)
        out["float_first"] = (first or "")[:300]
        out["float_status"] = "DIFFERS" if t["differs"] else ("SAME" if t["same"] else "INCONCLUSIVE")
    except BaseException as e:  # noqa: BLE001
        out["error"] = (str(e).splitlines()[0] if str(e) else type(e).__name__)[:200]
    out["rec_def"], out["rec_seed"] = rdef, rseed
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--only", default="")
    ap.add_argument("--out", default=str(pathlib.Path(__file__).with_name("rerun_admitted.tsv")))
    a = ap.parse_args()
    rows = []
    lines = (ROOT / "re/match/ADMITTED.tsv").read_text().splitlines()
    hdr = [ln for ln in lines if not ln.startswith("#")][0].split("\t")
    ix = {h: i for i, h in enumerate(hdr)}
    for ln in lines:
        if ln.startswith("#") or ln.startswith("rva\t"):
            continue
        f = ln.split("\t")
        if a.only and f[0] != a.only:
            continue
        rows.append((f[0], f[ix["source"]], f[ix["verdict"]], f[ix["xcheck_default"]], f[ix["xcheck_seeded"]]))
    cols = ["rva", "src", "runs", "ign", "rec_def", "rec_seed", "base_def", "new_def", "base_seed", "new_seed",
            "base_new_equal", "old_legs_match_record", "float", "float_status", "float_first", "error"]
    res = []
    with cf.ProcessPoolExecutor(a.jobs) as ex:
        futs = {ex.submit(work, r): r for r in rows}
        for i, fu in enumerate(cf.as_completed(futs), 1):
            o = fu.result()
            eq = all(o.get(f"base_{k}") == o.get(f"new_{k}") and o.get(f"base_{k}_first") == o.get(f"new_{k}_first")
                     for k in ("def", "seed"))
            o["base_new_equal"] = "yes" if eq and "error" not in o else "no"
            rm = all(recorded(o[f"rec_{k}"]) == recorded(o.get(f"new_{k}", "")) for k in ("def", "seed"))
            o["old_legs_match_record"] = "yes" if rm else "no"
            res.append(o)
            print(f"[{i}/{len(rows)}] {o['rva']} {'ERROR ' + o['error'] if 'error' in o else o['float_status']} "
                  f"base=new:{o['base_new_equal']} record:{o['old_legs_match_record']} def {o.get('new_def')} "
                  f"seed {o.get('new_seed')} float {o.get('float')}", flush=True)
    res.sort(key=lambda o: int(o["rva"], 16))
    txt = "\t".join(cols) + "\n" + "".join("\t".join(str(o.get(c, "")) for c in cols) + "\n" for o in res)
    pathlib.Path(a.out).write_text(txt)


if __name__ == "__main__":
    main()
