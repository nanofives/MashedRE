"""LUA-ERR-STDERR-IOB: the build half of scripts/lan_release/publish.sh (lines 40-63) for a committed ref, into a scratch
folder, with no stage and no deploy (publish.sh has no dry mode; deploying is shipping).
    py -3.12 publish_dry_build.py <ref> <build dir>"""
import os, pathlib, shutil, subprocess, sys
ref, build = sys.argv[1], pathlib.Path(sys.argv[2])
MAIN = pathlib.Path(r"C:\Users\maria\Desktop\Proyectos\Mashed")
here = pathlib.Path(__file__).resolve().parents[2]
paths = subprocess.run(["git", "show", f"{ref}:scripts/lan_release/archive_paths.txt"], cwd=here, capture_output=True,
                       text=True).stdout
paths = " ".join(l.split("#", 1)[0].strip() for l in paths.splitlines()).split() or \
    "mashedmod scripts re/tools/dual_copy_allowlist.txt re/match".split()
print("[+] archive paths:", " ".join(paths), flush=True)
if build.exists():
    shutil.rmtree(build)
build.mkdir(parents=True)
tar = build / "src.tar"
subprocess.run(["git", "archive", "-o", str(tar), ref] + paths, cwd=here, check=True)
subprocess.run(["tar", "-xf", tar.name], cwd=build, check=True)
tar.unlink()
for need in ("tools/vc7ddk/lib/wxp/i386/libcmt.lib", "original/MASHED.exe.unpatched"):
    assert (MAIN / need).is_file(), need
env = dict(os.environ, MASHED_MATCH_MAIN=str(MAIN), MASHED_NO_DEPLOY="1", MASHED_LOCK_WAIT="off")
env.pop("MASHED_DDKOBJ", None)
r = subprocess.run(["cmd", "/c", str(build / "mashedmod" / "build.bat")], cwd=build, env=env)
exe = build / "mashedmod" / "build" / "mashed_re.exe"
print(f"[+] build.bat rc={r.returncode}; mashed_re.exe {'present' if exe.is_file() else 'MISSING'}", flush=True)
sys.exit(0 if r.returncode == 0 and exe.is_file() else 1)
