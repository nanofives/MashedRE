"""ORACLE-ALLOWED-SET-62, L0 ask (2026-12-03 ~19:50): the resolution words 0x00616028/2c, 0x00616114 (block 0x00616000) and 0x007d40b0/b4/b8,
0x007d4128 (block 0x007d4000) are not in the allowed set, but their hash-only blocks are dropped wholesale by warp_normalize.tsv rows
MASK:crt-cookie 0x00616038, RULE:FILEPTR 0x00616110 (block 0x00616000) and RULE:HWND 0x007d4104 (block 0x007d4000). This compares those two
blocks word by word at every checkpoint (ckpt200..206), the masked words alone excluded, for every scored run vs new ref1, and lists any
differing word.     py -3.12 verify/oracle_allowed_20261203/display_blocks_check.py [run_dir ...]
"""
import struct, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "re" / "frida"))
import prov_compare as pc  # noqa: E402
REF = Path("D:/MashedWT/RO-REF-NEWBOARD_data/ref1")
BLK = (0x00616000, 0x007d4000)
skip = set(pc.MASKED_LIST)
runs = [Path(a) for a in sys.argv[1:]] or sorted(d for d in Path("D:/MashedWT/ORACLE-ALLOWED-SET-62_data/orig").iterdir()
                                                   if (d / "meta.json").exists() and d.name[0] in "kb")
bad = 0
for r in runs:
    diffs = []
    for f in sorted(REF.glob("ckpt2*.data.bin")):
        g = r / f.name
        if not g.exists():
            continue
        a, b = f.read_bytes(), g.read_bytes()
        for blk in BLK:
            for w in range(blk, blk + 0x400, 4):
                if w in skip:
                    continue
                o = w - pc.DATA_LO
                x, y = struct.unpack_from("<I", a, o)[0], struct.unpack_from("<I", b, o)[0]
                if x != y:
                    diffs.append(f"{f.name[:7]}:{w:08x} ref {x:x} run {y:x}")
    bad += bool(diffs)
    print(f"{r.name}\t{'SAME' if not diffs else 'DIFF ' + '; '.join(diffs[:6])}")
print(f"{len(runs)} runs, {bad} with a difference in blocks 0x00616000 / 0x007d4000 outside the masked words")
