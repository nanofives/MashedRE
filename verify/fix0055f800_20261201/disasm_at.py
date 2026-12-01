# FIX-0055F800-CRASH-2: disassemble N bytes at a VA of the anchored image (capstone, x86-32), from the byte before the
# VA (to show the previous function's tail / padding).  py -3.12 disasm_at.py <exe> <va_hex> [nbytes]
import struct, sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

exe, va = sys.argv[1], int(sys.argv[2], 16)
nb = int(sys.argv[3]) if len(sys.argv) > 3 else 96
b = open(exe, 'rb').read()
pe = struct.unpack_from('<I', b, 0x3c)[0]
nsec = struct.unpack_from('<H', b, pe + 6)[0]
opt = struct.unpack_from('<H', b, pe + 20)[0]
base = struct.unpack_from('<I', b, pe + 24 + 28)[0]
for i in range(nsec):
    s = pe + 24 + opt + 40 * i
    vsz, sva, rsz, raw = struct.unpack_from('<IIII', b, s + 8)
    if base + sva <= va < base + sva + rsz:
        off = raw + va - base - sva
        print('prev bytes:', b[off - 8:off].hex(' '))
        for ins in Cs(CS_ARCH_X86, CS_MODE_32).disasm(b[off:off + nb], va):
            print('0x%08x  %-24s %s %s' % (ins.address, ins.bytes.hex(' '), ins.mnemonic, ins.op_str))
        break
