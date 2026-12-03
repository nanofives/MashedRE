"""STANDIN-CLASS-25 rule 56a: read the port-side display words from an arm's checkpoint dumps.

usage: py -3.12 verify/raceload_20261203/standin25/portwords.py <arm dir> [<arm dir> ...]
ckptNN.data.bin = the .data image from 0x005ea000 (re/frida/prov_compare.py:74). Prints the dword at 0x00911f80,
0x00911f8c, 0x00616028 and 0x007d40b0 for every checkpoint present. Gate (L0, rule 56a): 0x007d40b0 = 0x780;
0x00911f80 is recorded only (port reads 0x9, RO-PORT-BOARDWORD-911F80).
"""
import pathlib
import struct
import sys

BASE = 0x005ea000
ADDRS = (0x00911f80, 0x00911f8c, 0x00616028, 0x007d40b0)

for d in sys.argv[1:]:
    run = pathlib.Path(d)
    for f in sorted(run.glob('ckpt*.data.bin')):
        b = f.read_bytes()
        vals = []
        for a in ADDRS:
            o = a - BASE
            vals.append('0x%08x=%s' % (a, hex(struct.unpack_from('<I', b, o)[0]) if o + 4 <= len(b) else 'n/a'))
        print(run.name, f.name, ' '.join(vals))
