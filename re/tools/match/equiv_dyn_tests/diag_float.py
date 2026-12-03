"""Diagnostic for the float-mix leg (HB-EQUIVDYN-SUMORDER): per run, the first observable that differs, in full.

    py -3.12 re/tools/match/equiv_dyn_tests/diag_float.py <src.c> 0x<rva> [--runs 32] [--fpcw 7f]
"""
import argparse
import pathlib
import random
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))
import equiv_dyn as D  # noqa: E402


def first_diff(a, b):
    if isinstance(a, tuple) or isinstance(b, tuple):
        return f"inconclusive {a if isinstance(a, tuple) else ''} {b if isinstance(b, tuple) else ''}"
    ea, eb = a["events"], b["events"]
    for i, (x, y) in enumerate(zip(ea, eb)):
        if x != y:
            return f"event {i}/{len(ea)},{len(eb)} target 0x{x[0] if isinstance(x[0], int) else 0:08x}|{y[0]}: {x[1:]} | {y[1:]}"
    if len(ea) != len(eb):
        return f"event count {len(ea)} | {len(eb)}"
    for k in ("fault", "esp", "fp", "fpsw"):
        if a[k] != b[k]:
            return f"{k}: {a[k]} | {b[k]}"
    if a["writes"] != b["writes"]:
        ks = sorted(k for k in set(a["writes"]) | set(b["writes"]) if a["writes"].get(k) != b["writes"].get(k))
        return f"memory {len(ks)} bytes from 0x{ks[0]:08x}"
    for n, _ in D.REGS:
        if a["regs"][n] != b["regs"][n]:
            return f"{n} 0x{a['regs'][n]:08x} | 0x{b['regs'][n]:08x}"
    return "same"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("src")
    ap.add_argument("rva")
    ap.add_argument("--runs", type=int, default=32)
    ap.add_argument("--fpcw", default="")
    ap.add_argument("--show", default="", help="comma list of call targets whose records to print")
    a = ap.parse_args()
    a.show = {int(x, 16) for x in a.show.split(",") if x}
    rva = int(a.rva, 16)
    layout, bA, bB = D.bodies_for(a.src, rva)
    if a.fpcw:
        D.FLOAT_CW = int(a.fpcw, 16)
    rng = random.Random(1 ^ 0x5F10A7)
    D.FLOATMIX = True
    for i in range(a.runs):
        D.FLOAT_SALT = rng.getrandbits(32)
        st = D.seeded_state(rng, rva)
        ra, rb = D.run_one(layout, bA, st), D.run_one(layout, bB, st)
        line = f"{i} {first_diff(ra, rb)}"
        if a.show and not isinstance(rb, tuple):
            for e in rb["events"]:
                if isinstance(e[0], int) and e[0] in a.show:
                    line += f"\n    orig 0x{e[0]:08x} {e[1]}"
            for e in (ra["events"] if not isinstance(ra, tuple) else []):
                if isinstance(e[0], int) and e[0] in a.show:
                    line += f"\n    ours 0x{e[0]:08x} {e[1]}"
        print(line, flush=True)


if __name__ == "__main__":
    main()
