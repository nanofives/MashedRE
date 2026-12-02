"""RACE-TICK-SRC-00454A20 RULE 26 classes for every function pointer of 0x0045be90's record table (base 0x005f99c0,
stride 0x40, 9 records, count at 0x005f9bd8), from census arm s1 on ref1 (prov.json counters + snaps).
Window = anchor -> first race tick = counts at the 2nd entry of 0x004111c0 (tick 301) minus counts at its 1st entry (N 3633 =
the race anchor). A = called in that window; B = called only after it; C = 0 calls on the arm; M = called only before the
anchor. 0x0045b350 (1-byte RET, bound C4 RwInitNullStub) carries no counter.
    py -3.12 classify_454a20.py > slot_table_classes.tsv"""
import json
D = "D:/MashedWT/RACE-TICK-SRC-00454A20_data/"
p = json.load(open(D + "census/s1/prov.json"))
rvas = [int(r["rva"], 16) for r in p["rows"]]
tot = {int(r["rva"], 16): r for r in p["rows"]}
s1 = dict(zip(rvas, p["snaps"]["0x004111c0:enter#1"]["counts"]))
s2 = dict(zip(rvas, p["snaps"]["0x004111c0:enter#2"]["counts"]))
slots = [l.rstrip("\n").split("\t") for l in open(D + "slot_table.tsv")][1:]
print("slot\trec\toff\ttarget\tto_anchor\twindow\ttotal\tclass")
cls = {}
for slot, rec, off, t in slots:
    v = int(t, 16)
    if v not in tot:
        print(f"{slot}\t{rec}\t{off}\t{t}\t-\t-\t-\tbound-no-counter"); continue
    a, w, n = s1[v], s2[v] - s1[v], tot[v]["calls_total"]
    c = "A" if w > 0 else ("B" if n > s2[v] else ("C" if n == 0 else "M"))
    cls[v] = c
    print(f"{slot}\t{rec}\t{off}\t{t}\t{a}\t{w}\t{n}\t{c}")
from collections import Counter
print("# distinct targets by class:", dict(Counter(cls.values())), "| A:", " ".join("0x%08x" % k for k, c in sorted(cls.items()) if c == "A"))
