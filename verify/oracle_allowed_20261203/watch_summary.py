"""HB-ORACLE-RWPAD-CLASS: per watched address, per pc: hit count, ticks seen, mode, first backtrace, first stack words.
    py -3.12 verify/oracle_allowed_20261203/watch_summary.py <run_dir> [...]
"""
import collections, json, sys
from pathlib import Path

for d in sys.argv[1:]:
    rows = [json.loads(l) for l in open(Path(d) / "watch.jsonl") if l.strip()]
    rows = [r for r in rows if r.get("kind") == "watch"]
    by = collections.OrderedDict()
    for r in rows:
        k = (r.get("n"), r["pc"])
        e = by.setdefault(k, {"hits": 0, "ticks": set(), "first": r})
        e["hits"] += r.get("cnt", 1)
        e["ticks"].add(r.get("tick"))
    print(f"== {Path(d).name}: {len(rows)} records")
    for (n, pc), e in by.items():
        f = e["first"]
        st = f.get("stack") or {}
        t = sorted(x for x in e["ticks"] if x is not None)
        print(f"  watch#{n} pc {pc} hits {e['hits']} ticks {t[:3]}..{t[-1:]} ({len(t)}) mode {f.get('mode')} addr {f.get('addr', f.get('va', '?'))}"
              f"\n     bt {f.get('bt')} | esp {st.get('esp')} ebp {st.get('ebp')} fuzzy {str(st.get('fuzzy'))[:120]} words {st.get('words', [])[:8]}")
