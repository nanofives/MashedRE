"""REF-REFRESH-ON-NEW-BOARD: re/frida/prov_compare.py RUN REF_A REF_B for a list of triples, from a given checkout of the tool
(ORACLE-ALLOWED-SET-62's version, not merged yet: a `git archive <sha> re/frida re/orchestrator/mashed_launch_guard.py
re/orchestrator/mashed_lock.py` copy). Writes one TSV row per triple with the verdict line and the next line.
    py -3.12 verify/refrefresh_20261203/prov_triples.py <tool_root> <tool_sha> <out.tsv> name=dir [...] -- run:refa:refb [...]"""
import subprocess, sys
from pathlib import Path

tool, sha, out = Path(sys.argv[1]), sys.argv[2], Path(sys.argv[3])
a = sys.argv[4:]
i = a.index("--")
runs = dict(x.split("=", 1) for x in a[:i])
rows = [["run", "ref_a", "ref_b", "prov_compare_sha", "verdict", "detail"]]
for t in a[i + 1:]:
    r, ra, rb = t.split(":")
    p = subprocess.run(["py", "-3.12", "re/frida/prov_compare.py", runs[r], runs[ra], runs[rb]], cwd=tool,
                       capture_output=True, text=True)
    lines = [l for l in (p.stdout + p.stderr).splitlines() if l.strip()]
    v = next((l for l in lines if "IDENTICAL-FOR-N" in l or "DIVERGED" in l), lines[-1] if lines else "no output")
    k = lines.index(v) if v in lines else -1
    det = " | ".join(lines[k + 1:k + 4]) if k >= 0 else ""
    rows.append([r, ra, rb, sha, v.split(": ", 1)[-1], det[:600]])
    print(r, ra, rb, "->", v.split(": ", 1)[-1])
out.write_text("\n".join("\t".join(x) for x in rows) + "\n", encoding="utf-8")
