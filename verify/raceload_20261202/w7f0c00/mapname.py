# Name exe addresses from an MSVC .map (the function whose Rva+Base is the largest at or below the address).
# py -3.12 mapname.py MAP 0xADDR [0xADDR ...]
import bisect, re, sys
rows = []
for line in open(sys.argv[1], errors="replace"):
    m = re.match(r"\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(f\s+)?(\S+)", line)
    if m:
        rows.append((int(m.group(2), 16), m.group(1), m.group(4)))
rows.sort(); keys = [r[0] for r in rows]
for a in sys.argv[2:]:
    v = int(a, 16); i = bisect.bisect_right(keys, v) - 1
    print(f"{v:#010x}  {rows[i][1]} +{v - rows[i][0]:#x}  ({rows[i][2]})")
