"""Selftest for equiv_dyn.py's float-mix leg (HB-EQUIVDYN-SUMORDER).

Cases (each a source in equiv_dyn_tests/ against the original's bytes; expected verdicts fixed at seed 1):

  sumorder_932  0x00487280 source at 9d142523b (93.2%). Its dot product sums (y+z)+x where the original sums (y+x)+z
                (0x00487bf2..0x00487c11); the ref1 replay DIVERGED at tick 300 (RESULT_MATCH-RAISE-00487280.md
                section 4). Expected: float leg DIFFERS. The seeded leg says SAME (the miss this row fixes); the
                default leg differs on stack addresses passed to callees (frame residue), not on the sum.
  sumorder_936  the same function at 36ad64ba7 (93.6%), the dot product regrouped to the original's order; ref1 replay
                IDENTICAL-FOR-N 600 of 600 2 of 2. Expected: float leg SAME (the leg does not flag a source that
                differs only in frame slots, a double spill and commutative operand swaps at PC_24).

Each line prints "[N/M] case STATUS"; exit code 0 only when every case gives its expected verdict.

    py -3.12 re/tools/match/equiv_dyn_selftest.py
"""
import pathlib
import sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import equiv_dyn as D  # noqa: E402

T = HERE / "equiv_dyn_tests"
CASES = [
    # name, source, rva, leg, expected status
    ("sumorder_932 float", T / "sumorder_00487280_932.c", 0x00487280, "float", "DIFFERS"),
    ("sumorder_932 seeded (the old miss, recorded)", T / "sumorder_00487280_932.c", 0x00487280, "seeded", "SAME"),
    ("sumorder_936 float", T / "sumorder_00487280_936.c", 0x00487280, "float", "SAME"),
    ("sumorder_936 seeded", T / "sumorder_00487280_936.c", 0x00487280, "seeded", "SAME"),
]


def status(t):
    return "DIFFERS" if t["differs"] else ("SAME" if t["same"] else "INCONCLUSIVE")


def main():
    bad = 0
    cache = {}
    for i, (name, src, rva, leg, want) in enumerate(CASES, 1):
        if src not in cache:
            cache[src] = D.bodies_for(str(src), rva)
        layout, bA, bB = cache[src]
        if leg == "float":
            t, first = D.check_float(layout, bA, bB, D.FLOAT_RUNS, seed=1, rva=rva)
        else:
            D.SEEDED = leg == "seeded"
            t, first = D.check(layout, bA, bB, 32, seed=1, rva=rva)
            D.SEEDED = False
        got = status(t)
        ok = got == want
        bad += not ok
        print(f"[{i}/{len(CASES)}] {name} {'PASS' if ok else 'FAIL'} (got {got}, want {want}; "
              f"same={t['same']} inc={t['inconclusive']} diff={t['differs']}) {(first or '')[:160]}", flush=True)
    print("selftest", "OK" if not bad else f"FAILED {bad}")
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
