# Direct E8 call sites to a target in MASHED.exe.unpatched .text (rel32 resolves to the target and capstone decodes a call
# there). Prints call rva and the containing hooks.csv function. py -3.12 xref_call.py <hextarget> [...]
import bisect, csv, struct, sys
from pathlib import Path
import capstone
ROOT = Path(__file__).resolve().parents[3]
b = Path(r"C:\Users\maria\Desktop\Proyectos\Mashed\original\MASHED.exe.unpatched").read_bytes()
fn = []
with open(ROOT / "hooks.csv", newline="", encoding="utf-8") as f:
    for r in csv.reader(f):
        try: fn.append((int(r[0], 16), r[1]))
        except Exception: pass
fn.sort(); starts = [x[0] for x in fn]
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
TEXT_LO, TEXT_HI = 0x1000, 0x1ca000   # file offsets of .text (file align = section align, base 0x400000)
for t in sys.argv[1:]:
    tv = int(t, 16)
    for off in range(TEXT_LO, TEXT_HI - 5):
        if b[off] != 0xE8: continue
        va = 0x400000 + off
        if va + 5 + struct.unpack_from("<i", b, off + 1)[0] != tv: continue
        ins = next(md.disasm(b[off:off + 5], va), None)
        if not ins or ins.mnemonic != "call": continue
        i = bisect.bisect_right(starts, va) - 1
        print(f"{tv:#010x} <- {va:#010x} in {fn[i][0]:#010x} {fn[i][1]}")
