"""REPLAY-SIMRETURN-COMPARE-62 (copy of bind62/clean_build.py, data folders renamed; run 62, rule 45): clean object build of a commit from a git archive (the way publish.sh builds), outside
the row worktree, so the scored arm never runs an incremental build.
    py -3.12 verify/raceload_20261203/bind62/clean_build.py <commit>
Archives the paths the build and ddkobj.py read (mashedmod, re, scripts, the verify folders below) into
D:/MashedWT/REPLAY-SIMRETURN-COMPARE-62_clean/<sha>, a fresh folder, then runs mashedmod\\build.bat there with MASHED_DDKOBJ=1,
MASHED_NO_DEPLOY=1 and MASHED_MATCH_MAIN = the main checkout (read-only: tools\\vc7ddk and original\\MASHED.exe.unpatched,
match.py's own rule for a tree outside .worktrees\\). Copies the object exe to D:/MashedWT/REPLAY-SIMRETURN-COMPARE-62_data/exes/
ddk_clean_<sha>.exe and prints its sha256, the section sizes, the ddkobj summary line and rva-lint."""
import hashlib, io, os, pathlib, shutil, subprocess, sys, tarfile
import pefile

sha = subprocess.check_output(["git", "rev-parse", "--short=9", sys.argv[1]], text=True).strip()
MAIN = pathlib.Path(r"C:\Users\maria\Desktop\Proyectos\Mashed")
dst = pathlib.Path("D:/MashedWT/REPLAY-SIMRETURN-COMPARE-62_clean") / sha
if dst.exists():
    sys.exit(f"{dst} exists: a clean build needs a fresh folder")
paths = ["mashedmod", "re", "scripts", "verify/porttop_20261108", "verify/matchpilot_20261030", "verify/portorigtop_20261109",
         "verify/rwccorerun_20261111", "verify/portstate_20261108", "verify/luavendor_20261121"]
paths = [p for p in paths if subprocess.run(["git", "cat-file", "-e", f"{sha}:{p}"]).returncode == 0]
dst.mkdir(parents=True)
tar = subprocess.check_output(["git", "archive", "--format=tar", sha] + paths)
tarfile.open(fileobj=io.BytesIO(tar)).extractall(dst, filter="tar")
env = dict(os.environ, MASHED_DDKOBJ="1", MASHED_NO_DEPLOY="1", MASHED_MATCH_MAIN=str(MAIN), MASHED_VC7DDK=str(MAIN / "tools" / "vc7ddk"))
log = pathlib.Path("D:/MashedWT/REPLAY-SIMRETURN-COMPARE-62_data/builds") / f"clean_{sha}.log"
with open(log, "wb") as f:
    rc = subprocess.run(["cmd", "/c", r"mashedmod\build.bat"], cwd=dst, env=env, stdout=f, stderr=subprocess.STDOUT).returncode
text = log.read_text(errors="replace")
exe = dst / "mashedmod/build/ddkobj/mashed_re_ddk.exe"
print(f"commit {sha}  build rc {rc}  log {log}")
for l in text.splitlines():
    if "[ddkobj summary]" in l:
        print(l[:120] + " ... " + l[l.find("not-in-map"):])
    if "[rva-lint] OK" in l or "NEW=" in l or " error " in l:
        print(l[:200])
if not exe.exists():
    sys.exit("no object exe")
out = pathlib.Path("D:/MashedWT/REPLAY-SIMRETURN-COMPARE-62_data/exes") / f"ddk_clean_{sha}.exe"
shutil.copyfile(exe, out)
print(f"{out}  sha256 {hashlib.sha256(out.read_bytes()).hexdigest()}  clean build (git archive of {sha} into {dst})")
for s in pefile.PE(str(out)).sections:
    print(f"  {s.Name.rstrip(chr(0).encode()).decode():8s} va 0x{s.VirtualAddress:08x} vsize 0x{s.Misc_VirtualSize:08x} raw 0x{s.SizeOfRawData:08x}")
vs = dst / "mashedmod/build/mashed_re.exe"
if vs.exists():
    print(f"VS2022 exe {vs}  sha256 {hashlib.sha256(vs.read_bytes()).hexdigest()}")
