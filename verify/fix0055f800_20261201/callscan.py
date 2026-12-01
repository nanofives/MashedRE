# FIX-0055F800-CRASH-2: every E8 rel32 call, E9 rel32 jump and absolute dword reference to a target VA in the .text
# of original\MASHED.exe.unpatched (the anchored image). py -3.12 callscan.py <exe> <target_va_hex>
import struct, sys

exe, tgt = sys.argv[1], int(sys.argv[2], 16)
b = open(exe, 'rb').read()
pe = struct.unpack_from('<I', b, 0x3c)[0]
nsec = struct.unpack_from('<H', b, pe + 6)[0]
opt = struct.unpack_from('<H', b, pe + 20)[0]
base = struct.unpack_from('<I', b, pe + 24 + 28)[0]
sec = pe + 24 + opt
for i in range(nsec):
    s = sec + 40 * i
    name = b[s:s + 8].rstrip(b'\0').decode()
    vsz, va, rsz, raw = struct.unpack_from('<IIII', b, s + 8)
    data = b[raw:raw + rsz]
    for off in range(len(data) - 4):
        here = base + va + off
        if name == '.text' and data[off] in (0xE8, 0xE9) and off + 5 <= len(data):
            rel = struct.unpack_from('<i', data, off + 1)[0]
            if here + 5 + rel == tgt:
                print('%s %s at 0x%08x' % (name, 'call' if data[off] == 0xE8 else 'jmp', here))
        if struct.unpack_from('<I', data, off)[0] == tgt:
            print('%s dword ref at 0x%08x' % (name, here))
