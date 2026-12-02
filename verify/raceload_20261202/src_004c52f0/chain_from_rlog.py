# RACE-TICK-SRC-004C52F0 FIRST STEP: read the ordered call log of arm c1 (cb_chain_census.py, detorig --prov-rlog) and
# test, call by call in the warp -> race anchor window, whether every 0x004c52f0 call sits under 0x00429290.
# Record = u32 x4: rlog index (position in CHAIN), return address, thread id, first stack argument.
# A call of CHAIN[k] (k > 0) is "under its parent" when its return address lies inside CHAIN[k-1]'s body (Ghidra bodies,
# Mashed_pool11) and the previous logged record is that parent's call on the same thread.
#   py -3.12 chain_from_rlog.py <arm_dir>
import json, struct, sys
from collections import Counter
from pathlib import Path

A = Path(sys.argv[1])
meta = json.loads((A / "rlog_anchor.json").read_text())
names = meta["names"]
data = (A / "rlog_anchor.bin").read_bytes()
recs = [struct.unpack_from("<4I", data, i * 16) for i in range(len(data) // 16)]
w0, w1 = meta["at_warp"], meta["at_anchor"]
BODY = {  # Ghidra function bodies (start, end inclusive), Mashed_pool11 read-only
    "0x00429290": (0x00429290, 0x004292b7), "0x00429240": (0x00429240, 0x00429272), "0x00428d30": (0x00428d30, 0x0042923b),
    "0x00401ee0": (0x00401ee0, 0x00401f07), "0x00401da0": (0x00401da0, 0x00401ed4), "0x004c1480": (0x004c1480, 0x004c1511),
    "0x004c52f0": (0x004c52f0, 0x004c5469)}
win = recs[w0:w1]
print(f"arm {A}: rlog names {names}")
print(f"window records [{w0}, {w1}) = {len(win)}; total stored {len(recs)}")
print("calls per function in the window:", {names[k]: v for k, v in sorted(Counter(r[0] for r in win).items())})
print("threads in the window:", dict(Counter(r[2] for r in win)))
print("return addresses per function in the window:")
for k in range(len(names)):
    c = Counter(r[1] for r in win if r[0] == k)
    print(f"  {names[k]}: " + ", ".join(f"0x{ra:08x} x{n}" for ra, n in sorted(c.items())))
# chain test: every 0x004c52f0 call, walk back through the immediately preceding records on the same thread
k52 = names.index("0x004c52f0")
ok = bad = 0
pattern = Counter()
for i, r in enumerate(win):
    if r[0] != k52:
        continue
    chain = [r]
    j = i
    good = True
    for k in range(k52, 0, -1):
        cur = chain[-1]
        lo, hi = BODY[names[k - 1]]
        if not (lo <= cur[1] <= hi):
            good = False
            break
        # nearest earlier record of the parent function on the same thread
        j -= 1
        while j >= 0 and not (win[j][0] == k - 1 and win[j][2] == cur[2]):
            j -= 1
        if j < 0:
            good = False
            break
        chain.append(win[j])
    pattern[tuple(f"{names[c[0]]}<-0x{c[1]:08x}" for c in chain)] += 1
    ok += good
    bad += (not good)
print(f"0x004c52f0 calls in the window: {ok + bad}; full chain up to 0x00429290 with every return address inside its parent: {ok}; not: {bad}")
for p, n in pattern.most_common():
    print(f"  x{n}: " + " | ".join(p))
# strict order check: the window as a sequence of 7-record groups in CHAIN order
seq = [r[0] for r in win]
groups = len(seq) // len(names)
strict = all(seq[g * len(names):(g + 1) * len(names)] == list(range(len(names))) for g in range(groups)) and len(seq) % len(names) == 0
print(f"window is {groups} consecutive groups 0x00429290,0x00429240,...,0x004c52f0 in order with nothing between: {strict}")
# outside the window: 0x004c52f0 calls before the warp (expected 0 by census aa1257f50)
print("0x004c52f0 calls before the warp:", sum(1 for r in recs[:w0] if r[0] == k52))
