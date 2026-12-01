"""EQUIV-CHKSTK-EVENT-EQ: run equiv.check_source on every ADMITTED.tsv body with one equiv module (argv[2]),
write rva<TAB>verdict<TAB>kind/classes<TAB>detail to argv[3]. argv[1] = worktree root."""
import importlib
import pathlib
import sys
import traceback

root = pathlib.Path(sys.argv[1])
sys.path.insert(0, str(root / "re" / "tools" / "match"))
eq = importlib.import_module(sys.argv[2])
out = open(sys.argv[3], "w", encoding="utf-8")
rows = [l.split("\t") for l in (root / "re" / "match" / "ADMITTED.tsv").read_text().splitlines()
        if l and not l.startswith("#") and not l.startswith("rva\t")]
srcs = sys.argv[4:] if len(sys.argv) > 4 else None
items = [(int(r[0], 16), r[2], r[6]) for r in rows]
if srcs:
    items = [(int(a, 16), s, "-") for a, s in (x.split("=", 1) for x in srcs)]
for i, (rva, src, adm) in enumerate(items, 1):
    try:
        rs = eq.check_source(root / src, {rva})
        r = rs[0] if rs else {"verdict": "NO-RESULT"}
    except Exception as e:  # noqa: BLE001
        r = {"verdict": "ERROR", "detail": f"{type(e).__name__}: {e}"}
        traceback.print_exc()
    tag = r.get("kind") if r["verdict"] == "NOT-PROVEN" else ",".join(r.get("classes", []))
    if r["verdict"] == "EQUIV-IF-CALLERS-IGNORE":
        tag += " regs=" + ",".join(sorted(r.get("regs", [])))
    det = str(r.get("detail", ""))[:200].replace("\t", " ").replace("\n", " ")
    out.write(f"0x{rva:08x}\t{src}\t{adm}\t{r['verdict']}\t{tag}\t{det}\n")
    out.flush()
    print(f"[{i}/{len(items)}] 0x{rva:08x} {r['verdict']} {tag}", flush=True)
