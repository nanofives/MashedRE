"""Byte scan of MASHED.exe.unpatched: E8/E9 rel32 sites and absolute dword references to each target rva.
Reports each site and the containing function from re/console/pc_funcs.csv (start, size)."""
import bisect, csv, struct, sys
exe, funcs_csv = sys.argv[1], sys.argv[2]
targets = [int(x, 16) for x in sys.argv[3:]]
b = open(exe, "rb").read()
pe = struct.unpack_from("<I", b, 0x3c)[0]
nsec = struct.unpack_from("<H", b, pe + 6)[0]
optsz = struct.unpack_from("<H", b, pe + 20)[0]
base = struct.unpack_from("<I", b, pe + 24 + 28)[0]
secs = []
for i in range(nsec):
    o = pe + 24 + optsz + 40 * i
    name = b[o:o + 8].rstrip(b"\0").decode()
    vsz, va, rsz, raw = struct.unpack_from("<IIII", b, o + 8)
    secs.append((name, base + va, vsz, raw, rsz))
fs = []
for r in csv.reader(open(funcs_csv)):
    if r and r[0].startswith("0x"):
        fs.append((int(r[0], 16), int(r[2])))
fs.sort(); starts = [f[0] for f in fs]
def owner(a):
    i = bisect.bisect_right(starts, a) - 1
    if i >= 0 and fs[i][0] <= a < fs[i][0] + fs[i][1]:
        return "0x%08x" % fs[i][0]
    return "?"
for t in targets:
    hits = []
    for name, va, vsz, raw, rsz in secs:
        d = b[raw:raw + rsz]
        for off in range(len(d) - 4):
            a = va + off
            if name == ".text" and d[off] in (0xE8, 0xE9) and off + 5 <= len(d):
                if (a + 5 + struct.unpack_from("<i", d, off + 1)[0]) & 0xffffffff == t:
                    hits.append("%s 0x%08x in %s" % ("call" if d[off] == 0xE8 else "jmp", a, owner(a)))
            if struct.unpack_from("<I", d, off)[0] == t:
                hits.append("abs %s 0x%08x in %s" % (name, a, owner(a) if name == ".text" else "-"))
    print("0x%08x: %d refs: %s" % (t, len(hits), "; ".join(hits)))
