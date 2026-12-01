import sys, pathlib, difflib, io, contextlib
sys.path.insert(0, r"C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\RACE-LOAD-SRC-00567350\re\tools\match")
import match
src = pathlib.Path(sys.argv[1])
mode = sys.argv[2] if len(sys.argv) > 2 else "mine"
tc = sys.argv[3] if len(sys.argv) > 3 else None
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    res = match.compare(src, "", False, None, quiet=True, toolchain=tc)
r = res[0] if isinstance(res, list) else res
print(f"{100*res[0]["acc"]:.1f}% regs {100*res[0]["regs"]:.1f} ops {100*res[0]["ops"]:.1f} {len(res[0]["a"])}/{len(res[0]["b"])}")
a, b = r["a"], r["b"]
if mode == "mine":
    for x in a:
        print(x[0])
else:
    for l in difflib.unified_diff(b, a, "orig", "mine", n=2, lineterm=""):
        print(l)
