"""ORACLE-ALLOWED-SET-62 phase A, offline: the repeat matrix of ORACLE_REPEATABILITY.md re-scored with prov_compare as it was at
1bd70d44b (OLD) and as it is on this branch (NEW: allowed set read from re/frida/oracle_allowed_set.tsv, checkpoint parse fixed).
No game run. Every pair: verdict(run=a, ref_a=b, ref_b=b), so the reference pair adds no allowed blocks and only the mask files plus
the allowed set apply (the strict-modulo-allowed-set question). Mode "refpair" repeats each control against ref1 with (ref1, ref2)
as the reference pair, the way the oracle is used.
    py -3.12 verify/oracle_allowed_20261203/repeat_allowed.py <out.tsv>
"""
import itertools, json, subprocess, sys
from pathlib import Path

WT = Path(__file__).resolve().parents[2]
FRIDA = WT / "re" / "frida"
sys.path.insert(0, str(FRIDA))
import prov_compare as NEW  # noqa: E402

old_src = subprocess.run(["git", "-C", str(WT), "show", "1bd70d44b:re/frida/prov_compare.py"], capture_output=True,
                         text=True, check=True).stdout
OLD = {"__file__": str(FRIDA / "prov_compare.py"), "__name__": "prov_compare_old"}
exec(compile(old_src, "prov_compare@1bd70d44b", "exec"), OLD)

S = "D:/MashedWT/RACE-TICK-SRC-0053DEA0_data/orig/"
RUNS = {"ref1": "D:/MashedWT/RO-REF-NAME_data/ref1", "ref2": "D:/MashedWT/RO-REF-NAME_data/ref2",
        "s0": "D:/MashedWT/REPLAY-SIMRETURN-COMPARE-62_data/orig/s0",
        **{n: S + n for n in ("c0", "c1", "d1", "d2", "d3", "d4", "d5", "d6", "x1")}}
CTL = [n for n in RUNS if n not in ("ref1", "ref2")]


def one(mod, run, ra, rb):
    r = mod["verdict"](RUNS[run], RUNS[ra], RUNS[rb]) if isinstance(mod, dict) else mod.verdict(RUNS[run], RUNS[ra], RUNS[rb])
    f = r.get("first") or {}
    return (r["verdict"], r["identical_for"], ",".join(b[0] for b in f.get("blocks", [])[:6]),
            " | ".join(n for n in r.get("notes", []) if "BOOT-CLASS" not in n)[:300])


rows = [["mode", "run", "ref_a", "ref_b", "class", "old_verdict", "old_n", "old_blocks", "new_verdict", "new_n", "new_blocks", "new_notes"]]
pairs = [("ref1", "ref2", "ref-ref")]
pairs += [(a, b, "ctl-ctl") for a, b in itertools.combinations(CTL, 2)]
pairs += [(c, "ref1", "ctl-ref1") for c in CTL] + [(c, "ref2", "ctl-ref2") for c in CTL]
for a, b, cls in pairs:
    o, n = one(OLD, a, b, b), one(NEW, a, b, b)
    rows.append(["strict", a, b, b, cls, o[0], str(o[1]), o[2], n[0], str(n[1]), n[2], n[3]])
    print("\t".join(rows[-1][:11]), flush=True)
for c in CTL:
    o, n = one(OLD, c, "ref1", "ref2"), one(NEW, c, "ref1", "ref2")
    rows.append(["refpair", c, "ref1", "ref2", "ctl-ref1ref2", o[0], str(o[1]), o[2], n[0], str(n[1]), n[2], n[3]])
    print("\t".join(rows[-1][:11]), flush=True)
out = Path(sys.argv[1])
out.write_text("\n".join("\t".join(r) for r in rows) + "\n", encoding="utf-8")
summ = {}
for r in rows[1:]:
    k = (r[0], r[4])
    s = summ.setdefault(k, [0, 0, 0])
    s[0] += 1
    s[1] += r[5].startswith("IDENTICAL")
    s[2] += r[8].startswith("IDENTICAL")
lines = [f"{m}\t{c}\tpairs {s[0]}\told IDENTICAL {s[1]}\tnew IDENTICAL {s[2]}" for (m, c), s in summ.items()]
lines.append(f"allowed set sha256 {NEW.ALLOWED['sha256']}")
Path(str(out) + ".summary.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")
print("\n".join(lines))
