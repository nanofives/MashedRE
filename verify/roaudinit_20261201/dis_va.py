"""RO-AUDIOINIT-45D460-REACH-7: capstone listing of MASHED.exe.unpatched from a VA (file bytes, .text), up to the first
ret / n instructions. Byte-anchored (memory capstone-sweep-stops-at-bad-byte: a listing is read from its anchor, never resynced).
usage: py -3.12 dis_va.py 0x<va> [max_insns]"""
import struct, sys
import capstone
P = r'C:/Users/maria/Desktop/Proyectos/Mashed/original/MASHED.exe.unpatched'
b = open(P, 'rb').read()
pe = struct.unpack_from('<I', b, 0x3c)[0]
nsec = struct.unpack_from('<H', b, pe + 6)[0]
opt = struct.unpack_from('<H', b, pe + 20)[0]
base = struct.unpack_from('<I', b, pe + 24 + 28)[0]
va0 = int(sys.argv[1], 16)
nmax = int(sys.argv[2]) if len(sys.argv) > 2 else 200
off = None
for i in range(nsec):
    o = pe + 24 + opt + i * 40
    vsz, va, rsz, raw = struct.unpack_from('<IIII', b, o + 8)
    if va + base <= va0 < va + base + rsz:
        off = raw + va0 - (va + base)
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
n = 0
for ins in md.disasm(b[off:off + 0x2000], va0):
    print('%08x  %-24s %s %s' % (ins.address, ins.bytes.hex(), ins.mnemonic, ins.op_str))
    n += 1
    if ins.mnemonic.startswith('ret') or n >= nmax:
        break
