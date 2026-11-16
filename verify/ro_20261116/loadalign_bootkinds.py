# RO-EXE-ARM-LOADALIGN: per return address and kind (0 timeGetTime/GetTickCount, 1 QPC) of an original run's
# calllog_boot.bin, counted per return address (detorig.py --call-log-boot; 64-byte records [N, kind, esp[0..13]], re/frida/detorig_calllog.py).
#   py -3.12 verify/ro_20261116/loadalign_bootkinds.py <run dir>
import struct, sys
from collections import Counter
from pathlib import Path

d = Path(sys.argv[1])
b = (d / "calllog_boot.bin").read_bytes()
c = Counter()
for i in range(0, len(b) - 63, 64):
    r = struct.unpack_from("<16I", b, i)
    c[(r[1], r[2])] += 1
tot = Counter()
for (k, ra), n in sorted(c.items(), key=lambda x: -x[1]):
    tot[k] += n
    print(f"{n:5d}  kind {k}  ret 0x{ra:08x}")
print("totals by kind:", dict(tot), "records", len(b) // 64)
