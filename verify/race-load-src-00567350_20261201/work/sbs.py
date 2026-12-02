import sys, subprocess
S = sys.argv[1]; src = sys.argv[2]; lo = int(sys.argv[3]); hi = int(sys.argv[4])
o = [l[10:].rstrip() for l in open(S + "/orig.txt")]
m = subprocess.run([sys.executable, S + "/mine.py", src, "mine"], capture_output=True, text=True).stdout.splitlines()
print(m[0]); m = [x.strip() for x in m[1:]]
for i in range(lo, min(hi, max(len(o), len(m)))):
    a = o[i] if i < len(o) else ""; b = m[i] if i < len(m) else ""
    print(f"{' ' if a.strip()==b else '!'}{i:3d} {a:38s}| {b}")
