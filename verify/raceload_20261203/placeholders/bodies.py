"""PLACEHOLDERS-RFWA-62: the source body of each target a census json says was entered (one line per target).
    py -3.12 verify/raceload_20261203/placeholders/bodies.py <census.json> <out.tsv> [kind-filter]
Finds the definition `<target>(...) {` under mashedmod/src/mashed_re, joins the body up to its closing brace (max 40 lines)
and writes target, calls, file:line, body (whitespace squeezed)."""
import json, re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
d = json.loads(Path(sys.argv[1]).read_text())
srcs = {p: p.read_text(encoding="utf-8", errors="replace").splitlines() for p in (ROOT / "mashedmod/src/mashed_re").rglob("*.cpp")}
out = ["target\tcalls\tsite\tbody"]
for r in d["rows"]:
    if not r["calls"]:
        continue
    t = r["target"]
    rx = re.compile(r"\b" + re.escape(t) + r"\s*\([^;]*$")
    hit = None
    for p, L in srcs.items():
        for i, ln in enumerate(L):
            if rx.search(ln) and not ln.lstrip().startswith(("//", "#define", "extern")) and "=" not in ln.split(t)[0]:
                # definition: an opening brace on this line or the next two
                if "{" in ln or any("{" in L[j] for j in range(i + 1, min(i + 3, len(L)))):
                    hit = (p, i)
                    break
        if hit:
            break
    if not hit:
        out.append(f"{t}\t{r['calls']}\tnot found\t")
        continue
    p, i = hit
    depth, body = 0, []
    for j in range(i, min(i + 40, len(L := srcs[p]))):
        body.append(L[j].split("//")[0].strip())
        depth += L[j].count("{") - L[j].count("}")
        if depth <= 0 and "{" in "".join(body):
            break
    out.append(f"{t}\t{r['calls']}\t{p.relative_to(ROOT).as_posix()}:{i + 1}\t{' '.join(x for x in body if x)[:600]}")
Path(sys.argv[2]).write_text("\n".join(out) + "\n", encoding="utf-8")
print(len(out) - 1, "bodies")
