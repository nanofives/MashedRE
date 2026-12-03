"""RACE-BIND-62 end-of-run (a): the census target list for the clean object build of 7320290be, in the form of
verify/raceload_20261203/placeholders/targets.tsv @ 51a165d0e.
    py -3.12 verify/raceload_20261203/endrun/targets_ext.py <targets.py output> <mashed_re_ddk.map> <out.tsv>
targets.py writes the `#define FUN_<rva>` / stand-in / stop rows (kinds stop .. wrapper). The committed tool has no step for
the 271 map-scan rows of the 5808ab292 list (kinds mapscan / mapscan2; RESULT_PLACEHOLDERS-RFWA-62.md:23-26: "every map symbol
named Hand / StandIn / Piece / PizFs / Stop / AInit / Missing / Stub / Shim / Fake / Dummy"). This adds them back from the new
map: (1) every old mapscan / mapscan2 target name the new map still holds, with its old kind; (2) every new-map symbol whose name
matches that word list and is not listed yet (kind mapscan). map_addr is re-read from the new map for every row."""
import re, sys
from pathlib import Path

base, mp, outp = sys.argv[1:4]
OLD = Path(__file__).resolve().parents[1] / "placeholders" / "targets.tsv"
rx = re.compile(r"^\s*[0-9a-fA-F]{4}:[0-9a-fA-F]{8}\s+(\S+)\s+([0-9a-fA-F]{8})\s")
addr = {}
for line in open(mp, encoding="latin-1"):
    m = rx.match(line)
    if m and line.lstrip().startswith("0001:"):   # code section only; names keyed as census_exe.py keys them (census_exe.py:34)
        nm = m.group(1)
        key = nm[1:].split("@")[0] if nm.startswith("?") else nm.lstrip("_").split("@")[0]
        addr.setdefault(key, int(m.group(2), 16))
rows = [l.split("\t") for l in Path(base).read_text(encoding="utf-8").splitlines()]
head, rows = rows[0], rows[1:]
have = {r[1] for r in rows}
old_scan = [l.split("\t") for l in OLD.read_text(encoding="utf-8").splitlines()[1:]]
n1 = n2 = 0
for r in old_scan:
    if r[2] in ("mapscan", "mapscan2") and r[1] not in have and r[1] in addr:
        rows.append([r[0], r[1], r[2], r[3], r[4], "0x%08x" % addr[r[1]]]); have.add(r[1]); n1 += 1
words = re.compile(r"Hand|StandIn|Piece|PizFs|Stop|AInit|Missing|Stub|Shim|Fake|Dummy")
for s in sorted(addr):
    if s not in have and words.search(s) and not s.startswith(("_Es_AutoReg", "_C@")):
        rows.append(["-", s, "mapscan", "-", "-", "0x%08x" % addr[s]]); have.add(s); n2 += 1
Path(outp).write_text("\t".join(head) + "\n" + "".join("\t".join(r) + "\n" for r in rows), encoding="utf-8")
print(f"{len(rows)} rows: base {len(rows) - n1 - n2}, old map-scan names kept {n1}, new map-scan names {n2}")
