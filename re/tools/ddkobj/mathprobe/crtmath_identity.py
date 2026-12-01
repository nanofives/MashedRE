"""CRT-MATH-FINAL-FORM (L-120 final form, L-190 (1)): byte identity of the original's CRT math entry points against the
XP DDK libcmt.lib members that ddkobj.py links (renamed `_ddkcrt<name>`) for DDK-object callers.

    py -3.12 crtmath_identity.py [--out <tsv>] [--scan]

For every row of crtmath_bind.tsv (rva, symbol, member) the member is extracted from the DDK libcmt.lib, the symbol's bytes
(symbol value to the next external symbol of its section, or the section end; static labels inside an asm
routine do not end it) are compared with the original image
(original/MASHED.exe.unpatched) at the rva, relocation fields masked on both sides (the 4 bytes of each obj relocation).
Verdicts: IDENTICAL (every unmasked byte equal), DIFFERENT (first differing offset printed), MISSING (symbol not in
member). --scan also compares every function of every listed member against every rva, to name an rva whose symbol is
not known (prints the hits).
"""
import argparse
import pathlib
import subprocess
import sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
sys.path.insert(0, str(HERE.parents[1] / "match"))
import coffedit as CE  # noqa: E402
import match as M  # noqa: E402
from ddkcrt_rename import DDK, LIBNAME  # noqa: E402

TABLE = HERE / "crtmath_bind.tsv"


def load_table(path=TABLE):
    rows = []
    for line in pathlib.Path(path).read_text().splitlines():
        if not line.strip() or line.startswith(("#", "rva")):
            continue
        f = line.split("\t")
        rows.append({"rva": int(f[0], 16), "symbol": f[1], "member": f[2], "note": f[3] if len(f) > 3 else ""})
    return rows


def extract(member, out):
    libc = DDK / "lib" / "wxp" / "i386" / LIBNAME
    env = {"PATH": str(DDK / "bin"), "SystemRoot": r"C:\Windows"}
    lst = subprocess.run([str(DDK / "bin" / "lib.exe"), "/nologo", "/LIST", str(libc)], capture_output=True, text=True,
                         env=env).stdout.split()
    full = {pathlib.PureWindowsPath(x).name.lower(): x for x in lst}
    pathlib.Path(out).mkdir(parents=True, exist_ok=True)
    dst = pathlib.Path(out) / member
    if not dst.exists():
        subprocess.run([str(DDK / "bin" / "lib.exe"), "/nologo", f"/EXTRACT:{full[member.lower()]}", f"/OUT:{dst}",
                        str(libc)], capture_output=True, text=True, env=env, check=True)
    return CE.Coff.load(dst)


def func_bytes(co, sym):
    sec = co.section(sym.sec)
    starts = sorted({s.value for s in co.syms if s.sec == sym.sec and s.value > sym.value
                     and s.cls == CE.IMAGE_SYM_CLASS_EXTERNAL})
    end = starts[0] if starts else len(sec.data)
    mask = set()
    for off, _si, _typ in sec.relocs:
        if sym.value <= off < end:
            mask.update(range(off - sym.value, off - sym.value + 4))
    return sec.data[sym.value:end], mask


def compare(co, symname, rva):
    s = next((x for x in co.syms if x.name == symname and x.sec > 0), None)
    if s is None:
        return "MISSING", None, 0
    data, mask = func_bytes(co, s)
    orig = M.original_bytes(rva, len(data))
    for i, (a, b) in enumerate(zip(data, orig)):
        if i not in mask and a != b:
            return "DIFFERENT", i, len(data)
    return "IDENTICAL", None, len(data)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out")
    ap.add_argument("--scan", action="store_true")
    ap.add_argument("--members", help="comma list of libc members for --scan (default: the table's)")
    ap.add_argument("--locate", help="tsv out: every external code symbol of ddkcrt_rename.MATH_MEMBERS, located by its "
                    "masked bytes in the original .text (all hits)")
    ap.add_argument("--work", default=str(HERE.parents[3] / "mashedmod" / "build" / "ddkobj" / "ddkcrt_identity"))
    a = ap.parse_args()
    work = pathlib.Path(a.work)
    work.mkdir(parents=True, exist_ok=True)
    rows = load_table()
    lines = ["rva\tsymbol\tmember\tverdict\tbytes\tfirst_diff"]
    for r in rows:
        co = extract(r["member"], work)
        v, at, n = compare(co, r["symbol"], r["rva"])
        lines.append(f"0x{r['rva']:08x}\t{r['symbol']}\t{r['member']}\t{v}\t{n}\t{'' if at is None else hex(at)}")
        print(lines[-1])
    if a.scan:
        members = a.members.split(",") if a.members else sorted({r["member"] for r in rows})
        for r in rows:
            for m in members:
                co = extract(m, work)
                for s in co.syms:
                    if s.sec > 0 and s.cls == CE.IMAGE_SYM_CLASS_EXTERNAL and co.section(s.sec).flags & 0x20:
                        v, _at, n = compare(co, s.name, r["rva"])
                        if v == "IDENTICAL" and n >= 8:
                            print(f"scan 0x{r['rva']:08x} == {m}:{s.name} ({n} B)")
    if a.out:
        pathlib.Path(a.out).write_text("\n".join(lines) + "\n")
    if a.locate:
        locate(work, a.locate)


def locate(work, out):
    import ddkcrt_rename as DCR
    p = M.pe()
    text = next(s for s in p.sections if s.Name.startswith(b".text"))
    tdata, tbase = text.get_data(), p.OPTIONAL_HEADER.ImageBase + text.VirtualAddress
    lines = ["member\tsymbol\tbytes\thits"]
    for m in DCR.MATH_MEMBERS:
        co = extract(m, work)
        for s in co.syms:
            if not (s.sec > 0 and s.cls == CE.IMAGE_SYM_CLASS_EXTERNAL and co.section(s.sec).flags & 0x20):
                continue
            data, mask = func_bytes(co, s)
            best, cur = (0, 0), None     # anchor: the longest unmasked run
            for i in range(len(data) + 1):
                if i < len(data) and i not in mask:
                    cur = i if cur is None else cur
                elif cur is not None:
                    best = max(best, (i - cur, cur))
                    cur = None
            ln, st = best
            hits = []
            if ln >= 6:
                j = tdata.find(data[st:st + ln])
                while j >= 0:
                    base = j - st
                    if base >= 0 and all(k in mask or tdata[base + k] == data[k] for k in range(len(data))):
                        hits.append(f"0x{tbase + base:08x}")
                    j = tdata.find(data[st:st + ln], j + 1)
            lines.append(f"{m}\t{s.name}\t{len(data)}\t{','.join(hits) if hits else ('none' if ln >= 6 else 'anchor<6')}")
    pathlib.Path(out).write_text("\n".join(lines) + "\n")
    found = sum(1 for x in lines[1:] if x.split("\t")[3].startswith("0x"))
    print(f"locate: {found} of {len(lines) - 1} code symbols found byte-identical in the original .text")


if __name__ == "__main__":
    main()
