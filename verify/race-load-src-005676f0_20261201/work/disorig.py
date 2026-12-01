import sys, pefile, capstone
pe = pefile.PE(r"C:\Users\maria\Desktop\Proyectos\Mashed\original\MASHED.exe.unpatched")
a = int(sys.argv[1], 16); n = int(sys.argv[2])
data = pe.get_memory_mapped_image()[a-0x400000:a-0x400000+n]
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
for i in md.disasm(data, a):
    print(f"{i.address:08x}: {i.mnemonic} {i.op_str}")
