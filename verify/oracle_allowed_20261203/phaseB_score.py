"""ORACLE-ALLOWED-SET-62 phase B scorer (prov_compare on this branch = the allowed set of re/frida/oracle_allowed_set.tsv).
    py -3.12 verify/oracle_allowed_20261203/phaseB_score.py <new_ref1> <new_ref2> [--old D:/MashedWT/RO-REF-NAME_data]
NEW column: every run of D:/MashedWT/ORACLE-ALLOWED-SET-62_data/orig (RAW_NEW) against (new ref1, new ref2); each body run also against
each no-body control k1..k3 (verdict(run, k, k): no reference-pair allowed blocks). Controls are scored against the new refs and
against each other.
OLD column: the same runs projected onto the old refs' record layout (the raw columns the old refs do not have are dropped; blocks,
checkpoints and the meta are unchanged; D:/MashedWT/ORACLE-ALLOWED-SET-62_data/proj_old/) and scored against (old ref1, old ref2).
Per body: calls_total from prov.json (body executed when > 0). Writes phaseB_verdicts.tsv and phaseB_summary.txt next to this file.
"""
import argparse, json, os, shutil, sys
from pathlib import Path

import numpy as np

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1] / "re" / "frida"))
import prov_compare as pc  # noqa: E402

D = Path("D:/MashedWT/ORACLE-ALLOWED-SET-62_data/orig")
P = Path("D:/MashedWT/ORACLE-ALLOWED-SET-62_data/proj_old")
ap = argparse.ArgumentParser()
ap.add_argument("ref1"); ap.add_argument("ref2")
ap.add_argument("--old", default="D:/MashedWT/RO-REF-NAME_data")
a = ap.parse_args()
OLD1, OLD2 = Path(a.old) / "ref1", Path(a.old) / "ref2"


def project(run, ref):
    """copy of run with its records cut to ref's raw layout (raw ranges of ref must be a subset of run's)."""
    mr, mf = json.loads((run / "meta.json").read_text()), json.loads((ref / "meta.json").read_text())
    tr, tf = mr["ticks"], mf["ticks"]
    assert tr["nblk"] == tf["nblk"] and tr["block"] == tf["block"]
    rv = [v for lo, hi in tr["raw"] for v in range(lo, hi, 4)]
    fv = [v for lo, hi in tf["raw"] for v in range(lo, hi, 4)]
    pos = {v: k for k, v in enumerate(rv)}
    assert all(v in pos for v in fv), "old raw ranges are not a subset"
    cols = list(range(2 + tr["nblk"])) + [2 + tr["nblk"] + pos[v] for v in fv]
    out = P / run.name
    if out.exists():
        shutil.rmtree(out)
    out.mkdir(parents=True)
    raw = np.fromfile(run / tr["file"], dtype="<u4")
    n = raw.size // tr["recw"]
    raw[: n * tr["recw"]].reshape(n, tr["recw"])[:, cols].astype("<u4").tofile(out / tr["file"])
    tr2 = dict(tr, raw=tf["raw"], recw=len(cols))
    mr2 = dict(mr, ticks=tr2, projected_from=str(run))
    (out / "meta.json").write_text(json.dumps(mr2))
    for f in run.iterdir():
        if f.name.startswith("ckpt") or f.name == "prov.json":
            os.link(f, out / f.name)
    assert tr2["recw"] == tf["recw"], (tr2["recw"], tf["recw"])
    return out


def v(run, r1, r2):
    r = pc.verdict(str(run), str(r1), str(r2))
    f = r.get("first") or {}
    cls = "" if r.get("boot_class_match", True) else "BOOT-CLASS-MISMATCH"
    return r["verdict"], r["identical_for"], r["ticks"], ",".join(b[0] for b in f.get("blocks", [])[:4]), cls


DISPLAY_WORDS = (0x00911f80, 0x00911f8c, 0x00616028, 0x007d40b0)   # rule 56: set at game start from the primary display


def display_words(run):
    import struct
    f = Path(run) / "ckpt201.data.bin"
    if not f.exists():
        return None
    b = f.read_bytes()
    return tuple(struct.unpack_from("<I", b, v - pc.DATA_LO)[0] for v in DISPLAY_WORDS)


def calls(run):
    p = run / "prov.json"
    if not p.exists():
        return ""
    rows = json.loads(p.read_text()).get("rows") or []
    return str(max((x.get("calls_total", 0) for x in rows), default=0))


REFW = display_words(a.ref1)
assert REFW == display_words(a.ref2), "the two refs disagree on the display words"
allruns = sorted(d for d in D.iterdir() if (d / "meta.json").exists() and not d.name.startswith(("w", "MISMATCH", "CRASH", "c_", "x_")))
mism = [d for d in allruns if display_words(d) != REFW]
runs = [d for d in allruns if d not in mism]
for d in mism:
    print(f"{d.name}: DISPLAY MISMATCH {[hex(x) for x in display_words(d) or ()]} vs refs {[hex(x) for x in REFW]}: re-run, not scored")
ctl = [d for d in runs if d.name.startswith("k")]
rows = [["run", "kind", "calls", "col", "vs", "verdict", "identical_for", "ticks", "first_blocks", "class"]]
for r in runs:
    kind = "control" if r in ctl else "body"
    c = calls(r)
    rows.append([r.name, kind, c, "NEW", "ref1+ref2", *map(str, v(r, a.ref1, a.ref2))])
    for k in ctl:
        if k != r:
            rows.append([r.name, kind, c, "NEW", k.name, *map(str, v(r, k, k))])
    pr = project(r, OLD1)
    rows.append([r.name, kind, c, "OLD", "oldref1+oldref2", *map(str, v(pr, OLD1, OLD2))])
    print("\t".join(rows[-1]), flush=True)
(HERE / "phaseB_verdicts.tsv").write_text("\n".join("\t".join(x) for x in rows) + "\n", encoding="utf-8")

# summary per body: NEW vs refs, NEW vs each control, OLD vs old refs
summ = ["run\tcalls\tNEW_refs\tNEW_controls_identical\tOLD_refs\tverdict"]
by = {}
for x in rows[1:]:
    by.setdefault(x[0], []).append(x)
ctl_ok = all(any(y[3] == "NEW" and y[4] == "ref1+ref2" and y[5].startswith("IDENTICAL") for y in by[k.name]) for k in ctl)
for name, xs in by.items():
    newref = next(y for y in xs if y[3] == "NEW" and y[4] == "ref1+ref2")
    oldref = next(y for y in xs if y[3] == "OLD")
    vsk = [y for y in xs if y[3] == "NEW" and y[4].startswith("k")]
    nk = sum(y[5].startswith("IDENTICAL") for y in vsk)
    body = xs[0][1] == "body"
    executed = body and xs[0][2] not in ("", "0")
    if not body:
        verdict = "control"
    elif not executed:
        verdict = "NOT EXECUTED (no verdict)"
    elif newref[5].startswith("IDENTICAL") and nk >= 3 and len(vsk) >= 3 and ctl_ok and not newref[9]:
        verdict = "kept"
    else:
        verdict = "demoted"
    summ.append(f"{name}\t{xs[0][2]}\t{newref[5]} {newref[6]}/{newref[7]} {newref[8]} {newref[9]}\t{nk} of {len(vsk)}"
                f"\t{oldref[5]} {oldref[6]}/{oldref[7]} {oldref[8]} {oldref[9]}\t{verdict}")
summ.append(f"controls IDENTICAL vs new refs: {ctl_ok} ({[k.name for k in ctl]}); new refs {a.ref1} {a.ref2}; old refs {OLD1} {OLD2}")
summ.append(f"display words {[hex(x) for x in REFW]} (refs); mismatched runs not scored: {[d.name for d in mism]}")
summ.append(f"allowed set sha256 {pc.ALLOWED['sha256']}")
(HERE / "phaseB_summary.txt").write_text("\n".join(summ) + "\n", encoding="utf-8")
print("\n".join(summ))
