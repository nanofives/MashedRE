# compile a candidate (scratchpad cand file) and print our disassembly with the original side by side (difflib)
import sys, pathlib, difflib, re
WT = pathlib.Path(r"C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\RACE-LOAD-SRC-005676F0")
sys.path.insert(0, str(WT / "re/tools/match"))
import match, capstone
src = pathlib.Path(sys.argv[1]); tc = match.file_toolchain(src.read_text())
flags = re.search(r"//\s*FLAGS:\s*(.*)", src.read_text()).group(1).strip()
obj = match.compile_obj(src, flags, toolchain=tc)
secs, syms = match.coff(obj)
code, relocs, name, local = match.function_from_obj(secs, syms, "_FUN_005676f0")
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
ours = [f"{i.mnemonic} {i.op_str}" for i in md.disasm(code, 0)]
orig = [f"{i.mnemonic} {i.op_str}" for i in md.disasm(match.original_bytes(0x5676f0, 1289), 0x5676f0)]
norm = lambda s: re.sub(r"0x[0-9a-f]{3,}", "J", s) if s.startswith("j") else s
if "--ours" in sys.argv:
    print("\n".join(ours)); sys.exit()
sm = difflib.SequenceMatcher(None, [norm(x) for x in ours], [norm(x) for x in orig], autojunk=False)
for tag, a0, a1, b0, b1 in sm.get_opcodes():
    if tag == "equal":
        print(f"  = {a1-a0} equal"); continue
    for k in range(max(a1-a0, b1-b0)):
        l = ours[a0+k] if a0+k < a1 else ""; r = orig[b0+k] if b0+k < b1 else ""
        print(f"  ! {l:46} | {r}")
