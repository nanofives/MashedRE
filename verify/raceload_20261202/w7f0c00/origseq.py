# Original-side main-thread clock calls from the install to the first tick (detorig.py --call-log-boot, calllog_boot.bin:
# 64-byte records [N, kind (0 timeGetTime/GetTickCount, 1 QPC), esp[0..13]]). Prints one TSV row per call: N, kind,
# qpc ordinal, return address, the next 4 stack dwords inside MASHED.exe .text (a stack scan, not an unwound backtrace).
# py -3.12 origseq.py RUN_DIR
import struct, sys
from pathlib import Path
b = (Path(sys.argv[1]) / "calllog_boot.bin").read_bytes()
print("N\tkind\tqpc_ordinal\tret\tframes")
q = 0
for i in range(len(b) // 64):
    r = struct.unpack_from("<16I", b, i * 64)
    st = [x for x in r[2:] if 0x401000 <= x < 0x5cc000]
    if r[1] == 1: q += 1
    print(f"{r[0]}\t{'qpc' if r[1] == 1 else 'tgt'}\t{q if r[1] == 1 else ''}\t{st[0]:#010x}\t" + " ".join(f"{x:#010x}" for x in st[1:5]) if st else f"{r[0]}\t{r[1]}\t\t-\t-")
