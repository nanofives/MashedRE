# FIX-0055F800-CRASH-2: byte size of a function of the anchored image by linear disassembly (capstone): the end is the
# first ret / jmp after which no jump seen so far targets a higher address, and the next byte is 0x90 / 0xcc padding or
# the end of the run. A reading aid for the stop list, not a Ghidra function boundary.
#   py -3.12 fsize.py <exe> <va_hex> [...]
import struct, sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from capstone.x86 import X86_OP_IMM

exe = sys.argv[1]
b = open(exe, 'rb').read()
pe = struct.unpack_from('<I', b, 0x3c)[0]
nsec = struct.unpack_from('<H', b, pe + 6)[0]
opt = struct.unpack_from('<H', b, pe + 20)[0]
base = struct.unpack_from('<I', b, pe + 24 + 28)[0]
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True


def off_of(va):
    for i in range(nsec):
        s = pe + 24 + opt + 40 * i
        vsz, sva, rsz, raw = struct.unpack_from('<IIII', b, s + 8)
        if base + sva <= va < base + sva + rsz:
            return raw + va - base - sva
    raise SystemExit('va not in image')


for a in sys.argv[2:]:
    va = int(a, 16)
    o = off_of(va)
    far = va
    end = None
    for ins in md.disasm(b[o:o + 0x4000], va):
        if ins.group(1) or ins.group(7):  # jump / branch-relative
            for op in ins.operands:
                if op.type == X86_OP_IMM and va <= op.imm < va + 0x4000:
                    far = max(far, op.imm)
        if ins.mnemonic in ('ret', 'jmp') and ins.address >= far:
            nxt = b[o + (ins.address + ins.size - va)]
            if nxt in (0x90, 0xCC) or ins.mnemonic == 'ret':
                end = ins.address + ins.size
                break
    print('0x%08x %s' % (va, ('%d B (to 0x%08x)' % (end - va, end)) if end else 'end not found'))
