# Absolute-operand references to a VA in MASHED.exe.unpatched .text: capstone decode of each instruction holding the
# 4-byte immediate/displacement, kept only when the decode at some start in [hit-8, hit) ends past the hit and its
# operand string carries the VA. Prints rva, instruction, and the containing hooks.csv function (largest start <= rva).
# py -3.12 xref_abs.py <hexva> [<hexva> ...]
import csv, struct, sys
from pathlib import Path
import capstone
ROOT = Path(__file__).resolve().parents[3]
img = (ROOT / "original" / "MASHED.exe.unpatched")
if not img.exists():
    img = Path(r"C:\Users\maria\Desktop\Proyectos\Mashed\original\MASHED.exe.unpatched")
b = img.read_bytes()
pe = struct.unpack_from("<I", b, 0x3c)[0]
nsec = struct.unpack_from("<H", b, pe + 6)[0]
opt = struct.unpack_from("<H", b, pe + 20)[0]
base = struct.unpack_from("<I", b, pe + 24 + 28)[0]
secs = []
for i in range(nsec):
    o = pe + 24 + opt + 40 * i
    name = b[o:o + 8].rstrip(b"\0").decode()
    vs, va, rs, ro = struct.unpack_from("<IIII", b, o + 8)
    secs.append((name, va, vs, ro, rs))
fn = []
with open(ROOT / "hooks.csv", newline="", encoding="utf-8") as f:
    for r in csv.reader(f):
        try: fn.append((int(r[0], 16), r[1]))
        except Exception: pass
fn.sort()
def owner(v):
    import bisect
    i = bisect.bisect_right([x[0] for x in fn], v) - 1
    return f"{fn[i][0]:#010x} {fn[i][1]}" if i >= 0 else "?"
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
for t in sys.argv[1:]:
    tv = int(t, 16)
    pat = struct.pack("<I", tv)
    name, va, vs, ro, rs = [s for s in secs if s[0] == ".text"][0]
    text = b[ro:ro + rs]
    i = text.find(pat)
    while i >= 0:
        best = None
        for s in range(max(0, i - 8), i):
            ins = next(md.disasm(text[s:s + 16], base + va + s), None)
            if ins and s + ins.size >= i + 4 and f"{tv:#x}" in ins.op_str:
                best = ins; break
        if best:
            print(f"{best.address:#010x}  {best.mnemonic} {best.op_str}   in {owner(best.address)}")
        i = text.find(pat, i + 1)
