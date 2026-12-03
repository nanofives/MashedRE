"""RACE-TICK-STACK-63: add the CRT routes to the placeholder census target list.
    py -3.12 verify/racetick_20261203/stack63/targets_crt.py <targets_ext tsv> <mashed_re_ddk.map> <out.tsv>
Input: the output of verify/raceload_20261203/endrun/targets_ext.py (targets.py rows + map-scan rows). Adds every code-section
map symbol named MashedCrt_<name>_<rva> or PortTop_Crt_<rva> that is not listed yet (kind crt), with the first source line that
defines it (mashedmod/src/mashed_re/Match/*.cpp). census_exe.py then attaches a counter to each. build_table.py lists only the
ones in its ROWS (the hand stand-ins printf 0x004a2cbd and acos 0x004a3384); the census json carries the counts of the rest."""
import re, sys
from pathlib import Path

W = Path(__file__).resolve().parents[3]
base, mp, outp = sys.argv[1:4]
rx = re.compile(r"^\s*[0-9a-fA-F]{4}:[0-9a-fA-F]{8}\s+(\S+)\s+([0-9a-fA-F]{8})\s")
addr = {}
for line in open(mp, encoding="latin-1"):
    m = rx.match(line)
    if m and line.lstrip().startswith("0001:"):   # code section; key as census_exe.py:34
        nm = m.group(1)
        key = nm[1:].split("@")[0] if nm.startswith("?") else nm.lstrip("_").split("@")[0]
        addr.setdefault(key, int(m.group(2), 16))
lines = Path(base).read_text(encoding="utf-8").splitlines()
head, rows = lines[0], [l.split("\t") for l in lines[1:]]
have = {r[1] for r in rows}
sites = {}
for f in sorted((W / "mashedmod/src/mashed_re/Match").glob("*.cpp")):
    for i, ln in enumerate(f.read_text(encoding="utf-8", errors="replace").splitlines(), 1):
        m = re.search(r"\b((?:MashedCrt_[A-Za-z0-9]+|PortTop_Crt)_[0-9a-f]{8})\s*\(", ln)
        if m and not ln.lstrip().startswith(("//", "#")) and not ln.rstrip().endswith(";"):
            sites.setdefault(m.group(1), f"{f.relative_to(W).as_posix()}:{i}")
n = 0
for s in sorted(addr):
    m = re.match(r"(?:MashedCrt_[A-Za-z0-9]+|PortTop_Crt)_([0-9a-f]{8})$", s)
    if m and s not in have:
        rows.append(["0x" + m.group(1), s, "crt", "-", sites.get(s, "-"), "0x%08x" % addr[s]]); have.add(s); n += 1
Path(outp).write_text(head + "\n" + "".join("\t".join(r) + "\n" for r in rows), encoding="utf-8")
print(f"{len(rows)} rows, crt routes added {n}")
