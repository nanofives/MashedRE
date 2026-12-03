import sys, pefile, capstone
exe = r"C:\Users\maria\Desktop\Proyectos\Mashed\original\MASHED.exe.unpatched"
p = pefile.PE(exe, fast_load=True)
base = p.OPTIONAL_HEADER.ImageBase
start, end = 0x00404320, 0x00404650
code = p.get_data(start - base, end - start)
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
ins = list(md.disasm(code, start))
rets = [i for i in ins if i.mnemonic == "ret"]
print("insns", len(ins), "ret sites", [hex(i.address) for i in rets])
targets = {}
for i in ins:
    if i.mnemonic.startswith("j") and i.op_str.startswith("0x"):
        targets.setdefault(int(i.op_str, 16), []).append(i.address)
for i in ins:
    if i.address >= 0x00404620:
        print(hex(i.address), i.bytes.hex(), i.mnemonic, i.op_str,
              "<- " + ",".join(hex(a) for a in targets.get(i.address, [])) if i.address in targets else "")
