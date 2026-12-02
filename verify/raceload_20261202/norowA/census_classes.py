# RACE-TICK-SRC-NOROW-A: rule-26 classes from one census arm's prov.json (stage end; counts are cumulative).
# Class M = called before the warp only, L = called in the load (warp -> race anchor), B = first called after the anchor,
# C = 0 calls in the arm. Prints a TSV.
#   py -3.12 census_classes.py D:/MashedWT/RACE-TICK-SRC-NOROW-A_data/census/n1 > census_n1_classes.tsv
import json, sys
from pathlib import Path

d = Path(sys.argv[1])
rows = json.loads((d / "prov.json").read_text())["rows"]
meta = json.loads((d / "meta.json").read_text()) if (d / "meta.json").exists() else {}
print(f"# census arm {d.name} ({d.as_posix()}); classes M before warp only, L load (warp -> anchor), B after the anchor only, C 0 calls")
print("rva\tcalls_boot\tcalls_before_warp\tcalls_to_anchor\tcalls_total\tclass")
for r in rows:
    bw, ta, tot = r["calls_before_warp"], r["calls_to_anchor"], r["calls_total"]
    if tot == 0:
        c = "C"
    elif ta > bw:
        c = "L"
    elif ta == tot and bw > 0:
        c = "M"
    else:
        c = "B"
    print(f'{r["rva"]}\t{r["calls_boot"]}\t{bw}\t{ta}\t{tot}\t{c}')
