"""RACE-TICK-SRC-00454A20 patch-window check (RULE 26 census prep): from a Ghidra reference_to dump over the target range,
list every reference whose destination lies inside the first 5 bytes of a counted target (t+1 .. t+4), which a 5-byte counter
patch would break. Also reports whether the dump hit its limit.
    py -3.12 patchwin_check.py <refs.json> <targets.txt> <sizes.txt>"""
import json, sys
d = json.load(open(sys.argv[1]))
targets = [int(l.split()[0], 16) for l in open(sys.argv[2]) if l.strip()]
bad = []
for it in d["items"]:
    to = int(it["to"], 16)
    for t in targets:
        if t < to < t + 5:
            bad.append((t, it["from"], it["to"], it["reference_type"]))
print(f"refs read {len(d['items'])} (count {d.get('count')}), targets {len(targets)}, refs into a patch window {len(bad)}")
for b in bad:
    print("  target 0x%08x from %s to %s %s" % b)
