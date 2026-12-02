"""L-120 (b): extract the XP DDK libc objects (libcmt.lib since CRT-MATH-FINAL-FORM) behind sin/cos (and their libc closure) and rename every
symbol they define to `<prefix><name>`, references included, so a VS2022 exe can link them beside its own CRT and call
the DDK bodies under the new names only.

    py -3.12 ddkcrt_rename.py <ddk.map of a DDK-linked exe that used the functions> <outdir> <member> [<member> ...]
    py -3.12 ddkcrt_rename.py - <outdir> --fixed <member> ...     # exactly the named members, no map needed

Closure: start from the named libc members; every undefined symbol that the DDK map resolves to another libc member
pulls that member in. Symbols defined by the closure are renamed; undefined symbols outside the closure (kernel32
imports) are left alone. Prints the member list, the renamed count and the remaining externals.

DDKOBJ-CRTMATH: `build()` is the importable form, used by ddkobj.py (`build --ddkcrt`). MATH_MEMBERS is the member
list cut at the error path (RESULT_DDKOBJ-SPIKE section 7): the six names it leaves undefined resolve in the VS2022 CRT.
"""
import pathlib
import re
import subprocess
import sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
import coffedit as CE  # noqa: E402

DDK = pathlib.Path(r"C:\Users\maria\Desktop\Proyectos\Mashed\tools\vc7ddk")
LIBC = DDK / "lib" / "wxp" / "i386" / "libc.lib"
# CRT-MATH-FINAL-FORM: the original links the multithread libcmt (libid: its __set_errno, __handle_qnan1/2, __umatherr
# at 0x004a842d / 0x004a8520 / 0x004a8573 / 0x004a8482 are identical to libcmt.lib fpexcept.obj, verify/libidentity_20261030);
# the single-thread libc versions are not in the image (crtmath_identity.py --locate). The members come from libcmt.lib.
LIBNAME = "libcmt.lib"
PREFIX = "_ddkcrt"
MATH_MEMBERS = ["sin.obj", "cos.obj", "87disp.obj", "common.obj", "genexcep.obj", "87except.obj", "fpctrl.obj"]
# CRT-MATH-FINAL-FORM (L-190 (1)): the members behind the original's CRT math entry points that a DDK object can call
# (crtmath_bind.tsv, byte identity by crtmath_identity.py) and their libc closure, cut at errno / _matherr / __fastflag /
# __fltused (VS2022, libcmt's errno is the _errno() function) and at the SSE2 dispatch flags (EXTRA_DATA below). 26 members.
MATH_MEMBERS += ["pow.obj", "pow_pentium4.obj", "powhlp.obj", "floor_pentium4.obj", "floor.obj", "frnd.obj", "acos.obj",
                 "asin.obj", "atan.obj", "atan_pentium4.obj", "atan_table.obj", "ieeemisc.obj", "hypot.obj", "sqrt.obj",
                 "ldexp.obj", "util.obj", "87tran.obj", "fpexcept.obj", "libm_error.obj"]
# Names the members reference but no member defines, renamed like the definitions and defined by `<out>/ddkcrt_data.obj`
# (writable). The original's CRT initializer 0x004a60a6 (table entry 0x005ea048) sets 0x008aa6a8 (___sse2_available) and
# 0x008aa6a4 (___use_sse2_mathfcns) to 1 (0x004a60eb..0x004a60f6) when CPUID.1:EDX bit 26 is set (test at 0x004a60da)
# and 0x004a6071 (_has_osfxsr_set) returns nonzero. The DDK libc's ___sse2_available_init (cpu_disp.obj) sets only
# ___sse2_available, so it is not linked. The exe is built /arch:SSE2 (mashedmod/build.bat), so on every CPU that runs it
# the original's init stores 1: the value is fixed at 1.
EXTRA_DATA = {"___use_sse2_mathfcns": 1, "___sse2_available": 1}


def build(out, start, mp=None, fixed=True, ddk=DDK, extra=None, rename=()):
    """Extract `start` (libc members) into `out`, rename what they define to PREFIX+name. Returns
    (members, defined names (undecorated by nothing: raw COFF names), externals left, objs paths).
    BIND-DDKCRT-ROUTE: `rename` names undefined externals that are renamed PREFIX+name too but defined by nothing here
    (the exe defines them: `__getptd` -> `_ddkcrt__getptd`, the shim in Match/PortTop_DdkCrt.cpp)."""
    out = pathlib.Path(out)
    libc = ddk / "lib" / "wxp" / "i386" / LIBNAME
    out.mkdir(parents=True, exist_ok=True)
    sym2mem = {}
    if mp is not None:
        for line in pathlib.Path(mp).read_text(errors="replace").splitlines():
            m = re.match(r"\s*[0-9a-fA-F]{4}:[0-9a-fA-F]{8}\s+(\S+)\s+[0-9a-fA-F]{8}\s+(?:f\s+)?(?:i\s+)?libc:(\S+\.obj)", line)
            if m:
                sym2mem[m.group(1)] = m.group(2)
    env = {"PATH": str(ddk / "bin"), "SystemRoot": r"C:\Windows"}
    lst = subprocess.run([str(ddk / "bin" / "lib.exe"), "/nologo", "/LIST", str(libc)], capture_output=True, text=True,
                         env=env).stdout.split()
    full = {pathlib.PureWindowsPath(x).name.lower(): x for x in lst}
    todo, have = list(start), {}
    while todo:
        mem = todo.pop()
        if mem.lower() in have:
            continue
        dst = out / mem
        subprocess.run([str(ddk / "bin" / "lib.exe"), "/nologo", f"/EXTRACT:{full[mem.lower()]}", f"/OUT:{dst}",
                        str(libc)], capture_output=True, text=True, env=env)
        co = CE.Coff.load(dst)
        have[mem.lower()] = (dst, co)
        for s in co.syms:
            if not fixed and s.sec == 0 and s.cls == CE.IMAGE_SYM_CLASS_EXTERNAL and s.value == 0 and s.name in sym2mem:
                todo.append(sym2mem[s.name])
    defined = set()
    for dst, co in have.values():
        for s in co.syms:
            if s.sec != 0 and s.cls == CE.IMAGE_SYM_CLASS_EXTERNAL and not s.name.startswith(("@feat", ".")):
                defined.add(s.name)
    remaining = set()
    for dst, co in have.values():
        for s in co.syms:
            if s.cls == CE.IMAGE_SYM_CLASS_EXTERNAL and (s.name in defined or (extra and s.name in extra) or s.name in rename):
                s.name = PREFIX + s.name
            elif s.cls == CE.IMAGE_SYM_CLASS_EXTERNAL and s.sec == 0 and s.value == 0:
                remaining.add(s.name)
        co.save(dst)
    objs = [d for d, _c in have.values()]
    if extra:
        used = {s.name for _d, co in have.values() for s in co.syms if s.name.startswith(PREFIX)}
        items = {PREFIX + n: v.to_bytes(4, "little") for n, v in extra.items() if PREFIX + n in used}
        if items:
            dobj = out / "ddkcrt_data.obj"
            CE.build_data_obj(dobj, items, writable=True)
            objs.append(dobj)
            defined |= set(extra)
    (out / "objs.rsp").write_text("\n".join('"' + str(d) + '"' for d in objs) + "\n")
    return sorted(have), defined, remaining, objs


def main():
    mp = None if sys.argv[1] == "-" else pathlib.Path(sys.argv[1])
    out = pathlib.Path(sys.argv[2])
    start = [x for x in sys.argv[3:] if not x.startswith("--")]
    fixed = "--fixed" in sys.argv   # take exactly the named members, no closure
    members, defined, remaining, _objs = build(out, start, mp, fixed)
    print("members:", " ".join(members))
    print("renamed definitions:", len(defined))
    print("externals left (resolve against the VS2022 link):", " ".join(sorted(remaining)))


if __name__ == "__main__":
    main()
