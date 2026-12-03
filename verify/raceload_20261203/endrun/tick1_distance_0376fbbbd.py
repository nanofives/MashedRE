# RACE-BIND-62 end-of-run copy of verify/tick1_distance_20261203/tick1_distance.py (make_tick1.py); refs and inputs only.
"""TICK1-DISTANCE-62 (run 62): how far tick 1 and the study's race_run c4_unbound set are from exe bodies.
    py -3.12 verify/tick1_distance_20261203/tick1_distance.py
Reads every tree file with `git show <ref>:<path>` (no checkout, no merge):
  HEAD  = 94b2963a3 (orch/integration, this branch's base)
  STACK = 681cf20ef (orch/RACE-BIND-62 tip; it merged 94b2963a3 in, so it is "head + the stack")
  LANEC = 4553d04c1 (orch/RACE-TICK-BULK-BIND-62-C, not merged anywhere): only its newbinds.txt is read.
(1) tick 1: verify/census_tick1_20261203/tick1_ordered.tsv rows with calls_tick1 > 0 (181). State rules of
    verify/raceload_20261203/tickmap/wall_states.py (bound = bind / reuse in any binder plan; else no hooks.csv row -> no_row, or
    source_not_c4 with a source; C4 -> c4_unbound; a re/match source -> source_not_c4; else no_source), with two refinements for an
    unbound rva: a row in re/match/PROVISIONAL.tsv -> PROVISIONAL, a row in re/match/ADMITTED.tsv -> admitted. Sizes from
    re/console/pc_funcs.csv. Owner = open ledger rows (log/orch/roadmap.json, stage not merged / done) whose id, title, note or next
    names the rva.
(2) verify/t2_study_20261203/race_states_head.tsv @ f60937fba rows phase run, state c4_unbound (526), classified on STACK in this
    order: bound (bind in a plan; which profile; which bulk lane file lists it as a new bind) / reuse (reuse in a plan, no bind) /
    held (a profile c_hold.txt) / failed link (a plan stop reason or a lane roots line 'link-unclean') / failed C++ (stop reason
    'cpp-unclean', a profile cpp_unclean.txt, a lane cp*_unclean.tsv) / dual copy dropped (a lane *_dropped_dualcopy.txt) / no re/match
    source / never attempted. Lane C binds (unmerged) are reported in their own column."""
import csv, io, json, re, subprocess, sys
from collections import Counter, defaultdict
from pathlib import Path

W = Path(__file__).resolve().parents[3]
OUT = Path(__file__).resolve().parent
HEAD, STACK, LANEC, STUDY = "c3af30c6f", "0376fbbbd", "4553d04c1", "f60937fba"
PROFILES = ("raceload", "raceframe", "renderframe", "audio", "bulk", "gates")
LEDGER = Path(r"C:/Users/maria/Desktop/Proyectos/Mashed/log/orch/roadmap.json")


def show(ref, path):
    r = subprocess.run(["git", "show", f"{ref}:{path}"], cwd=W, capture_output=True)
    return r.stdout.decode("utf-8", errors="replace") if r.returncode == 0 else None


def ls(ref, path):
    r = subprocess.run(["git", "ls-tree", "-r", "--name-only", ref, "--", path], cwd=W, capture_output=True, text=True)
    return r.stdout.split()


def tree(ref):
    t = {"ref": ref}
    hooks = {}
    for r in csv.reader(io.StringIO(show(ref, "hooks.csv"))):
        if r and re.match(r"^(0x)?[0-9a-fA-F]{8}$", r[0]):
            hooks[int(r[0], 16)] = r
    t["hooks"] = hooks
    srcs = defaultdict(list)
    for p in ls(ref, "re/match"):
        m = re.match(r"([0-9a-f]{8})\.c$", p.rsplit("/", 1)[-1])
        if m:
            srcs[int(m.group(1), 16)].append(p)
    t["srcs"] = srcs
    t["plans"] = {p: json.loads(show(ref, f"re/tools/bind/state/{p}/plan.json") or "{}") for p in PROFILES}
    prov, adm = {}, {}
    for l in (show(ref, "re/match/PROVISIONAL.tsv") or "").splitlines():
        f = l.split("\t")
        if f and re.match(r"^0x[0-9a-fA-F]{8}$", f[0]):
            prov[int(f[0], 16)] = f
    for l in (show(ref, "re/match/ADMITTED.tsv") or "").splitlines():
        f = l.split("\t")
        if f and re.match(r"^0x[0-9a-fA-F]{8}$", f[0]):
            adm[int(f[0], 16)] = f
    t["prov"], t["adm"] = prov, adm
    hold, unclean = {}, {}
    for p in PROFILES:
        for l in (show(ref, f"re/tools/bind/state/{p}/c_hold.txt") or "").splitlines():
            m = re.match(r"^([0-9a-fA-F]{8})\s*(.*)", l)
            if m:
                hold.setdefault(int(m.group(1), 16), f"{p}: {m.group(2)[:80]}")
        for l in (show(ref, f"re/tools/bind/state/{p}/cpp_unclean.txt") or "").splitlines():
            m = re.match(r"^([0-9a-fA-F]{8})\s*(.*)", l)
            if m:
                unclean.setdefault(int(m.group(1), 16), f"{p}: {m.group(2)[:80]}")
    t["hold"], t["unclean"] = hold, unclean
    return t


def plan_state(t, a):
    k = "%08x" % a
    ent = {p: d.get(k) for p, d in t["plans"].items() if d.get(k)}
    binds = [p for p, v in ent.items() if v[0] == "bind"]
    reuses = [p + ":" + v[1] for p, v in ent.items() if v[0] == "reuse"]
    stops = {p: (v[1] if len(v) > 1 else "") for p, v in ent.items() if v[0] == "stop"}
    return binds, reuses, stops


def wall_state(t, a):
    binds, reuses, stops = plan_state(t, a)
    if binds or reuses:
        return "bound", ",".join(binds + reuses)
    h = t["hooks"].get(a)
    src = t["srcs"].get(a)
    if a in t["prov"]:
        return "PROVISIONAL", t["prov"][a][4] + "%"
    if a in t["adm"]:
        return "admitted", t["adm"][a][6] if len(t["adm"][a]) > 6 else ""
    if not h:
        return ("source_not_c4" if src else "no_row"), ""
    if h[3] == "C4":
        return "c4_unbound", ""
    if src:
        return "source_not_c4", ""
    return "no_source", ""


size = {}
for l in (W / "re/console/pc_funcs.csv").read_text().splitlines():
    if l.startswith("0x"):
        p = l.split(","); size[int(p[0], 16)] = int(p[2])

ledger = json.loads(LEDGER.read_text(encoding="utf-8"))
ledger = ledger["rows"] if isinstance(ledger, dict) else ledger
open_rows = [r for r in ledger if r.get("stage") not in ("merged", "done")]


def owners(a):
    pats = [("%08x" % a), ("0x%08x" % a)]
    out = []
    for r in open_rows:
        text = " ".join(str(r.get(k) or "") for k in ("id", "title", "note", "next")).lower()
        if any(p in text for p in pats):
            out.append(f"{r['id']} ({r['stage']})")
    return out


T = {n: tree(ref) for n, ref in (("head", HEAD), ("stack", STACK))}
# RW core bodies outside the binder plans (information column, not a state): RwCore/RwCore_<rva>.cpp TUs and HAND-LIFT / HAND bodies
# at the stack tip (rwcore_bodies_681cf20ef.tsv, built by the git ls-tree / git grep line in TICK1_DISTANCE.md)
RWB = defaultdict(list)
for l in (OUT / "rwcore_bodies_0376fbbbd.tsv").read_text().splitlines():
    k, h = l.split("\t"); RWB[int(h, 16)].append(k)
# CRT rows: the hooks.csv libid symbol linked as a renamed DDK libcmt member (_ddkcrt<symbol>, BIND-DDKCRT-ROUTE) in the clean object
# build of 5808ab292 (an ancestor of the stack tip; the only object-build map on disk for this lane, from PLACEHOLDERS-RFWA-62).
DDKMAP = Path(r"D:/MashedWT/RACE-BIND-62_clean/0376fbbbd/mashedmod/build/ddkobj/mashed_re_ddk.map")
DSYMS = set()
for l in DDKMAP.open(encoding="latin-1"):
    m = re.match(r"^\s*[0-9a-fA-F]{4}:[0-9a-fA-F]{8}\s+(\S+)\s+[0-9a-fA-F]{8}\s", l)
    if m:
        DSYMS.add(m.group(1))


def ddkcrt(a):
    h = T["stack"]["hooks"].get(a)
    m = re.search(r"libid identical (\S+)", h[8] if h and len(h) > 8 else "")
    if not m:
        return ""
    s = m.group(1)
    hit = [c for c in ("_ddkcrt" + s, "_ddkcrt" + s.lstrip("_"), "_ddkcrt_" + s.lstrip("_")) if c in DSYMS]
    return (hit[0] + " (0376fbbbd map)") if hit else ("not linked: " + s)

# ---------------------------------------------------------------- (1)
rows = list(csv.DictReader((W / "verify/census_tick1_20261203/tick1_ordered.tsv").open(encoding="utf-8"), delimiter="\t"))
t1 = [r for r in rows if int(r["calls_tick1"] or 0) > 0]
o1 = [["rva", "name", "size", "calls_tick1", "first_where", "subsystem", "state_head", "detail_head", "state_stack", "detail_stack",
       "confidence_stack", "source", "owner_open_rows", "rwcore_body", "ddkcrt_member"]]
tot = {n: Counter() for n in T}
byt = {n: Counter() for n in T}
nobody = []
for r in t1:
    a = int(r["rva"], 16)
    sz = size.get(a, int(r["size"] or 0))
    s = {}
    for n, t in T.items():
        s[n] = wall_state(t, a)
        tot[n][s[n][0]] += 1
        byt[n][s[n][0]] += sz
    h = T["stack"]["hooks"].get(a)
    own = owners(a) if s["stack"][0] != "bound" else []
    if s["stack"][0] != "bound":
        nobody.append(a)
    o1.append([r["rva"], r["name"], str(sz), r["calls_tick1"], r["first_where"], r["subsystem"], s["head"][0], s["head"][1], s["stack"][0],
               s["stack"][1], h[3] if h else "", ";".join(T["stack"]["srcs"].get(a, [])), "; ".join(own) or ("none" if s["stack"][0] != "bound" else ""), ",".join(RWB.get(a, [])), ddkcrt(a) if s["stack"][0] != "bound" else ""])
(OUT / "tick1_states.tsv").write_text("\n".join("\t".join(x) for x in o1) + "\n", encoding="utf-8")
print(f"(1) tick-1 functions: {len(t1)}, bytes {sum(size.get(int(r['rva'], 16), int(r['size'] or 0)) for r in t1)}")
for n in T:
    print(f"  {n} ({T[n]['ref']}): " + ", ".join(f"{k} {tot[n][k]} / {byt[n][k]} B" for k in
          ("bound", "c4_unbound", "source_not_c4", "PROVISIONAL", "admitted", "no_source", "no_row") if tot[n][k]))
print(f"  without an exe body on the stack tip: {len(nobody)}, bytes {sum(size.get(a, 0) for a in nobody)}")
nb_out = [a for a in nobody if not RWB.get(a) and not ddkcrt(a).startswith("_ddkcrt")]
n_rw = sum(1 for a in nobody if RWB.get(a))
n_dc = sum(1 for a in nobody if ddkcrt(a).startswith("_ddkcrt"))
print(f"  of these, an exe body outside the plans: RW core {n_rw}, ddkcrt member {n_dc}; no exe body at all: {len(nb_out)}, "
      f"bytes {sum(size.get(a, 0) for a in nb_out)}")

# ---------------------------------------------------------------- (2)
study = [l.split("\t") for l in show(STUDY, "verify/t2_study_20261203/race_states_head.tsv").splitlines()]
hdr = study[0]
sel = [dict(zip(hdr, x)) for x in study[1:] if len(x) == len(hdr) and x[hdr.index("phase")] == "run" and x[hdr.index("state")] == "c4_unbound"]
lanes = {}
for d in ("bulkbind", "bulkbindB"):
    for p in ls(STACK, f"verify/racetick_20261203/{d}"):
        lanes[p] = show(STACK, p)
for p in ls(LANEC, "verify/racetick_20261203/bulkbindC"):
    lanes[p] = show(LANEC, p)


def lane_hits(pattern_name, a):
    k = "%08x" % a
    out = []
    for p, txt in lanes.items():
        nm = p.rsplit("/", 1)[-1]
        if not re.search(pattern_name, nm) or not txt:
            continue
        for l in txt.splitlines():
            if l.lower().startswith(k) or l.lower().startswith("0x" + k):
                out.append((p.split("/")[-2] + "/" + nm, l))
                break
    return out


_allc = [p for p in ls(STACK, "re/match") if p.endswith(".c")]


def anysrc(a):
    h = "%08x" % a
    return [p for p in _allc if h in p.rsplit("/", 1)[-1]]


# lane A's dry-run plan over all candidates (bulkbind/plan_all_candidates_dryrun.txt): "<rva> <reuse|stop|bind> <body or source> ..."
DRY = {}
for l in (lanes.get("verify/racetick_20261203/bulkbind/plan_all_candidates_dryrun.txt") or "").splitlines():
    f = l.split()
    if len(f) >= 2 and re.match(r"^[0-9a-f]{8}$", f[0]):
        DRY[int(f[0], 16)] = f[1] + ((" " + f[2]) if f[1] == "reuse" and len(f) > 2 else "")
o2 = [["rva", "size", "subsystem", "category", "detail", "lane_new_bind", "laneC_unmerged_bind", "in_lane_candidates", "rwcore_body",
       "laneA_dryrun"]]
cat = Counter(); catb = Counter()
st = T["stack"]
for x in sel:
    a = int(x["rva"], 16)
    sz = int(x.get("size") or size.get(a, 0) or 0)
    binds, reuses, stops = plan_state(st, a)
    nb = lane_hits(r"newbinds\.txt$", a)
    nbA = [n for n, l in nb if "bulkbindC" not in n]
    nbC = [n for n, l in nb if "bulkbindC" in n]
    roots = lane_hits(r"roots\.tsv$", a)
    uncl = lane_hits(r"unclean.*\.tsv$", a)
    drop = lane_hits(r"dropped_dualcopy\.txt$", a)
    cand = lane_hits(r"candidates.*\.(txt|tsv)$", a)
    reasons = " | ".join(f"{p}: {v[:70]}" for p, v in stops.items() if v)
    if binds:
        c, det = "bound", "profile " + ",".join(binds)
    elif reuses:
        c, det = "reuse", ",".join(reuses)
    elif a in st["hold"]:
        c, det = "held", st["hold"][a]
    elif "link-unclean" in reasons or any("link-unclean" in l for n, l in roots):
        c, det = "failed link", reasons or "; ".join(l[:90] for n, l in roots)
    elif "cpp-unclean" in reasons or a in st["unclean"] or uncl:
        c, det = "failed C++", reasons or st["unclean"].get(a) or "; ".join(f"{n}: {l[:90]}" for n, l in uncl)
    elif drop:
        c, det = "dual copy dropped", "; ".join(n for n, l in drop)
    elif a not in st["srcs"] and not anysrc(a):
        h = st["hooks"].get(a)
        lib = (x.get("subsystem", "").startswith("third-party-library")) or ("c4=libid" in (h[8] if h and len(h) > 8 else ""))
        c = "no re/match source: library identity" if lib else "no re/match source"
        det = (x.get("subsystem", "") + "; ") + ("hooks.csv: " + (h[8][:80] if h and len(h) > 8 else ""))
    else:
        c, det = "never attempted", (("plan stop: " + ",".join(stops)) if stops else "in no plan") + (f"; {reasons}" if reasons else "")
        if a not in st["srcs"]:
            det += "; source under another file name: " + ";".join(anysrc(a))
    cat[c] += 1; catb[c] += sz
    o2.append([x["rva"], str(sz), x.get("subsystem", ""), c, det.replace("\t", " ").replace("\n", " ")[:300], ";".join(nbA), ";".join(nbC),
               ";".join(sorted({n for n, l in cand})), ",".join(RWB.get(a, [])), DRY.get(a, "")])
(OUT / "race526_reconcile.tsv").write_text("\n".join("\t".join(x) for x in o2) + "\n", encoding="utf-8")
print(f"(2) race_run c4_unbound at {STUDY}: {len(sel)}, bytes {sum(int(x.get('size') or 0) for x in sel)}")
for k in ("bound", "reuse", "held", "failed link", "failed C++", "dual copy dropped", "no re/match source: library identity",
          "no re/match source", "never attempted"):
    print(f"  {k}: {cat[k]} / {catb[k]} B")
print(f"  of which lane C (unmerged) binds: {sum(1 for x in o2[1:] if x[6])}")
