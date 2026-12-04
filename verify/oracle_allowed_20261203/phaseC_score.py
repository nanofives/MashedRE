"""HB-ORACLE-RWPAD-CLASS re-judge with the committed allowed set (re/frida/oracle_allowed_set.tsv incl. the RWPAD rows).
x runs (RAW_EXT: blocks 0x00881c00..0x00884000 and 0x00896400 raw, per dword): each body vs x_k5 / x_k6 / x_k7, controls vs each other,
and every x run projected onto the new refs' layout (phaseB_score.project, raw columns cut to RAW_NEW) vs new ref1+ref2.
b runs (RAW_NEW, phase B): b_00407be0 / b_00538d60 vs new refs and vs k1..k4.
    py -3.12 verify/oracle_allowed_20261203/phaseC_score.py
"""
import json, shutil, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1] / "re" / "frida"))
import prov_compare as pc  # noqa: E402
import numpy as np

O = Path("D:/MashedWT/ORACLE-ALLOWED-SET-62_data/orig")
N = Path("D:/MashedWT/RO-REF-NEWBOARD_data")
P = Path("D:/MashedWT/ORACLE-ALLOWED-SET-62_data/proj_new")


def project(run, ref):
    mr, mf = json.loads((run / "meta.json").read_text()), json.loads((ref / "meta.json").read_text())
    tr, tf = mr["ticks"], mf["ticks"]
    rv = [v for lo, hi in tr["raw"] for v in range(lo, hi, 4)]
    fv = [v for lo, hi in tf["raw"] for v in range(lo, hi, 4)]
    pos = {v: k for k, v in enumerate(rv)}
    cols = list(range(2 + tr["nblk"])) + [2 + tr["nblk"] + pos[v] for v in fv]
    out = P / run.name
    if out.exists():
        shutil.rmtree(out)
    out.mkdir(parents=True)
    raw = np.fromfile(run / tr["file"], dtype="<u4")
    n = raw.size // tr["recw"]
    raw[: n * tr["recw"]].reshape(n, tr["recw"])[:, cols].astype("<u4").tofile(out / tr["file"])
    (out / "meta.json").write_text(json.dumps(dict(mr, ticks=dict(tr, raw=tf["raw"], recw=len(cols)), projected_from=str(run))))
    for f in run.iterdir():
        if f.name.startswith("ckpt") or f.name == "prov.json":
            shutil.copyfile(f, out / f.name)
    return out


def v(a, r1, r2):
    r = pc.verdict(str(a), str(r1), str(r2))
    f = r.get("first") or {}
    return f"{r['verdict']} {r['identical_for']}/{r['ticks']} {','.join(b[0] for b in f.get('blocks', [])[:4])}".strip()


def calls(run):
    p = run / "prov.json"
    rows = json.loads(p.read_text()).get("rows") or [] if p.exists() else []
    return max((x.get("calls_total", 0) for x in rows), default=0)


out = [f"allowed set sha256 {pc.ALLOWED['sha256']}"]
X = ["x_k5", "x_k6", "x_k7"]
for r in ["x_b407", "x_b538", *X]:
    line = [r, f"calls {calls(O / r)}"]
    for k in X:
        if k != r:
            line.append(f"vs {k}: {v(O / r, O / k, O / k)}")
    line.append(f"vs new refs (projected): {v(project(O / r, N / 'ref1'), N / 'ref1', N / 'ref2')}")
    out.append(" | ".join(line))
for r in ["b_00407be0", "b_00538d60"]:
    line = [r, f"calls {calls(O / r)}", f"vs new refs: {v(O / r, N / 'ref1', N / 'ref2')}"]
    for k in ["k1", "k2", "k3", "k4"]:
        line.append(f"vs {k}: {v(O / r, O / k, O / k)}")
    out.append(" | ".join(line))
(HERE / "phaseC_verdicts.txt").write_text("\n".join(out) + "\n", encoding="utf-8")
print("\n".join(out))
