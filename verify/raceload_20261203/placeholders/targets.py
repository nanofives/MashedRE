"""PLACEHOLDERS-RFWA-62: candidate placeholder targets of the top-down exe path.
    py -3.12 verify/raceload_20261203/placeholders/targets.py <mashed_re_ddk.map> <out.tsv>
Reads every `#define FUN_<rva> <target>` in mashedmod/src/mashed_re/Match/PortTop_*.cpp (the binding sites of the top-down
TUs: the TU's file names its caller rva) and every function defined in the stand-in / stop / pieces files, classes the target
by its name, and resolves it to an address in the object build's map. Output columns: rva, target, kind, caller_tu, site
(file:line), map_addr. kind: standin / count / hand / librw / stop / selector / wrapper. Matched / admitted / provisional
bodies (anything else) are not listed."""
import re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
M = ROOT / "mashedmod/src/mashed_re/Match"
mp, outp = sys.argv[1], sys.argv[2]

sym = {}
rx = re.compile(r"^\s*[0-9a-fA-F]{4}:[0-9a-fA-F]{8}\s+(\S+)\s+([0-9a-fA-F]{8})\s")
for line in open(mp, encoding="latin-1"):
    m = rx.match(line)
    if m:
        nm = m.group(1)
        key = nm[1:].split("@")[0] if nm.startswith("?") else nm.lstrip("_").split("@")[0]   # C++ mangled ?Name@@... or _Name@n
        sym.setdefault(key, int(m.group(2), 16))


def kind(t):
    if re.search(r"Stop", t):
        return "stop"
    if t.startswith(("PortTop_StandInRL_", "PortTop_StandIn05_")):
        return "count"
    if "StandIn" in t:
        return "standin"
    if t.startswith(("PortTop_Piece_", "HandTop_", "PortTop_PizFs_", "PortTop_HandInit", "PortTop_Hand")):
        return "hand"
    if t.startswith("MashedRw_"):
        return "librw"
    if t.startswith(("PortTop_Sel", "PortTop_RaceFrame_", "PortTop_RenderFrame_", "PortTop_AudioInit_")) or "_Call" in t:
        return "selector"
    if t.startswith("PortTop_RL_"):
        return "wrapper"
    return None


rows = {}
dre = re.compile(r"^\s*#define\s+FUN_([0-9a-fA-F]{8})\s+([A-Za-z_][A-Za-z0-9_]*)")
for f in sorted(M.glob("PortTop_*.cpp")):
    cm = re.match(r"PortTop_([0-9a-fA-F]{8})", f.stem)
    caller = "0x" + cm.group(1).lower() if cm else f.stem
    for i, ln in enumerate(f.read_text(encoding="utf-8", errors="replace").splitlines(), 1):
        m = dre.match(ln)
        if not m:
            continue
        rva, t = "0x" + m.group(1).lower(), m.group(2)
        k = kind(t)
        if not k:
            continue
        key = (rva, t)
        r = rows.setdefault(key, {"rva": rva, "target": t, "kind": k, "callers": set(), "sites": []})
        r["callers"].add(caller)
        r["sites"].append(f"{f.relative_to(ROOT).as_posix()}:{i}")
# functions defined in the stand-in / stop files with an rva suffix and no #define site (reached through other selectors)
fre = re.compile(r"\b(PortTop_[A-Za-z0-9]*(?:StandIn|Stop)[A-Za-z0-9]*_([0-9a-fA-F]{8}))\s*\(")
for f in sorted(M.glob("PortTop_*.cpp")):
    if not re.search(r"StandIn|Stops|Pieces", f.stem):
        continue
    for i, ln in enumerate(f.read_text(encoding="utf-8", errors="replace").splitlines(), 1):
        for m in fre.finditer(ln):
            t, rv = m.group(1), "0x" + m.group(2).lower()
            if ln.lstrip().startswith(("//", "#define")) or (rv, t) in rows:
                continue
            if re.match(r"^\s*(extern\s+\"C\"\s+)?(static\s+)?(void|int|unsigned|float|double|char|short|long|bool|undefined\w*)\b[^;]*\)\s*\{", ln) or ln.rstrip().endswith("{"):
                rows[(rv, t)] = {"rva": rv, "target": t, "kind": kind(t) or "standin", "callers": set(), "sites": [f"{f.relative_to(ROOT).as_posix()}:{i}"]}
with open(outp, "w", encoding="utf-8") as o:
    o.write("rva\ttarget\tkind\tcaller_tu\tsite\tmap_addr\n")
    for r in sorted(rows.values(), key=lambda r: (r["rva"], r["target"])):
        a = sym.get(r["target"])
        o.write(f"{r['rva']}\t{r['target']}\t{r['kind']}\t{','.join(sorted(r['callers'])) or '-'}\t{';'.join(r['sites'][:4])}\t{('0x%08x' % a) if a else '-'}\n")
n = len(rows)
print(f"{n} targets, {sum(1 for r in rows.values() if sym.get(r['target']))} in the map")
from collections import Counter
print(Counter(r["kind"] for r in rows.values()))
