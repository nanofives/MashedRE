# ORACLE-ALLOWED-SET-62 (run 63): every .text instruction of MASHED.exe.unpatched whose memory displacement or immediate
# falls in one of the given VA ranges, with the containing function when the Ghidra fact cache knows it.
# Linear capstone sweep (re-synced at each function start from log/ghidra_funcfacts.jsonl when present).
#   py -3.12 verify/oracle_allowed_20261203/absrange_scan.py LO:HI [LO:HI ...] [--exe PATH] [--out FILE]
# Output columns: insn_va  kind(store|load|imm|lea)  operand_va  function  text
import argparse, bisect, json, pathlib, sys

import capstone
import pefile
from capstone import x86

ap = argparse.ArgumentParser()
ap.add_argument("ranges", nargs="+")
ap.add_argument("--exe", default=r"C:\Users\maria\Desktop\Proyectos\Mashed\original\MASHED.exe.unpatched")
ap.add_argument("--facts", default=r"C:\Users\maria\Desktop\Proyectos\Mashed\log\ghidra_funcfacts.jsonl")
ap.add_argument("--out", default="")
a = ap.parse_args()
rng = [tuple(int(x, 16) for x in r.split(":")) for r in a.ranges]

pe = pefile.PE(a.exe)
text = next(s for s in pe.sections if s.Name.startswith(b".text"))
base = pe.OPTIONAL_HEADER.ImageBase + text.VirtualAddress
code = text.get_data()

starts, names = [], {}
fp = pathlib.Path(a.facts)
if fp.is_file():
    for ln in fp.read_text(encoding="utf-8", errors="replace").splitlines():
        try:
            d = json.loads(ln)
        except ValueError:
            continue
        ent = d.get("entry") or d.get("addr") or d.get("va")
        if ent is None:
            continue
        v = int(ent, 16) if isinstance(ent, str) else int(ent)
        starts.append(v)
        names[v] = d.get("name", "")
starts.sort()


def fn_of(va):
    i = bisect.bisect_right(starts, va) - 1
    return f"{starts[i]:#010x} {names.get(starts[i], '')}" if i >= 0 else "?"


md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
md.detail = True
md.skipdata = True
inr = lambda v: any(lo <= v < hi for lo, hi in rng)
out = []
for ins in md.disasm(code, base):
    if ins.id == 0:
        continue
    for k, op in enumerate(ins.operands):
        v = None
        if op.type == x86.X86_OP_MEM and op.mem.base == 0 or op.type == x86.X86_OP_MEM and op.mem.disp & 0xffffffff >= 0x00400000:
            v = op.mem.disp & 0xffffffff
            if ins.mnemonic == "lea":
                kind = "lea"
            else:
                kind = "store" if (op.access & capstone.CS_AC_WRITE) else "load"
        elif op.type == x86.X86_OP_IMM:
            v = op.imm & 0xffffffff
            kind = "imm"
        if v is not None and inr(v):
            out.append(f"{ins.address:#010x}\t{kind}\t{v:#010x}\t{fn_of(ins.address)}\t{ins.mnemonic} {ins.op_str}")
txt = "\n".join(out) + "\n"
if a.out:
    pathlib.Path(a.out).write_text(txt, encoding="utf-8")
print(txt if len(out) < 400 else txt[:20000] + f"\n... {len(out)} hits")
