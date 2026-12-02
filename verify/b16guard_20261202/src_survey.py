"""B16 priority 1 survey: (1) every mashedmod/src line at a git ref that uses 0x0042b8b0 / 0x0042b8c0 outside a // comment;
(2) every dword equal to either RVA in the anchored original image's non-code sections (a pointer table the port could call
through). usage: py -3.12 src_survey.py <ref>"""
import re, subprocess, sys
import pefile
ref = sys.argv[1]
pat = re.compile(r"0x0*42b8[bc]0", re.I)
out = subprocess.run(["git", "grep", "-n", "-i", "-E", "0x0*42b8[bc]0", ref, "--", "mashedmod/src"],
                     capture_output=True, text=True, errors="replace").stdout.splitlines()
print("== source uses (outside // comments)")
for l in out:
    _, path, ln, text = l.split(":", 3)
    code = text.split("//", 1)[0]
    in_block_comment = code.lstrip().startswith(("/*", "*"))
    if pat.search(code) and not in_block_comment:
        print(f"{path}:{ln}: {text.strip()[:170]}")
print("== original image dwords (non-executable sections)")
pe = pefile.PE(r"C:\Users\maria\Desktop\Proyectos\Mashed\original\MASHED.exe.unpatched", fast_load=True)
for s in pe.sections:
    if s.Characteristics & 0x20000000:
        continue
    d = s.get_data()
    for t in (0x0042B8B0, 0x0042B8C0):
        b = t.to_bytes(4, "little")
        j = d.find(b)
        while j >= 0:
            print(f"  {s.Name.rstrip(bytes(1)).decode()} 0x{0x400000 + s.VirtualAddress + j:08X} holds 0x{t:08X}")
            j = d.find(b, j + 1)
print("== original image code: call rel32 / imm32 to the RVAs (callers inside the original)")
for s in pe.sections:
    if not s.Characteristics & 0x20000000:
        continue
    d = s.get_data(); va0 = 0x400000 + s.VirtualAddress; n = 0
    for i in range(len(d) - 5):
        if d[i] in (0xE8, 0xE9):
            t = (va0 + i + 5 + int.from_bytes(d[i + 1:i + 5], "little", signed=True)) & 0xFFFFFFFF
            if t in (0x0042B8B0, 0x0042B8C0):
                n += 1
    print(f"  {s.Name.rstrip(bytes(1)).decode()}: {n} call/jmp rel32 sites")
