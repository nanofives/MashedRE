"""BIND-DDKCRT-ROUTE (run 59): the `ddkcrt` binder route's link step. It builds the library of XP DDK libcmt.lib members
that both exe links (VS2022 default build, mashedmod/build.bat; object build, re/tools/ddkobj/ddkobj.py) carry, so a
caller bound by a `ddkcrt` rule runs the original's own CRT body (the libcmt object the original links), not the VS2022 CRT.

    py -3.12 re/tools/bind/ddkcrt_lib.py --out mashedmod/build/ddkcrt_exe       # build.bat runs this before the exe link
    py -3.12 re/tools/bind/ddkcrt_lib.py --check                                # rules + identity only, no output

Rule (re/tools/bind/state/<profile>/rules.tsv or state/_shared/rules.tsv):
    ddkcrt  <rva>  <member>  <symbol>      e.g.  ddkcrt  005c229b  rand.obj  _rand
The binder plans the rva ('reuse', 'ddkcrt' + <symbol>, 'ddkcrt:<member>:<symbol>'), so a caller wrapper's
`#define FUN_<rva> ddkcrt_rand` (or an extra_def for a source that names the CRT function) calls `_ddkcrt_rand`.

What this step does, per run:
 1. every `ddkcrt` rule of every profile (one member list for the exe, whichever profile asked);
 2. identity: the member's symbol bytes against original/MASHED.exe.unpatched at the rva, relocation fields masked
    (re/tools/ddkobj/mathprobe/crtmath_identity.py compare). A rule that is not IDENTICAL fails the step: the route binds
    only the original's own bytes;
 3. extract exactly the named members from tools/vc7ddk libcmt.lib (no closure) and rename every symbol they define, and
    the shim names below, to `_ddkcrt<name>` (ddkcrt_rename.build), so the VS2022 CRT is never shadowed;
 4. every external the members still leave undefined must be a shim name (defined by the exe) or resolve in the VS2022
    link; a member that references a shim name it is not listed for fails (the shim models only what that member reads);
 5. SafeSEH: a member that registers an SEH handler fails; the others get @feat.00 = 1 (as ddkobj.py does for its own
    renamed CRT objects), then `lib /OUT:ddkcrt_exe.lib` (DDK lib.exe). A library member is pulled only when an exe
    object references one of its names.

Shim names (defined in mashedmod/src/mashed_re/Match/PortTop_DdkCrt.cpp, L-126 provisional, never C4):
    __getptd   rand.obj reads and writes only [__getptd() + 0x14] (_holdrand; rand.obj _rand +0x05 / +0x14, _srand +0x09).
"""
import argparse
import json
import pathlib
import subprocess
import sys

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(ROOT / "re" / "tools" / "ddkobj"))
sys.path.insert(0, str(ROOT / "re" / "tools" / "ddkobj" / "mathprobe"))
import coffedit as CE  # noqa: E402
import ddkcrt_rename as DCR  # noqa: E402

STATE = HERE / "state"
# shim name -> the members whose reads of it the shim models (see the module docstring)
SHIMS = {"__getptd": {"rand.obj"}}
LIBNAME = "ddkcrt_exe.lib"


def rules():
    """[(rva int, member, symbol, rules.tsv path:line)] of every `ddkcrt` line under state/ (shared and every profile)."""
    out = []
    for p in sorted(STATE.glob("*/rules.tsv")):
        for n, l in enumerate(p.read_text(encoding="utf-8").splitlines(), 1):
            if l.startswith("ddkcrt\t"):
                f = l.split("\t")
                if len(f) != 4:
                    raise SystemExit(f"{p}:{n}: ddkcrt takes 3 fields")
                out.append((int(f[1].strip(), 16), f[2].strip(), f[3].strip(), f"{p.relative_to(ROOT).as_posix()}:{n}"))
    return out


def identity(rva, member, symbol, work):
    """(verdict, first differing offset, bytes) of the member's symbol against the original at rva (relocs masked)."""
    import crtmath_identity as CMI
    return CMI.compare(CMI.extract(member, work), symbol, rva)


def c_name(symbol):
    """COFF name `_rand` -> renamed `_ddkcrt_rand` -> the C identifier a cdecl caller writes: `ddkcrt_rand`."""
    return (DCR.PREFIX + symbol)[1:]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default=str(ROOT / "mashedmod" / "build" / "ddkcrt_exe"))
    ap.add_argument("--check", action="store_true", help="rules and identity only, write nothing")
    a = ap.parse_args()
    out = pathlib.Path(a.out)
    rs = rules()
    work = out.parent / "ddkcrt_identity"
    rep = {"rules": [], "members": [], "renamed": [], "externals_left": [], "lib": None}
    bad = 0
    for rva, mem, sym, where in rs:
        v, at, n = identity(rva, mem, sym, work)
        rep["rules"].append({"rva": f"0x{rva:08x}", "member": mem, "symbol": sym, "c_name": c_name(sym), "rule": where,
                             "verdict": v, "bytes": n, "first_diff": at})
        print(f"[ddkcrt] 0x{rva:08x} {mem}:{sym} -> {c_name(sym)}: {v} ({n} B{'' if at is None else f', first diff +{at:#x}'}) [{where}]")
        bad += v != "IDENTICAL"
    if bad:
        print(f"[ddkcrt] FATAL {bad} rule(s) not IDENTICAL to the original: the route binds only the original's bytes")
        return 1
    members = sorted({m for _r, m, _s, _w in rs}, key=str.lower)
    if a.check or not members:
        print(f"[ddkcrt] {len(rs)} rule(s), members {members or 'none'}{' (check only)' if a.check else ''}")
        return 0
    if out.exists():
        for p in out.iterdir():
            p.unlink()
    got, defined, left, objs = DCR.build(out, members, None, True, rename=tuple(SHIMS))
    shim_used = {}
    for o in objs:
        co = CE.Coff.load(o)
        if any(s.name.startswith(("__except_handler", "___except_handler")) for s in co.syms) \
                or any(x.name == ".sxdata" for x in co.sections):
            print(f"[ddkcrt] FATAL {pathlib.Path(o).name} registers an SEH handler (unmarked SafeSEH)")
            return 1
        for s in co.syms:
            if s.cls == CE.IMAGE_SYM_CLASS_EXTERNAL and s.sec == 0 and s.name.startswith(DCR.PREFIX) \
                    and s.name[len(DCR.PREFIX):] in SHIMS:
                shim_used.setdefault(s.name[len(DCR.PREFIX):], set()).add(pathlib.Path(o).name.lower())
        if not any(s.name == "@feat.00" for s in co.syms):
            co.add_symbol("@feat.00", 1, CE.IMAGE_SYM_ABSOLUTE, 0, CE.IMAGE_SYM_CLASS_STATIC)
            co.save(o)
    for shim, mems in shim_used.items():
        extra = mems - SHIMS[shim]
        if extra:
            print(f"[ddkcrt] FATAL shim {shim} is referenced by {sorted(extra)}: the shim models only {sorted(SHIMS[shim])}")
            return 1
    env = {"PATH": str(DCR.DDK / "bin"), "SystemRoot": r"C:\Windows"}
    lib = out / LIBNAME
    r = subprocess.run([str(DCR.DDK / "bin" / "lib.exe"), "/nologo", f"/OUT:{lib}"] + [str(o) for o in objs],
                       capture_output=True, text=True, env=env)
    if r.returncode or not lib.exists():
        print(f"[ddkcrt] FATAL lib.exe rc={r.returncode}: {r.stdout}{r.stderr}")
        return 1
    rep.update(members=got, renamed=sorted(defined), externals_left=sorted(left), lib=str(lib),
               shims={k: sorted(v) for k, v in shim_used.items()})
    (out / "ddkcrt_exe.json").write_text(json.dumps(rep, indent=1) + "\n")
    print(f"[ddkcrt] {lib.name}: members {got}, renamed {sorted(DCR.PREFIX + d for d in defined)}, shims "
          f"{ {k: sorted(v) for k, v in shim_used.items()} }, externals left (VS2022 link) {sorted(left) or 'none'}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
