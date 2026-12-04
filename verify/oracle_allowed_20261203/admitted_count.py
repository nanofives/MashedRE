"""ORACLE-ALLOWED-SET-62: admitted total as each reader of re/match/ADMITTED.tsv sees it (no single report script exists).
    py -3.12 verify/oracle_allowed_20261203/admitted_count.py
Readers: re/tools/match/prov_drop.py admitted_rvas(), re/tools/rw_tail_recount.py tsv(), re/tools/bind/porttop_bind.py (line 283 reader,
which skips '#' lines and keeps rows starting 0x, and line 1664 reader, rows starting 0x).
"""
import csv, importlib.util, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
A = ROOT / "re" / "match" / "ADMITTED.tsv"


def load(name, rel):
    s = importlib.util.spec_from_file_location(name, ROOT / rel)
    m = importlib.util.module_from_spec(s)
    sys.argv = [rel]
    s.loader.exec_module(m)
    return m


pd = load("prov_drop", "re/tools/match/prov_drop.py")
n1 = pd.admitted_rvas(A)
lines = (l for l in open(A, encoding="utf-8", newline="") if not l.startswith("#"))
n2 = {int(r["rva"], 16) for r in csv.DictReader(lines, delimiter="\t")}          # rw_tail_recount.tsv()
n3 = set()
with open(A, encoding="utf-8") as f:                                               # porttop_bind.py:283
    for r in csv.reader((l for l in f if not l.startswith("#")), delimiter="\t"):
        if r and r[0].startswith("0x"):
            n3.add(int(r[0], 16))
n4 = {int(l.split("\t")[0], 16) for l in open(A, encoding="utf-8") if l.startswith("0x")}  # porttop_bind.py:1664
for k, s in (("prov_drop.admitted_rvas", n1), ("rw_tail_recount.tsv", n2), ("porttop_bind:283", n3), ("porttop_bind:1664", n4)):
    print(f"{k}\t{len(s)}\t0x00407be0 {'IN' if 0x00407be0 in s else 'out'}")
