# objdis.py <src.c> [tc]: compile with match.py's compiler and print each function's disassembly
import sys, pathlib, re
WT = pathlib.Path(r"C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\RACE-LOAD-SRC-005676F0")
sys.path.insert(0, str(WT / "re/tools/match"))
import match, capstone
src = pathlib.Path(sys.argv[1])
tc = sys.argv[2] if len(sys.argv) > 2 else "ddk"
flags = re.search(r"//\s*FLAGS:\s*(.*)", src.read_text()).group(1).strip()
obj = match.compile_obj(src, flags, toolchain=tc)
secs, syms = match.coff(obj)
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
for s in syms:
    if s["sec"] > 0 and s["type"] == 0x20:
        code, _, name, _ = match.function_from_obj(secs, syms, s["name"])
        print("==", name)
        for i in md.disasm(code, 0):
            print(f"   {i.mnemonic} {i.op_str}")
