# RACE-TICK-SRC-004C52F0: after the race anchor (arm c1, rlog_end), how many 0x004c52f0 calls come from 0x004c1480's
# call at 0x004c1498, and how many 0x00429290 callback calls run at all. Stored records stop at the 200000 capacity.
#   py -3.12 after_anchor.py <arm_dir>
import json, struct, sys
from collections import Counter
from pathlib import Path

A = Path(sys.argv[1])
meta = json.loads((A / "rlog_end.json").read_text())
names = meta["names"]
data = (A / "rlog_end.bin").read_bytes()
recs = [struct.unpack_from("<4I", data, i * 16) for i in range(len(data) // 16)]
a = meta["at_anchor"]
post = recs[a:]
print(f"rlog_end: n {meta['n']} stored {meta['stored']} at_warp {meta['at_warp']} at_anchor {a}; records after the anchor: {len(post)}")
print("calls per function after the anchor:", {names[k]: v for k, v in sorted(Counter(r[0] for r in post).items())})
k52, k1480 = names.index("0x004c52f0"), names.index("0x004c1480")
print("0x004c52f0 return addresses after the anchor:",
      ", ".join(f"0x{ra:08x} x{n}" for ra, n in Counter(r[1] for r in post if r[0] == k52).most_common(12)))
print("0x004c1480 return addresses after the anchor:",
      ", ".join(f"0x{ra:08x} x{n}" for ra, n in Counter(r[1] for r in post if r[0] == k1480).most_common(12)))
