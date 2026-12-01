import sys, pathlib
sys.path.insert(0, r"C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\RACE-LOAD-SRC-00567350\re\tools\match")
import match, capstone
a = int(sys.argv[1], 16); n = int(sys.argv[2])
b = match.original_bytes(a, n)
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
for i in md.disasm(b, a):
    print(f"{i.address:08x}  {i.mnemonic} {i.op_str}")
