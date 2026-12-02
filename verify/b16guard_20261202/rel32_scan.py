"""B16-GUARD-SECTION-CLASS: exe-level scan for code that reaches 0x0042b8b0 / 0x0042b8c0 through a hard-coded address.
Disassembles every executable section of the exe (capstone, linear sweep per function from the map, else per section)
and lists: call/jmp rel32 whose target is one of the RVAs, and any instruction with the RVA as an immediate or as an
absolute memory operand. Each hit is named from the linker map (nearest public symbol at or below it).
usage: py -3.12 rel32_scan.py <exe> <map> [<out.tsv>]"""
import bisect, re, sys
import capstone, pefile

exe, mp = sys.argv[1], sys.argv[2]
out = sys.argv[3] if len(sys.argv) > 3 else None
TARGETS = {0x0042B8B0, 0x0042B8C0, 0x0042D5A0}

pe = pefile.PE(exe, fast_load=True)
base = pe.OPTIONAL_HEADER.ImageBase
syms = []
for line in open(mp, errors="replace"):
    m = re.match(r"\s*[0-9a-fA-F]{4}:[0-9a-fA-F]{8}\s+(\S+)\s+([0-9a-fA-F]{8})\s+(f?)\s*(\S*)", line)
    if m:
        syms.append((int(m.group(2), 16), m.group(1), m.group(4)))
syms.sort()
addrs = [a for a, _, _ in syms]


def name(va):
    i = bisect.bisect_right(addrs, va) - 1
    return f"{syms[i][1]}+0x{va - syms[i][0]:X} ({syms[i][2]})" if i >= 0 else "?"


md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
md.detail = False
rows = []
for s in pe.sections:
    if not s.Characteristics & 0x20000000:   # IMAGE_SCN_MEM_EXECUTE
        continue
    data = s.get_data()
    va0 = base + s.VirtualAddress
    # raw byte patterns (no disassembly sync needed): E8/E9 rel32 to a target, and the 4-byte little-endian VA
    for i in range(len(data) - 5):
        op = data[i]
        if op in (0xE8, 0xE9):
            t = (va0 + i + 5 + int.from_bytes(data[i + 1:i + 5], "little", signed=True)) & 0xFFFFFFFF
            if t in TARGETS:
                rows.append((va0 + i, f"{'call' if op == 0xE8 else 'jmp'} rel32 -> 0x{t:08X}", name(va0 + i)))
    for t in TARGETS:
        pat = t.to_bytes(4, "little")
        j = data.find(pat)
        while j >= 0:
            # decode the instruction that holds the bytes (try starts up to 7 bytes back)
            ins = ""
            for k in range(1, 8):
                st = j - k
                if st < 0:
                    break
                d = list(md.disasm(data[st:st + 15], va0 + st, count=1))
                if d and d[0].size >= k + 4 and st + d[0].size >= j + 4:
                    ins = f"{d[0].mnemonic} {d[0].op_str}"
                    break
            rows.append((va0 + j, f"imm/abs 0x{t:08X}: {ins or 'data bytes'}", name(va0 + j)))
            j = data.find(pat, j + 1)
rows.sort()
lines = [f"0x{va:08X}\t{what}\t{who}" for va, what, who in rows]
print(f"{exe}: {len(rows)} hits in executable sections")
print("\n".join(lines))
if out:
    open(out, "w").write("va\tkind\tfunction (map)\n" + "\n".join(lines) + "\n")
