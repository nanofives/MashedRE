"""Scratch: move the two direct copies (0x58, 0x5f) to every position in the zero-store block; print the best scores."""
import os, subprocess
D = "D:/MashedWT/RACE-TICK-SRC-005B1260_data"
WT = "D:/MashedWT/RACE-TICK-SRC-005B1260"
s = open(f"{WT}/re/match/s27/005b1260.c").read()
blk = s[s.index("  param_1[0x55] = 0;\n"):s.index("  if (*param_2 == 0) {")]
lines = [l for l in blk.splitlines(keepends=True) if l.strip()]
a = "  param_1[0x58] = param_2[10];\n"
b = "  param_1[0x5f] = param_2[0xc];\n"
zeros = [l for l in lines if l not in (a, b)]
env = dict(os.environ, MASHED_MATCH_MAIN="C:/Users/maria/Desktop/Proyectos/Mashed")
res = []
for i in range(len(zeros) + 1):
    for j in range(len(zeros) + 2):
        z = zeros[:i] + [a] + zeros[i:]
        z = z[:j] + [b] + z[j:]
        src = s.replace(blk, "".join(z) + "\n")
        p = f"{D}/sp.c"
        open(p, "w").write(src)
        r = subprocess.run(["py", "-3.12", f"{WT}/re/tools/match/match.py", p], capture_output=True, text=True, env=env, cwd=WT)
        sc = r.stdout.split(": ")[1].split("%")[0] if ": " in r.stdout else "0"
        res.append((float(sc), i, j))
        if float(sc) >= 85.5:
            open(f"{D}/best_{sc}_{i}_{j}.c", "w").write(src)
res.sort(reverse=True)
print(res[:8])
