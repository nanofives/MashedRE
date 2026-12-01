# RACE-LOAD-WALLS-RW-3: copy of replay_rw2/variants.py (output folder changed). Score source variants with match.py.
#   py -3.12 variants.py <src> <rva> <variants.json>
# VJOBS=<n> runs n compiles in parallel.
# variants.json: {"name": [[old, new], ...], ...}; each pair is replaced exactly once (must occur) in a copy of <src>
# written to D:/MashedWT/RACE-LOAD-WALLS-RW-3_data/v/<name>.c, then match.py --only <rva> is run on it.
import json, os, pathlib, re, subprocess, sys
src, rva, vj = pathlib.Path(sys.argv[1]), sys.argv[2], sys.argv[3]
WT = pathlib.Path(__file__).resolve().parents[3]
out = pathlib.Path("D:/MashedWT/RACE-LOAD-WALLS-RW-3_data/v")
out.mkdir(parents=True, exist_ok=True)
base = src.read_text()
env = dict(os.environ, MSYS_NO_PATHCONV="1")
JOBS = int(os.environ.get("VJOBS", "1"))
todo = []
for name, pairs in json.loads(pathlib.Path(vj).read_text()).items():
    t = base
    ok = True
    for old, new in pairs:
        if t.count(old) != 1:
            print(f"{name}: pattern found {t.count(old)} times: {old[:60]!r}"); ok = False; break
        t = t.replace(old, new)
    if not ok:
        continue
    p = out / f"{name}.c"
    p.write_text(t)
    todo.append((name, p))


def score(item):
    name, p = item
    r = subprocess.run([sys.executable, str(WT / "re/tools/match/match.py"), str(p), "--only", rva], capture_output=True,
                       text=True, env=env, cwd=WT)
    m = re.search(r"(\d+\.\d+)% \(regs ([\d.]+)%, ops ([\d.]+)%\)\s+(\d+/\d+) ins", r.stdout)
    err = "" if m else (r.stdout + r.stderr).strip().splitlines()[-3:]
    return f"{name}\t{m.group(1) if m else 'ERR'}\t{m.group(2) if m else ''}\t{m.group(4) if m else ''}\t{err}"


from concurrent.futures import ThreadPoolExecutor
with ThreadPoolExecutor(JOBS) as ex:
    for line in ex.map(score, todo):
        print(line, flush=True)
