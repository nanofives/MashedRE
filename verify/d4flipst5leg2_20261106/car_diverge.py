"""Per-car first divergence inside the (b)/(e) window (first 220 calls from the first c4 != 0) between two step dumps.
usage: py -3.12 car_diverge.py <a.step.csv> <b.step.csv>"""
import csv, sys

COLS = ["c0", "c1", "c4", "ai_mode", "ai_override", "spline", "own_x", "own_z", "substate"]


def win(p, v):
    r = [x for x in csv.DictReader(open(p)) if x["v"] == str(v)]
    i0 = next(i for i, x in enumerate(r) if int(x["c4"]) != 0)
    return r[i0:i0 + 220]


for v in (1, 2, 3):
    a, b = win(sys.argv[1], v), win(sys.argv[2], v)
    first = None
    for i, (x, y) in enumerate(zip(a, b)):
        d = [c for c in COLS if x[c] != y[c]]
        if d:
            first = (i, d, x, y)
            break
    if first is None:
        print("car%d identical over %d calls" % (v, min(len(a), len(b))))
        continue
    i, d, x, y = first
    print("car%d first diff at window idx %d (frame A %s / B %s): %s" % (v, i, x["frame"], y["frame"], ", ".join(d)))
    for c in d:
        print("    %-12s A=%s B=%s" % (c, x[c], y[c]))
    st_a = [int(r["c1"]) - int(r["c0"]) for r in a]
    st_b = [int(r["c1"]) - int(r["c0"]) for r in b]
    print("    steer A distinct=%d nonzero=%d | B distinct=%d nonzero=%d" % (
        len(set(st_a)), sum(s != 0 for s in st_a), len(set(st_b)), sum(s != 0 for s in st_b)))
