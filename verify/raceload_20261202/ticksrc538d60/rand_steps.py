"""Number of MSVC rand() LCG steps (state = state * 0x343fd + 0x269ec3, the libcmt rand.obj form at 0x005c22a3) from a start
holdrand to a target holdrand. RACE-TICK-SRC-00538D60: _rand calls by the race anchor from the anchor pin's "holdrand before".
    py -3.12 rand_steps.py <start hex> <target hex> [max]"""
import sys
s, t = int(sys.argv[1], 16), int(sys.argv[2], 16)
mx = int(sys.argv[3]) if len(sys.argv) > 3 else 1000000
for n in range(mx + 1):
    if s == t:
        print(n)
        break
    s = (s * 0x343fd + 0x269ec3) & 0xFFFFFFFF
else:
    print("not reached")
