"""RO-AUDIOINIT-45D460-REACH-7: find a dword value in MASHED.exe.unpatched and print each hit as a VA (section table
read from the PE header), plus its section and the 8 dwords around it.
usage: py -3.12 find_dword.py 0x<value> [...]"""
import struct, sys
P = r'C:/Users/maria/Desktop/Proyectos/Mashed/original/MASHED.exe.unpatched'
b = open(P, 'rb').read()
pe = struct.unpack_from('<I', b, 0x3c)[0]
nsec = struct.unpack_from('<H', b, pe + 6)[0]
opt = struct.unpack_from('<H', b, pe + 20)[0]
base = struct.unpack_from('<I', b, pe + 24 + 28)[0]
secs = []
for i in range(nsec):
    o = pe + 24 + opt + i * 40
    name = b[o:o + 8].rstrip(b'\0').decode()
    vsz, va, rsz, raw = struct.unpack_from('<IIII', b, o + 8)
    secs.append((name, va + base, vsz, raw, rsz))
def f2va(off):
    for n, va, vsz, raw, rsz in secs:
        if raw <= off < raw + rsz:
            return n, va + off - raw
    return None, None
for v in sys.argv[1:]:
    needle = struct.pack('<I', int(v, 16))
    i = b.find(needle)
    while i != -1:
        n, va = f2va(i)
        around = ' '.join('%08x' % struct.unpack_from('<I', b, i + k * 4)[0] for k in range(-4, 4))
        print('%s at file 0x%x = va 0x%08x (%s)  [-4..+3]: %s' % (v, i, va or 0, n, around))
        i = b.find(needle, i + 1)
