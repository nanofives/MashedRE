# run76.py <carve-file> <total-file> [tc] : fill tmpl.c, write cand, score with match.py, print first line
import sys, subprocess, pathlib
SP = pathlib.Path(__file__).parent
WT = pathlib.Path(r"C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\RACE-LOAD-SRC-005676F0")
tmpl = (SP / sys.argv[3] if len(sys.argv) > 3 and sys.argv[3].endswith(".c") else SP / "tmpl.c").read_text()
carve = (SP / sys.argv[1]).read_text().strip()
total = (SP / sys.argv[2]).read_text().strip()
import os
tc = os.environ.get("TC", "ddk")
fl = os.environ.get("FL", "/O2 /Ob1 /G5")
body = tmpl.replace("@CARVE@", carve).replace("@TOTAL@", total)
out = SP / "cand" / "005676f0_ddk.c"
out.parent.mkdir(exist_ok=True)
out.write_text(f"// TOOLCHAIN {tc}\n// FLAGS: {fl}\n" + (SP / "preamble.txt").read_text() + body)
r = subprocess.run([sys.executable, str(WT / "re/tools/match/match.py"), str(out)], capture_output=True, text=True, cwd=WT)
txt = r.stdout + r.stderr
(SP / "last_ddk.txt").write_text(txt)
print(f"{sys.argv[1]} {sys.argv[2]}: " + txt.splitlines()[0] if txt else "no output")
