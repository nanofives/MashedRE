"""AUDIT-ADMITTED-EQUIVDYN (run 61, read-only): for every row of re/match/ADMITTED.tsv, which basis admitted it
(static equiv.py proof, with or without the equiv_dyn cross-check as a required gate) and whether it is bound on the
raceload / raceframe profiles. Regenerates audit_equivdyn.tsv from its source files.

    py -3.12 verify/raceload_20261202/audit_equivdyn/gen_audit_equivdyn.py [--root <repo root>]

Sources read: re/match/ADMITTED.tsv, every RESULT file its `evidence` column names, re/tools/bind/state/{raceload,raceframe}/plan.json.
Nothing is written but audit_equivdyn.tsv (and audit_equivdyn_summary.txt) beside this script."""
import argparse, json, pathlib, re, sys

HERE = pathlib.Path(__file__).resolve().parent
ap = argparse.ArgumentParser()
ap.add_argument("--root", default=str(HERE.parents[2]))
ap.add_argument("--orig", help="original MASHED.exe.unpatched: also writes float_ops_00487180.txt (needs capstone)")
args = ap.parse_args()
root = pathlib.Path(args.root)

# RESULT files whose text states that admission needs the cross-check floor (>= 8 conclusive runs, 0 differences:
# EQUIV-ADMIT-1 gen_admitted.py rule, quoted in RESULT_EQUIV-ADMIT-1.md section 2, RESULT_EQUIV-ADMIT-A6.md "the gate
# refuses on any difference", RESULT_EQUIV-ADMIT-RW.md "under the 8-run gate", RESULT_MATCH-EQUIV-536E90.md "8-conclusive floor").
GATE_FILES = {"RESULT_EQUIV-ADMIT-1.md", "RESULT_EQUIV-ADMIT-A6.md", "RESULT_EQUIV-ADMIT-RW.md",
              "RESULT_MATCH-EQUIV-536E90.md", "RESULT_EQUIV-A6-5BE9F0-DYN.md"}
# RESULT file whose text calls the cross-check a witness: RESULT_PORT-TOP-RWAUDIO-TABLE-632BA8.md line 68 "The cross-check is a
# witness; the admission rests on the ..." (6 of its 12 rows are INCONCLUSIVE in both modes and still admitted).
WITNESS_FILES = {"RESULT_PORT-TOP-RWAUDIO-TABLE-632BA8.md"}

def conclusive(s):
    m = re.search(r"same=(\d+) inc=(\d+) diff=(\d+)", s)
    return (int(m[1]) + int(m[3]), int(m[3])) if m else (0, 0)

def plan(profile):
    p = root / "re/tools/bind/state" / profile / "plan.json"
    return json.loads(p.read_text(encoding="utf-8"))

plans = {p: plan(p) for p in ("raceload", "raceframe")}

def bound(profile, rva):
    e = plans[profile].get(rva[2:].lower())
    return "absent" if e is None else e[0] + ("/" + e[2] if len(e) > 2 else "")

rows = [l.rstrip("\n").split("\t") for l in (root / "re/match/ADMITTED.tsv").read_text(encoding="utf-8").splitlines()
        if l and not l.startswith("#")]
hdr, rows = rows[0], rows[1:]
ix = {n: i for i, n in enumerate(hdr)}
cache = {}
out = ["rva\tverdict\tverdict_line_cited\tequiv_dyn_default\tequiv_dyn_seeded\tconclusive_runs_def/seed\tdyn_role\tbound_raceload\tbound_raceframe\tnote"]
tot = gate = alone = deciding = 0
gate_bound = []
for r in rows:
    rva, verdict, ev = r[ix["rva"]], r[ix["verdict"]], r[ix["evidence"]]
    f = root / ev
    if ev not in cache:
        cache[ev] = f.read_text(encoding="utf-8", errors="replace").splitlines() if f.exists() else None
    lines = cache[ev]
    short = rva[2:]
    cited = "(evidence file missing)"
    if lines is not None:
        hit = [i for i, l in enumerate(lines, 1) if short in l and "EQUIV" in l] or [i for i, l in enumerate(lines, 1) if short in l]
        cited = f"{ev}:{hit[0]}" if hit else f"{ev} (rva not named in the file; verdict taken from ADMITTED.tsv `verdict`={verdict})"
    cd, cs = r[ix["xcheck_default"]], r[ix["xcheck_seeded"]]
    (nd, dd), (ns, ds) = conclusive(cd), conclusive(cs)
    best = max(nd, ns)
    base = pathlib.Path(ev).name
    static_ok = verdict.startswith("EQUIV")
    if base in GATE_FILES:
        role = "static equiv.py proof deciding; equiv_dyn = required gate (>=8 conclusive, 0 diff)"
        note = "gate met" if best >= 8 and dd == 0 and ds == 0 else "GATE NOT MET BY THE RECORDED COUNTS"
    elif base in WITNESS_FILES:
        role = "static equiv.py proof deciding; equiv_dyn = witness only"
        note = "dyn conclusive %d, still admitted (RESULT line 68)" % best if best < 8 else "dyn conclusive %d" % best
    else:
        role = "static equiv.py proof deciding; equiv_dyn reported as cross-check (gate not stated in RESULT)"
        note = "dyn conclusive %d (<8)" % best if best < 8 else "dyn conclusive %d" % best
    if not static_ok:
        role = "NOT static EQUIV: equiv_dyn would be deciding"; deciding += 1
    if "IF-CALLERS-IGNORE" in verdict:
        note += "; caller scan (static) is the extra step: " + r[ix["caller_scan"]][:90]
    if dd or ds:
        note += "; DIFFS RECORDED"
    rl, rf = bound("raceload", rva), bound("raceframe", rva)
    tot += 1
    if role.startswith("static equiv.py proof deciding; equiv_dyn = required gate"):
        gate += 1
        if rl.startswith(("bind", "reuse")) or rf.startswith(("bind", "reuse")):
            gate_bound.append(rva)
    out.append("\t".join([rva, verdict, cited, cd, cs, f"{nd}/{ns}", role, rl, rf, note]))

(HERE / "audit_equivdyn.tsv").write_text("\n".join(out) + "\n", encoding="utf-8")
nb = lambda p: sum(1 for l in out[1:] if l.split("\t")[7 if p == "raceload" else 8].startswith(("bind", "reuse")))
summ = [f"admitted total {tot}", f"equiv_dyn alone {alone}", f"equiv_dyn deciding (static verdict not EQUIV) {deciding}",
        f"equiv_dyn required gate (static proof deciding) {gate}",
        f"of those, bound/reuse on raceload or raceframe {len(gate_bound)}: {' '.join(gate_bound)}",
        f"all admitted: bound/reuse raceload {nb('raceload')}, raceframe {nb('raceframe')}"]
adm = [l.split("\t")[0] for l in out[1:]
       if l.split("\t")[7].endswith("/admitted") or l.split("\t")[8].endswith("/admitted")]
summ.append(f"rows whose plan class is `admitted` (the admitted body is what the profile links): {len(adm)}: {' '.join(adm)}")
(HERE / "audit_equivdyn_summary.txt").write_text("\n".join(summ) + "\n", encoding="utf-8")
if args.orig:
    import struct, capstone
    d = pathlib.Path(args.orig).read_bytes()
    pe = struct.unpack_from("<I", d, 0x3c)[0]
    nsec, opt = struct.unpack_from("<H", d, pe + 6)[0], struct.unpack_from("<H", d, pe + 20)[0]
    base = struct.unpack_from("<I", d, pe + 24 + 28)[0]
    start, size = 0x00487180, 0xf7
    for i in range(nsec):
        n, vs, va, rs, ro = struct.unpack_from("<8sIIII", d, pe + 24 + opt + 40 * i)
        if va <= start - base < va + max(vs, rs):
            off = ro + start - base - va
            break
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    allf = [f"{i.address:08x} {i.mnemonic} {i.op_str}" for i in md.disasm(d[off:off + size], start) if i.mnemonic.startswith("f")]
    arith = [x for x in allf if x.split()[1] in ("fadd", "fsub", "fmul")]
    (HERE / "float_ops_00487180.txt").write_text(
        f"# original 0x00487180..0x00487276 (247 B): {len(allf)} x87 instructions, {len(arith)} fadd/fsub/fmul\n"
        + "\n".join(allf) + "\n", encoding="utf-8")
print("\n".join(summ))
