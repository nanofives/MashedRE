"""REPLAY-SIMRETURN-COMPARE-62: writer table from the write watches of both sides (no new harness: it reads the watch.jsonl
files detorig.py --watch and MASHED_REPLAY_TRACE_WATCH wrote).
    py -3.12 verify/raceload_20261203/simret62/watch_table.py --orig <dir>[,<dir>...] --exe <dir>[,<dir>...] --exe-map <map>
        [--from-tick 299] --md OUT
Original hits: the watched VAs come from the run's meta cfg.watch; a hit names the slot whose value changed (values list
after the store; a store that leaves the value unchanged is assigned to the slot of the previous change at the same pc).
Original pcs named from the Ghidra facts / hooks.csv (detorig_firstdiv.Statics), exe pcs from mashed_re_ddk.map."""
import argparse, json, sys
from collections import OrderedDict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "re" / "frida"))
from detorig_firstdiv import ExeMap, Statics  # noqa: E402

ap = argparse.ArgumentParser()
ap.add_argument("--orig", default=""); ap.add_argument("--exe", default="")
ap.add_argument("--exe-map", default=""); ap.add_argument("--from-tick", type=int, default=299)
ap.add_argument("--md", default="")
a = ap.parse_args()
st = Statics()
em = ExeMap(a.exe_map)
rows = OrderedDict()   # (side, va) -> list of (tick, rec, pc label, value)

for d in [x for x in a.orig.split(",") if x]:
    d = Path(d)
    m = json.loads((d / "meta.json").read_text())
    vas = [int(v) for v in m["cfg"]["watch"]]
    for v in vas:
        rows.setdefault(("original", v), [])
    p = d / "watch.jsonl"
    if not p.exists():
        continue
    prev = None
    for ln in p.read_text().splitlines():
        h = json.loads(ln)
        if h.get("kind") != "watch":
            continue
        vals = [int(x, 16) for x in h["values"]]
        changed = [i for i in range(len(vals)) if prev is None or vals[i] != prev[i]]
        slot = changed[0] if changed else None
        prev = vals
        if h["tick"] < a.from_tick:
            continue
        pc = int(h["pc"], 16)
        targets = [slot] if slot is not None else list(range(len(vas)))
        for s in targets:
            rows[("original", vas[s])].append((h["tick"], h.get("rec"), f"0x{pc:08x} in {st.pc_label(pc)}", vals[s],
                                               "" if slot is not None else "value unchanged, slot not determined"))
for d in [x for x in a.exe.split(",") if x]:
    d = Path(d)
    m = json.loads((d / "meta.json").read_text())
    for v in m["watch"]["va"]:
        rows.setdefault(("exe", int(v, 16)), [])
    p = d / "watch.jsonl"
    if not p.exists():
        continue
    for ln in p.read_text().splitlines():
        h = json.loads(ln)
        if h.get("kind") != "watch" or h["tick"] < a.from_tick:
            continue
        pc = int(h["pc"], 16)
        rows[("exe", int(h["va"], 16))].append((h["tick"], h["rec"], f"0x{pc:x} = {em.label(pc)}", int(h["value"], 16), ""))

out = ["| side | va | hits from tick %d | last hit (tick, rec) | writer pc (last hit) | value after the last hit | distinct writers |" % a.from_tick,
       "|---|---|---|---|---|---|---|"]
for (side, va), hs in sorted(rows.items(), key=lambda kv: (kv[0][1], kv[0][0])):
    if not hs:
        out.append(f"| {side} | 0x{va:08x} | 0 | - | no write | - | - |")
        continue
    t, r, pcl, v, note = hs[-1]
    wr = sorted({h[2] for h in hs})
    out.append(f"| {side} | 0x{va:08x} | {len(hs)} | {t}, {r} | {pcl}{' (' + note + ')' if note else ''} | 0x{v:08x} | {'; '.join(wr)} |")
text = "\n".join(out) + "\n"
print(text)
if a.md:
    Path(a.md).write_text(text)
