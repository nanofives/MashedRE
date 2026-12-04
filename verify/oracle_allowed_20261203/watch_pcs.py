"""HB-ORACLE-RWPAD-CLASS: per run, every pc that hit the watch (hits, records seen, the function it lies in from re/console/pc_funcs.csv,
first return addresses of the fuzzy backtrace inside the image). pcs outside MASHED.exe's image are listed as such.
    py -3.12 verify/oracle_allowed_20261203/watch_pcs.py <run_dir> [...]
"""
import bisect, collections, csv, json, sys
from pathlib import Path

WT = Path(__file__).resolve().parents[2]
F = sorted((int(r["entry"], 16), int(r["body_end"], 16), r["name"]) for r in csv.DictReader(open(WT / "re/console/pc_funcs.csv")))
K = [f[0] for f in F]


def fn(a):
    i = bisect.bisect_right(K, a) - 1
    return f"{F[i][2]}" if i >= 0 and F[i][0] <= a <= F[i][1] + 1 else ("outside-image" if not 0x00400000 <= a < 0x00ac0000 else "?")


for d in sys.argv[1:]:
    rows = [json.loads(l) for l in open(Path(d) / "watch.jsonl") if l.strip()]
    rows = [r for r in rows if r.get("kind") == "watch"]
    by = collections.OrderedDict()
    for r in rows:
        e = by.setdefault(r["pc"], {"hits": 0, "recs": set(), "bts": collections.Counter()})
        e["hits"] += r.get("cnt", 1)
        e["recs"].add(r.get("rec"))
        fz = [int(x, 16) for x in ((r.get("stack") or {}).get("fuzzy") or "").split("|") if x]
        e["bts"][" ".join([f"{a:#x}({fn(a)})" for a in fz if 0x00401000 <= a < 0x005d0000][:4])] += 1
    print(f"== {Path(d).name}: {len(rows)} watch records")
    for pc, e in by.items():
        rec = sorted(x for x in e["recs"] if x is not None)
        print(f"  pc {pc} [{fn(int(pc, 16))}] hits {e['hits']} records {rec[:1]}..{rec[-1:]} ({len(rec)} distinct)")
        for bt, c in e["bts"].most_common(2):
            print(f"      x{c} {bt}")
