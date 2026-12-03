"""PAD-FIRST-LINK-LAYOUT (run 63): compare two clean build folders (before / after) of the same head.
    py -3.12 verify/raceload_20261203/padfirst/layout_compare.py <before build dir> <after build dir> [out.md]
For the default VS2022 exe (mashedmod/build/mashed_re.exe + .map): section table and every map symbol address, equal or not,
plus the PE bytes with the link timestamp and checksum masked. For the object exe (mashedmod/build/ddkobj/mashed_re_ddk.exe +
.map): section table, the B17 pad (g_b17_low_arena_pad) range, the exe image below the pad, the untrapped original range
0x00401000..pad start, and the ddkobj summary line (IDENTICAL / DIFFERENT / refusals)."""
import hashlib, json, pathlib, re, struct, sys

PAD = "_g_b17_low_arena_pad"
LO = 0x00401000


def sections(exe):
    d = exe.read_bytes()
    pe = struct.unpack_from("<I", d, 0x3C)[0]
    n = struct.unpack_from("<H", d, pe + 6)[0]
    opt = struct.unpack_from("<H", d, pe + 20)[0]
    base = struct.unpack_from("<I", d, pe + 52)[0]
    out = []
    for i in range(n):
        o = pe + 24 + opt + 40 * i
        out.append((d[o:o + 8].rstrip(b"\0").decode(), base + struct.unpack_from("<I", d, o + 12)[0],
                    struct.unpack_from("<I", d, o + 8)[0], struct.unpack_from("<I", d, o + 36)[0]))
    return d, pe, out


def masked_sha(d, pe):
    b = bytearray(d)
    b[pe + 8:pe + 12] = b"\0\0\0\0"            # TimeDateStamp
    b[pe + 24 + 64:pe + 24 + 68] = b"\0\0\0\0"  # CheckSum
    # debug directory timestamps and the PDB GUID/age also change per link: mask every RSDS record and the debug dir
    for m in re.finditer(rb"RSDS", b):
        b[m.start():m.start() + 24] = b"\0" * 24
    dd_rva, dd_sz = struct.unpack_from("<II", b, pe + 24 + 96 + 8 * 6)
    if dd_rva:
        _, _, secs = sections(bytes(d))
        base = struct.unpack_from("<I", d, pe + 52)[0]
        for name, va, vs, ch in secs:
            if va - base <= dd_rva < va - base + vs:
                o = pe + 24 + struct.unpack_from("<H", d, pe + 20)[0]
                for i in range(len(secs)):
                    so = o + 40 * i
                    if struct.unpack_from("<I", d, so + 12)[0] == va - base:
                        raw = struct.unpack_from("<I", d, so + 20)[0] + dd_rva - (va - base)
                        for k in range(dd_sz // 28):
                            b[raw + 28 * k + 4:raw + 28 * k + 8] = b"\0\0\0\0"
    return hashlib.sha256(bytes(b)).hexdigest()


def mapsyms(mp):
    s = {}
    for line in mp.read_text(errors="replace").splitlines():
        m = re.match(r"\s*[0-9a-fA-F]{4}:[0-9a-fA-F]{8}\s+(\S+)\s+([0-9a-fA-F]{8})\s", line)
        if m:
            s.setdefault(m.group(1), int(m.group(2), 16))
    return s


def summary(build):
    log = build.parent / "ddkobj"
    p = build / "ddkobj" / "ddkobj_summary.json"
    return json.loads(p.read_text()) if p.exists() else None


def main():
    a, b = pathlib.Path(sys.argv[1]), pathlib.Path(sys.argv[2])
    lines = [f"# layout compare: before {a} / after {b}", ""]
    lines.append("## default VS2022 exe (mashedmod/build/mashed_re.exe)")
    da, pa, sa = sections(a / "mashed_re.exe")
    db, pb, sb = sections(b / "mashed_re.exe")
    lines.append(f"section tables equal: {sa == sb}")
    for s in sb:
        lines.append(f"  {s[0]:8s} 0x{s[1]:08x} vsize 0x{s[2]:08x} chars 0x{s[3]:08x}")
    ma, mb = mapsyms(a / "mashed_re.map"), mapsyms(b / "mashed_re.map")
    diff = [k for k in set(ma) | set(mb) if ma.get(k) != mb.get(k)]
    lines.append(f"map symbols: before {len(ma)}, after {len(mb)}, differing addresses or presence: {len(diff)}")
    lines += [f"  {k}: {ma.get(k)} -> {mb.get(k)}" for k in sorted(diff)[:20]]
    lines.append(f"PE bytes with timestamp/checksum/debug-id masked: before {masked_sha(da, pa)[:16]} after {masked_sha(db, pb)[:16]}"
                 f" equal: {masked_sha(da, pa) == masked_sha(db, pb)}")
    lines.append(f"  {PAD}: before 0x{ma.get(PAD, 0):08x} after 0x{mb.get(PAD, 0):08x}")
    for tag, d in (("before", a), ("after", b)):
        exe = d / "ddkobj" / "mashed_re_ddk.exe"
        lines += ["", f"## object exe, {tag} ({exe})"]
        _, _, ss = sections(exe)
        for s in ss:
            lines.append(f"  {s[0]:8s} 0x{s[1]:08x}..0x{s[1] + s[2] - 1:08x} chars 0x{s[3]:08x}")
        pad = mapsyms(d / "ddkobj" / "mashed_re_ddk.map")[PAD]
        plo = (pad + 0xFFF) & ~0xFFF
        sec = next((s[0] for s in ss if s[1] <= pad < s[1] + s[2]), "?")
        below = max((s[1] + s[2] for s in ss if s[1] < pad), default=0)
        lines.append(f"pad 0x{pad:08x}..0x{pad + 0xA00000 - 1:08x} in {sec}; exe image below the pad ends 0x{below - 1:08x}")
        lines.append("untrapped original range below the pad: " +
                     (f"0x{LO:08x}..0x{plo - 1:08x} ({(plo - LO) >> 12} pages)" if plo > LO else
                      f"none (pad starts 0x{plo:08x}, 0x{LO - plo:x} bytes below 0x{LO:08x})"))
        sm = summary(d)
        if sm:
            lines.append("ddkobj summary: " + json.dumps({k: sm[k] for k in sm if k in (
                "identical", "different", "not_in_map", "functions", "units_linked", "refusals")}))
    sa_, sb_ = summary(a), summary(b)
    if sa_ and sb_:
        da_, db_ = set(sa_.get("different_rvas", [])), set(sb_.get("different_rvas", []))
        lines += ["", f"DIFFERENT rvas: before {len(da_)}, after {len(db_)}; only before {sorted(da_ - db_)}; "
                      f"only after {sorted(db_ - da_)}",
                  f"dual_body_rvas equal: {sa_.get('dual_body_rvas') == sb_.get('dual_body_rvas')}"]
    text = "\n".join(lines) + "\n"
    if len(sys.argv) > 3:
        pathlib.Path(sys.argv[3]).write_text(text)
    print(text)


main()
