# sweep_decl.py N seed: random declaration orders of the size locals (tmpl.c), struct total as best0, score each
import os, random, subprocess, sys, pathlib
SP = pathlib.Path(__file__).parent
sys.path.insert(0, str(SP))
os.environ["USEEXPR"] = "1"
os.environ["MSYS_NO_PATHCONV"] = "1"
import gen_s2
B = ['sz5x4', 'sz5x4', 'sz6x32', 'sz7x64', 'sz7x4', 'sz6x48', 'sz6x32', 'sz5x64'] + ['sz5x4'] * 12 + \
    ['sz3', 'sz7x8', 'sz7x4'] + ['sz8x4'] * 4 + ['sz6x48']
t = (SP / "tmpl.c").read_text()
i = t.index("  int third"); j = t.index("  int total, off;")
lines = t[i:j].splitlines(True)
d = {l.split("=")[0].split()[-1]: l for l in lines}
names = list(d)
N = int(sys.argv[1]); random.seed(int(sys.argv[2]))
best = (0, None)
for k in range(N):
    order = names[:] if k == 0 else random.sample(names, len(names))
    # third must precede sz3
    if order.index("third") > order.index("sz3"):
        a, b = order.index("third"), order.index("sz3"); order[a], order[b] = order[b], order[a]
    (SP / "tmplD.c").write_text(t[:i] + "".join(d[x] for x in order) + t[j:])
    os.environ["TMPL"] = "tmplD.c"
    gen_s2.make("sd", B, " + szq + szq + sz8x4 + sz8x4", "")
    r = subprocess.run([sys.executable, str(SP / "run76.py"), "carve_D.txt", "total_fwd.txt", "sd.c"], capture_output=True, text=True)
    s = r.stdout.strip().split("_FUN_005676f0: ")[-1]
    pct = float(s.split("%")[0])
    if pct > best[0]:
        best = (pct, order)
        (SP / "tmplD_best.c").write_text((SP / "tmplD.c").read_text())
        print(k, s, order, flush=True)
print("BEST", best)
