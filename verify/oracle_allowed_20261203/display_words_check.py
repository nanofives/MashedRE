"""ORACLE-ALLOWED-SET-62, L0 ask 2026-12-03 ~19:50: the resolution words alone (0x00911f80/8c, 0x00616028/2c, 0x00616114,
0x007d40b0/b4/b8, 0x007d4128), every checkpoint ckpt200..206, every scored run (k*, b_*) plus new ref2 and the TV-attached p4, vs new ref1.
Output: display_words_check.txt.   py -3.12 verify/oracle_allowed_20261203/display_words_check.py
"""
import struct, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "re" / "frida"))
import prov_compare as pc  # noqa: E402

W = [0x00911f80, 0x00911f8c, 0x00616028, 0x0061602c, 0x00616114, 0x007d40b0, 0x007d40b4, 0x007d40b8, 0x007d4128]
REF = Path("D:/MashedWT/RO-REF-NEWBOARD_data/ref1")
runs = sorted(d for d in Path("D:/MashedWT/ORACLE-ALLOWED-SET-62_data/orig").iterdir() if (d / "meta.json").exists() and d.name[0] in "kb")
runs += [Path("D:/MashedWT/RO-REF-NEWBOARD_data/ref2"), Path("D:/MashedWT/REF-REFRESH-ON-NEW-BOARD_data/p4")]
bad = 0
for r in runs:
    d = []
    for f in sorted(REF.glob("ckpt2*.data.bin")):
        g = r / f.name
        if not g.exists():
            continue
        a, b = f.read_bytes(), g.read_bytes()
        d += [f"{f.name[:7]}:{w:08x} {struct.unpack_from('<I', a, w - pc.DATA_LO)[0]:x}/{struct.unpack_from('<I', b, w - pc.DATA_LO)[0]:x}"
              for w in W if a[w - pc.DATA_LO:w - pc.DATA_LO + 4] != b[w - pc.DATA_LO:w - pc.DATA_LO + 4]]
    bad += bool(d)
    print(r.name, "SAME (9 words x 7 ckpts)" if not d else "DIFF " + "; ".join(d[:5]))
print(f"{len(runs)} runs, {bad} differ in a resolution word")
