"""DDKOBJ variant of mashed_re.exe (DDKOBJ-SPIKE, 2026-11-11).

Links the XP DDK objects of byte-matched sources (re/match/**/<rva>.c, the certified bytes) into a second exe in place
of the VS2022 compile of the same text. The default build is not touched: this tool reads the default build's
objects (mashedmod/build/obj/exe, link.rsp) and writes everything under its own --out directory.

    py -3.12 re/tools/ddkobj/ddkobj.py build [--units 0x00492370,0x00443300 | --units all | --units-file f]
                                             [--out mashedmod/build/ddkobj] [--link] [--keep-going]
    py -3.12 re/tools/ddkobj/ddkobj.py check  [--out ...]     # post-link byte check vs MASHED.exe.unpatched

How one unit (one re/match source F, included by the exe wrapper W) is substituted:
  1. F is compiled by the DDK exactly as match.py does (cl 13.00.9176, /c /Gy + F's // FLAGS:, clean env, as C).
  2. Symbol rewrite in that DDK object (coffedit.py):
     - the MATCH function's definition takes the exe name W gives it (`#define FUN_x Orig_x` -> _Orig_x, decoration
       kept); other external definitions in F get a `__ddk<rva>` suffix so they cannot collide with W's copies;
     - each undefined name that W #defines to an exe symbol is renamed to it (the wrapper's own binding, verbatim);
     - each MGLOBAL / MGLOBALA name becomes `__ddkabs_<addr>`, an absolute symbol (ddk_abs.obj) at the original
       address, which the exe maps through g_b17_low_arena_pad, exactly as the VS2022 wrapper's (*(T*)addr) does;
     - everything else (CRT helpers, /GS cookie, __real@ literals, names W does not rename) is left alone.
  3. W's VS2022 object is copied and edited: its definition of the exe name is renamed `<name>__vs` (dead code that
     /OPT:REF drops) and every relocation in W that pointed at it is repointed to a new undefined symbol of the exe
     name, so W's own callers reach the DDK body as well. Static wrapper targets cannot be reached from another
     object: they are promoted to externals under a unique name when W still emits them (never inlined away).
  4. The variant link response = the default link.rsp with W's object replaced by the edited copy, plus the DDK
     objects and ddk_abs.obj. The link line is the default one plus /NODEFAULTLIB:libc.lib (DDK objects carry
     /DEFAULTLIB:LIBC) and the variant output names.
"""
from __future__ import annotations

import argparse
import collections
import csv
import hashlib
import json
import os
import pathlib
import re
import shutil
import struct
import subprocess
import sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parent / "match"))
import coffedit as CE  # noqa: E402
import match as M      # noqa: E402

ROOT = HERE.parents[2]
MOD = ROOT / "mashedmod"
SRC = MOD / "src" / "mashed_re"
BUILD = MOD / "build"
DEF_OBJ = BUILD / "obj" / "exe"
BINDINGS = ROOT / "verify" / "porttop_20261108" / "BINDINGS.tsv"
PROVISIONAL = ROOT / "re" / "match" / "PROVISIONAL.tsv"
VCVARS = r"C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars32.bat"

INC_RE = re.compile(r'^\s*#\s*include\s+"([./\\]*re[/\\]match[/\\][^"]+\.c)"', re.M)
DEF_RE = re.compile(r"^\s*#\s*define\s+([A-Za-z_]\w*)\s+([A-Za-z_]\w*)\s*(?://.*)?$")
DEFABS_RE = re.compile(r"^\s*#\s*define\s+([A-Za-z_]\w*)\s+\(.*0x(00[4-9a-fA-F][0-9a-fA-F]{5})u?.*\)\s*(?://.*)?$")
UNDEF_RE = re.compile(r"^\s*#\s*undef\s+([A-Za-z_]\w*)")
MATCH_RE = re.compile(r"^\s*//\s*MATCH:\s*(?:MASHED\.exe\s+)?0x([0-9a-fA-F]+)\s+(\S+)", re.M)
FLAGS_RE = re.compile(r"^\s*//\s*FLAGS:\s*(.+?)\s*$", re.M)
LANG_RE = re.compile(r"^\s*//\s*LANG\s+(\S+)", re.M)
TC_RE = re.compile(r"^\s*//\s*TOOLCHAIN\s+(\S+)", re.M)
MGLOBAL_RE = re.compile(r"^\s*MGLOBAL\s*\(\s*(.+?)\s*,\s*([A-Za-z_]\w*)\s*,\s*(0x[0-9a-fA-F]+)\s*\)", re.M)
MGLOBALA_RE = re.compile(r"^\s*MGLOBALA\s*\(\s*(.+?)\s*,\s*([A-Za-z_]\w*)\s*,\s*[^,]+,\s*(0x[0-9a-fA-F]+)\s*\)", re.M)


# ------------------------------------------------------------------ inventory
_COND_RE = re.compile(r"^\s*#\s*(ifdef|ifndef|if|elif|else|endif|define|undef)\b\s*(.*)$")


def _eval_if(expr: str, defined: set) -> bool:
    e = re.sub(r"/\*.*?\*/|//.*$", "", expr).strip()
    e = re.sub(r"defined\s*\(\s*(\w+)\s*\)|defined\s+(\w+)",
               lambda m: "1" if (m.group(1) or m.group(2)) in defined else "0", e)
    e = e.replace("&&", " and ").replace("||", " or ").replace("!", " not ")
    e = re.sub(r"\b[A-Za-z_]\w*\b", lambda m: m.group(0) if m.group(0) in ("and", "or", "not") else
               ("1" if m.group(0) in defined else "0"), e)
    try:
        return bool(eval(e, {"__builtins__": {}}))
    except Exception:
        return True


def active_lines(txt: str, defined: set):
    """The lines of txt that a C preprocessor keeps, given the macro names in `defined` (a #define in the text adds to
    it). Only #if/#ifdef/#ifndef/#elif/#else/#endif and defined()/name truth; good enough for wrappers and sources."""
    defined = set(defined)
    stack = []   # (this branch active, some branch already taken, parent active)
    active = True
    for line in txt.splitlines():
        m = _COND_RE.match(line)
        if m:
            kw, rest = m.group(1), m.group(2)
            if kw in ("ifdef", "ifndef", "if"):
                if kw == "ifdef":
                    c = rest.split()[0] in defined if rest.split() else False
                elif kw == "ifndef":
                    c = rest.split()[0] not in defined if rest.split() else True
                else:
                    c = _eval_if(rest, defined)
                stack.append((active and c, c, active))
                active = active and c
                continue
            if kw == "elif" and stack:
                a, taken, parent = stack.pop()
                c = (not taken) and _eval_if(rest, defined)
                stack.append((parent and c, taken or c, parent))
                active = parent and c
                continue
            if kw == "else" and stack:
                a, taken, parent = stack.pop()
                stack.append((parent and not taken, True, parent))
                active = parent and not taken
                continue
            if kw == "endif" and stack:
                _a, _t, parent = stack.pop()
                active = parent
                continue
            if active and kw == "define" and rest.split():
                defined.add(re.match(r"\w+", rest).group(0))
            if active and kw == "undef" and rest.split():
                defined.discard(rest.split()[0])
        if active:
            yield line


def wrapper_lang_defs(wpath: pathlib.Path, extra=()):
    """Macros the default VS2022 build defines for an exe TU: cl compiles a .c by its extension as C, so a C unit
    (BIND-CUNCLEAN-AS-C, Match/PortTop_<rva>.c) and the source it includes are read without __cplusplus."""
    d = {"MASHED_STANDALONE", "_MSC_VER", "_WIN32"} | set(extra)
    if wpath.suffix.lower() != ".c":
        d.add("__cplusplus")
    return d


def exe_wrappers():
    """[(wrapper path, [(source path, defines-in-effect dict)])] for every exe TU that includes a re/match source."""
    rsp = [l.strip().strip('"') for l in (MOD / "exe_sources.rsp").read_text().splitlines() if l.strip()]
    # DDKOBJ_EXTRA_WRAPPERS (os.pathsep list of absolute paths): extra exe TUs, used only by `selftest` fixtures
    rsp += [x for x in os.environ.get("DDKOBJ_EXTRA_WRAPPERS", "").split(os.pathsep) if x.strip()]
    out = []
    for rel in rsp:
        p = SRC / rel
        if not p.exists() or p.suffix.lower() not in (".cpp", ".c"):
            continue
        txt = p.read_text(encoding="utf-8", errors="replace")
        if "re/match/" not in txt and "re\\match\\" not in txt:
            continue
        defs, incs, ptrabs, kconst = {}, [], {}, {}
        for line in active_lines(txt, wrapper_lang_defs(p)):
            if re.match(r"^\s*#\s*define\s+MGLOBALA?\s*\(", line):
                # DDKOBJ-CELLS: a wrapper MGLOBAL / MGLOBALA in the preamble's own original-address form binds every
                # global where the DDK object's absolute symbols put it, so it is accepted. Any other form (a cell
                # indirection MATCH_CELL_##n, a lookup function) binds the source's globals elsewhere: a DDK object
                # cannot follow it, so the unit is refused
                if MGLOBAL_ENUM_RE.match(line):
                    # DDKOBJ-ADDR-REGISTERED: the C-unit preamble form (`enum { mglobal_##n }`, each name then a
                    # `#define n (*(T *)0x00yyyyyyu)`). Accepted per unit only when every source MGLOBAL name is bound
                    # at the source's own address (checked against the source in main_build)
                    defs["@mglobal_enum"] = line.strip()
                elif not MGLOBAL_ADDR_RE.match(line):
                    defs["@mglobal"] = line.strip()
                continue
            m = DEF_RE.match(line)
            if m:
                defs[m.group(1)] = m.group(2)
                continue
            m = DEFQ_RE.match(line)
            if m:   # `#define FUN_x ::Ns::Name`: a C++ function, resolved through the default build's map
                defs[m.group(1)] = "@cxx:" + m.group(2).lstrip(":")
                continue
            m = DEFFN_RE.match(line)
            if m:   # `#define FUN_x(a, b) Target((a), (T)(b))`: same arguments in the same order -> Target
                tgt = fnlike_target(m.group(2), m.group(3))
                if tgt:
                    defs[m.group(1)] = tgt
                    continue
            m = DEFABS_RE.match(line)
            if m:   # `#define FUN_x ((T)0x00xxxxxxu)`: the port calls the original address (arena) directly
                defs[m.group(1)] = "@abs:" + m.group(2)
                continue
            m = PTRABS_RE.match(line)
            if m:   # `static auto* const p = reinterpret_cast<T>(0x00xxxxxx);` then `#define FUN_x p`
                ptrabs[m.group(1)] = m.group(2)
                continue
            m = KCONST_RE.match(line)
            if m:   # `static const std::uintptr_t k_005d757c = 0x005d757cu;` (an address a data #define names)
                kconst[m.group(1)] = int(m.group(2), 16)
            m = DEFANY_RE.match(line)
            if m:   # DDKOBJ-TRAIN: a #define none of the forms above parses (RESULT_DDKOBJ-SPIKE section 10 item 9)
                defs[m.group(1)] = classify_unparsed_define(m.group(1), m.group(2), kconst, line.strip())
                continue
            m = UNDEF_RE.match(line)
            if m:
                defs.pop(m.group(1), None)
                continue
            m = INC_RE.match(line)
            if m:
                snap = {k: ("@abs:" + ptrabs[v] if v in ptrabs else v) for k, v in defs.items()}
                incs.append(((p.parent / m.group(1)).resolve(), snap))
        if incs:
            out.append((p, rel, incs))
    return out


# DDKOBJ-TRAIN (RESULT_DDKOBJ-SPIKE section 10 items 1 and 9): a wrapper #define that none of DEF_RE / DEFQ_RE /
# DEFFN_RE / DEFABS_RE / PTRABS_RE parses is no longer skipped. Before 2026-11-11 such a line was ignored, and a DDK
# object reference to its name fell through to the suffix address or the cross-wrapper binding, which is a guess.
# Classes (value stored in the wrapper's defines, under the name):
#   @samedata          a data name `<x>_<addr8>` whose body names exactly that address (directly or through a
#                      `static const ... k = 0x...;` constant): the absolute binding the tool already uses. OK.
#   @portdata:<line>   a data name `<x>_<addr8>` whose body names no original address (a port cell, a function call,
#                      a port table): the DDK object cannot follow it. The unit is refused like MGLOBAL / MATCH_CELL.
#   @unparsed:<line>   anything else. When a DDK object references the name, the object build FAILS.
# A name nobody references (MATCH_PORT, SSC_REC, say(...)) costs nothing: the check runs per referenced symbol.
# DDKOBJ-CELLS: the preamble's original-address MGLOBAL / MGLOBALA (re/match/*: `static T &n = *(T *)(a)`,
# `static T (&n)[N] = *(T (*)[N])(a)`), whitespace-insensitive. Only these two exact forms are accepted.
MGLOBAL_ADDR_RE = re.compile(
    r"^\s*#\s*define\s+(?:MGLOBAL\s*\(\s*T\s*,\s*n\s*,\s*a\s*\)\s+static\s+T\s*&\s*n\s*=\s*\*\s*\(\s*T\s*\*\s*\)\s*\(\s*a\s*\)"
    r"|MGLOBALA\s*\(\s*T\s*,\s*n\s*,\s*N\s*,\s*a\s*\)\s+static\s+T\s*\(\s*&\s*n\s*\)\s*\[\s*N\s*\]\s*=\s*\*\s*\(\s*T\s*\(\s*\*\s*\)\s*\[\s*N\s*\]\s*\)\s*\(\s*a\s*\))"
    r"\s*(?://.*)?$")
# DDKOBJ-ADDR-REGISTERED: `#define MGLOBAL(T, n, a) enum { mglobal_##n }` / `#define MGLOBALA(T, n, N, a) enum { mglobala_##n }`
MGLOBAL_ENUM_RE = re.compile(
    r"^\s*#\s*define\s+(?:MGLOBAL\s*\(\s*T\s*,\s*n\s*,\s*a\s*\)\s+enum\s*\{\s*mglobal_\s*##\s*n\s*\}"
    r"|MGLOBALA\s*\(\s*T\s*,\s*n\s*,\s*N\s*,\s*a\s*\)\s+enum\s*\{\s*mglobala_\s*##\s*n\s*\})\s*(?://.*)?$")
DEFANY_RE = re.compile(r"^\s*#\s*define\s+([A-Za-z_]\w*)(.*)$")
_FNADDR_RE = re.compile(r"^(?:thunk_)?FUN_[0-9a-fA-F]{8}$")
_STATICDAT_RE = re.compile(r"^DAT_[0-9a-fA-F]{8}$")   # DDKOBJ-STATIC-GLOBALS: a file-static original global


def mglobal_enum_mismatch(defs: dict, globs: dict):
    """Source MGLOBAL names the enum-form wrapper does not bind at the source's address ([] = accepted)."""
    bad = []
    for n, a in sorted(globs.items()):
        v = defs.get(n, "")
        if not (v.startswith("@abs:") and int(v[5:], 16) == a):
            bad.append(f"{n}@0x{a:08x}->{v or 'no #define'}")
    return bad


def fnaddr_target(defmap, target: str):
    """The one decorated exe definition of `target` (a C or C++ function name), or None."""
    hits = [n for n in (("_" + target),) if n in defmap]
    if not hits:
        hits = [n for n in defmap if n.startswith(("_" + target + "@", "@" + target + "@", "?" + target + "@@"))]
    return hits[0] if len(hits) == 1 else None
KCONST_RE = re.compile(r"^\s*static\s+const\s+[\w:]+\s+([A-Za-z_]\w*)\s*=\s*0x(00[4-9a-fA-F][0-9a-fA-F]{5})u?\s*;")
_ADDR_RE = re.compile(r"\b0x(00[4-9a-fA-F][0-9a-fA-F]{5})u?\b")
_DATA_NAME_RE = re.compile(r"^(?!FUN_|thunk_)[A-Za-z_]\w*_([0-9a-fA-F]{8})$")


def classify_unparsed_define(name: str, body: str, kconst: dict, line: str) -> str:
    m = _DATA_NAME_RE.match(name)
    if m and not body.startswith("("):   # object-like data define (a function-like one starts with its params)
        own = int(m.group(1), 16)
        addrs = {int(a, 16) for a in _ADDR_RE.findall(body)}
        addrs |= {v for k, v in kconst.items() if re.search(r"\b" + re.escape(k) + r"\b", body)}
        if addrs == {own}:
            return "@samedata"
        if not addrs:
            return "@portdata:" + line
    return "@unparsed:" + line


DEFQ_RE = re.compile(r"^\s*#\s*define\s+([A-Za-z_]\w*)\s+((?:::)?[A-Za-z_]\w*(?:::[A-Za-z_]\w*)+)\s*(?://.*)?$")
DEFFN_RE = re.compile(r"^\s*#\s*define\s+([A-Za-z_]\w*)\(([^)]*)\)\s+(.+?)\s*(?://.*)?$")
PTRABS_RE = re.compile(r"^\s*static\s+.*\bconst\s+([A-Za-z_]\w*)\s*=\s*reinterpret_cast<.*>\s*\(\s*0x(00[4-9a-fA-F][0-9a-fA-F]{5})u?\s*\)\s*;")
_TYPEWORDS = {"void", "int", "unsigned", "signed", "char", "short", "long", "float", "double", "const", "std",
              "uint8_t", "uint16_t", "uint32_t", "int8_t", "int16_t", "int32_t", "uintptr_t", "reinterpret_cast",
              "static_cast", "bool", "__cdecl", "__stdcall", "__fastcall"}


_WSTATIC_RE = re.compile(r"^static[^=;(]*?[\s*&]([A-Za-z_]\w*)\s*\(")


def wrapper_statics(wpath: pathlib.Path):
    """Names of static functions the wrapper defines (exe view): DDK objects may bind to them (promoted later)."""
    txt = wpath.read_text(encoding="utf-8", errors="replace")
    return {m.group(1) for line in active_lines(txt, wrapper_lang_defs(wpath))
            for m in [_WSTATIC_RE.match(line)] if m}


def fnlike_target(params: str, body: str):
    """`Target(args)` when the macro body calls one function with the macro's parameters in order (casts allowed)."""
    ps = [x.strip() for x in params.split(",") if x.strip()]
    # DDKOBJ-TRAIN: `#define FUN_x(a, ...) T(a)` (Match/PortTop_004039c0.cpp: the source pushes 3 arguments, the exe
    # body takes 1). The named parameters must still appear in order. The variadic tail is dropped or forwarded
    # (__VA_ARGS__). Safe only for a caller-cleans call: the DDK reference keeps its decoration (`_x` for cdecl), so a
    # stdcall reference (`_x@N`) does not resolve against a cdecl exe body and the unit is refused as unbindable.
    if ps and ps[-1] == "...":
        ps = ps[:-1]
        body = body.replace("__VA_ARGS__", "")
    m = None
    for mm in re.finditer(r"([A-Za-z_]\w*)\s*\(", body):
        if mm.group(1) not in _TYPEWORDS:
            m = mm
            break
    if m is None:
        return None
    args = body[m.end():]
    order = [t for t in re.findall(r"[A-Za-z_]\w*", args) if t in ps]
    if order != ps:
        return None
    return m.group(1)

def load_bindings():
    rows = {}
    with open(BINDINGS, newline="", encoding="utf-8") as fh:
        for r in csv.DictReader(fh, delimiter="\t"):
            try:
                rows[int(r["rva"], 16)] = r
            except (ValueError, KeyError):
                pass
    return rows


def load_provisional():
    """L-126 (6a): RVAs listed in re/match/PROVISIONAL.tsv (status provisional or refused). A provisional body is not
    byte-matched, so it never joins the object build and never counts in the byte-check (a whole unit is skipped; in a
    unit with a linked function the provisional function alone keeps its VS2022 body, DDKOBJ-PROV-MIXED-UNIT).
    DDKOBJ_EXTRA_PROVISIONAL (comma-separated RVAs, or `rva=source`) adds rows, for the selftest fixtures only.
    L-178 (BIND-CUNCLEAN-AS-C, 2026-11-21): keyed by (rva, listed source). Returns {rva: set of keys}. A row whose
    listed source is a re/match/ file keys as "*" and skips every unit of that rva, as before. A row whose listed source is
    anything else (the L-137 lifted scaffolding RwCore/RwCore_Lifted_NN.cpp, RwCore/RwCore_Hand.cpp) keys as that source
    and skips only a unit compiling that source: a re/match unit of the same rva is checked on its own (a dual body)."""
    out = {}
    for x in os.environ.get("DDKOBJ_EXTRA_PROVISIONAL", "").split(","):
        if x.strip():
            a, _, s = x.strip().partition("=")
            out.setdefault(int(a, 16), set()).add(_prov_key(s))
    try:
        with open(PROVISIONAL, newline="", encoding="utf-8") as fh:
            rows = [l for l in fh if not l.startswith("#")]
        for r in csv.DictReader(rows, delimiter="	"):
            try:
                out.setdefault(int(r["rva"], 16), set()).add(_prov_key(r.get("source") or ""))
            except (ValueError, KeyError):
                pass
    except OSError:
        pass
    return out


def _prov_key(source):
    s = (source or "").strip().replace("\\", "/").lower()
    return "*" if (not s or s in ("-", "n/a") or s.startswith("re/match/")) else s


def prov_applies(prov, r, src=None):
    """True when a PROVISIONAL row of rva r applies to a unit compiling src (L-178 key, see load_provisional)."""
    keys = prov.get(r)
    if not keys:
        return False
    if "*" in keys or src is None:
        return "*" in keys or src is None
    s = str(src).replace("\\", "/").lower()
    return any(s == k or s.endswith("/" + k) for k in keys)


def parse_source(path: pathlib.Path, cxx: bool = True):
    """cxx: the including exe TU is C++ (a .cpp wrapper); False for a C unit (BIND-CUNCLEAN-AS-C)."""
    t = path.read_text(encoding="utf-8", errors="replace")
    pdefs = {"MATCH_PORT", "MASHED_STANDALONE", "_MSC_VER", "_WIN32"} | ({"__cplusplus"} if cxx else set())
    m = FLAGS_RE.search(t)
    flags = m.group(1) if m else M.DEFAULT_FLAGS
    lang = (LANG_RE.search(t).group(1) if LANG_RE.search(t) else "c")
    tc = (TC_RE.search(t).group(1) if TC_RE.search(t) else "ddk")
    matches = [(int(a, 16), n) for a, n in MATCH_RE.findall(t)]
    # the MATCH functions the port compiles: those outside `#ifndef MATCH_PORT` blocks (C++ + MATCH_PORT + exe)
    ported = {CE.undecorate(n) for _a, n in MATCH_RE.findall(chr(10).join(
        active_lines(t, pdefs)))}
    glob = {}
    for rx in (MGLOBAL_RE, MGLOBALA_RE):
        for _T, n, a in rx.findall(t):
            glob[n] = int(a, 16)
    cview = list(active_lines(t, {"_MSC_VER", "_WIN32"}))
    pview = list(active_lines(t, pdefs))
    excluded = func_defs(cview) - func_defs(pview)
    # data the port defines itself with an initializer (0x0048ff20: `static char s_Tri_dff_005cf4f8[8] = "Tri.dff";`
    # under MATCH_PORT, MGLOBALA in C). The exe arena is zero there, so the DDK object reads a copy of the original bytes.
    port_copies = {}
    for line in pview:
        m = PORTCOPY_RE.match(line)
        if m and m.group(1) in glob and "0x" not in m.group(3):
            # size: the declared element count (bytes for char arrays, the only form present today), else one dword
            port_copies[m.group(1)] = int(m.group(2)) if m.group(2) else 4
    return {"text": t, "flags": flags, "lang": lang, "toolchain": tc, "matches": matches, "ported": ported,
            "globals": glob, "port_excluded": excluded, "port_copies": port_copies}


# `static T NAME[N] = <init>;` / `static T NAME = <init>;` at file scope: groups (N, NAME, init)
PORTCOPY_RE = re.compile(r"^static\s+(?:const\s+)?\w[\w\s\*]*?\b([A-Za-z_]\w*)\s*(?:\[\s*(\d*)\s*\])?\s*=\s*([^;]*);")
_FDEF_RE = re.compile(r"^(?!\s*(?:if|for|while|switch|return|else|do|case)\b)\s*[A-Za-z_][\w\s\*]*?\b([A-Za-z_]\w*)\s*\(")


def func_defs(lines):
    """Names of function definitions in preprocessed lines: `T name(...)` whose declarator is followed by `{`."""
    out = set()
    n = len(lines)
    for i, line in enumerate(lines):
        if line.startswith((" ", "\t", "#", "/")):
            continue
        m = _FDEF_RE.match(line)
        if not m:
            continue
        for j in range(i, min(i + 8, n)):
            s = re.sub(r"/\*.*?\*/|//.*$", "", lines[j]).strip()
            if s.endswith(";") or (j > i and s.endswith(";")):
                break
            if "{" in s or (j + 1 < n and lines[j + 1].strip().startswith("{") and s.endswith(")")):
                out.add(m.group(1))
                break
    return out


# ------------------------------------------------------------------ CRT symbol inventory
_CRT = None


def vs_crt_symbols():
    """Public symbols of the VS2022 static CRT the exe links (libcmt + libvcruntime + libucrt + oldnames)."""
    global _CRT
    if _CRT is not None:
        return _CRT
    cache = BUILD / "ddkobj" / "vs_crt_symbols.txt"
    if cache.exists():
        _CRT = set(cache.read_text().split())
        return _CRT
    vc = pathlib.Path(r"C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Tools\MSVC")
    msvc = sorted(vc.iterdir())[-1]
    sdk = sorted(pathlib.Path(r"C:\Program Files (x86)\Windows Kits\10\Lib").iterdir())[-1]
    libs = [msvc / "lib" / "x86" / n for n in ("libcmt.lib", "libvcruntime.lib", "oldnames.lib")] + \
           [sdk / "ucrt" / "x86" / "libucrt.lib", sdk / "um" / "x86" / "kernel32.lib"]
    syms = set()
    for lib in libs:
        syms |= ar_symbols(lib)
    cache.parent.mkdir(parents=True, exist_ok=True)
    cache.write_text("\n".join(sorted(syms)))
    _CRT = syms
    return syms


def default_link_symbols():
    """Externals defined by the default exe link's objects (link.rsp + the isolated bridge objects) and its libs."""
    syms = set()
    objs = [l.strip().strip('"') for l in (DEF_OBJ / "link.rsp").read_text().splitlines() if l.strip()]
    objs += [str(BUILD / n) for n in ("QhullBridge_exe.obj", "RwBridge_exe.obj", "RwRasterBridge_exe.obj",
                                      "RwSceneBuild_exe.obj", "RwRaceSubmit_exe.obj", "RwRaceFx_exe.obj",
                                      "RwApiBind_exe.obj")]
    for o in objs:
        try:
            co = CE.Coff.load(o)
        except Exception:
            continue
        for s in co.syms:
            if s.cls == CE.IMAGE_SYM_CLASS_EXTERNAL and s.sec != 0:
                syms.add(s.name)
    sdk = sorted(pathlib.Path(r"C:\Program Files (x86)\Windows Kits\10\Lib").iterdir())[-1] / "um" / "x86"
    imps = [sdk / (n + ".lib") for n in ("user32", "gdi32", "d3d9", "advapi32", "ole32", "oleaut32", "uuid",
                                         "winmm", "shell32", "dinput8", "dsound", "comdlg32", "winspool")]
    # BIND-DDKCRT-ROUTE: the ddkcrt route's renamed DDK libcmt members (re/tools/bind/ddkcrt_lib.py, mashedmod/build.bat)
    for lib in [MOD / "deps" / "qhull-2002.1" / "qhull_2002_1.lib", MOD / "deps" / "librw" / "librw_d3d9.lib",
                MOD / "deps" / "lua-4.0" / "lua_4_0.lib", BUILD / "ddkcrt_exe" / "ddkcrt_exe.lib"] + imps:
        if lib.exists():
            syms |= ar_symbols(lib)
    return syms


def ar_symbols(lib: pathlib.Path):
    """Names in the first linker member of an archive (big-endian count + offsets + names)."""
    d = lib.read_bytes()
    assert d[:8] == b"!<arch>\n", lib
    o = 8
    name = d[o:o + 16]
    size = int(d[o + 48:o + 58].strip())
    body = d[o + 60:o + 60 + size]
    n = struct.unpack_from(">I", body, 0)[0]
    names = body[4 + 4 * n:].split(b"\0")[:n]
    return {x.decode("latin-1") for x in names}


# ------------------------------------------------------------------ build
def ddk_compile(src: pathlib.Path, info, objdir: pathlib.Path, wstem: str):
    r = M.compile_obj(src, info["flags"], info["lang"], info["toolchain"], errors_ok=True)
    obj, log = r
    if obj is None:
        return None, log
    dst = objdir / ("ddk_" + src.parent.name + "_" + src.stem + "_" + wstem + ".obj")
    shutil.copyfile(obj, dst)
    return dst, log


def main_build(a):
    out = pathlib.Path(a.out).resolve()
    objdir = out / "obj"
    if objdir.exists():
        shutil.rmtree(objdir)
    objdir.mkdir(parents=True)
    B = load_bindings()
    PROV = load_provisional()

    def is_prov(r, src=None):   # L-178: keyed by (rva, the unit's source)
        return prov_applies(PROV, r, src) or B.get(r, {}).get("kind") == "provisional"
    crt = vs_crt_symbols()
    # every external the default link can resolve: defined in a default object, or in a library on the link line
    defmap = default_link_symbols() | crt
    abs_syms = {}
    abs_calls = {}
    data_copies = {}
    # DDKOBJ-CRTMATH (L-120 final form): the XP DDK libc math objects (sin, cos and their libc closure cut at the error
    # path) extracted and renamed `_ddkcrt<name>`. A DDK object's reference to one of those names is renamed the same
    # way, so only DDK objects run the DDK bodies. VS2022 callers keep the VS2022 CRT.
    sys.path.insert(0, str(HERE / "mathprobe"))
    import ddkcrt_rename as DCR  # noqa: E402
    ddkcrt_dir = out / "ddkcrt"
    if ddkcrt_dir.exists():
        shutil.rmtree(ddkcrt_dir)
    ddkcrt_members, ddkcrt_defs, ddkcrt_left, ddkcrt_objs = DCR.build(ddkcrt_dir, DCR.MATH_MEMBERS, None, True,
                                                                      extra=DCR.EXTRA_DATA)
    # CRT-MATH-FINAL-FORM (L-190 (1)): a DDK object's reference to an original CRT math entry point by its address name
    # (`FUN_004a3090` = _floor) binds to the renamed DDK body, only when crtmath_identity.py finds that body byte-identical
    # to the original at the rva now (relocation fields masked). The DDK object's call site is byte-checked by `check`,
    # so caller and callee are both the original's bytes. Other rows keep their wrapper binding.
    import crtmath_identity as CMI  # noqa: E402
    crtrva, crtrva_rows = {}, []
    for _r in CMI.load_table():
        _v, _at, _n = CMI.compare(CMI.extract(_r["member"], out / "ddkcrt_identity"), _r["symbol"], _r["rva"])
        _ok = _v == "IDENTICAL" and _r["symbol"] in ddkcrt_defs
        crtrva_rows.append({"rva": f"0x{_r['rva']:08x}", "symbol": _r["symbol"], "member": _r["member"], "verdict": _v,
                            "bytes": _n, "first_diff": _at, "bound": _ok})
        if _ok:
            crtrva[f"FUN_{_r['rva']:08x}"] = DCR.PREFIX + _r["symbol"]
    crtrva_used = collections.Counter()
    ddkcrt_seh = []
    for _p in ddkcrt_objs:
        _co = CE.Coff.load(_p)
        if any(s.name.startswith(("__except_handler", "___except_handler", "_ddkcrt__except_handler")) for s in _co.syms) \
                or any(x.name == ".sxdata" for x in _co.sections):
            ddkcrt_seh.append(pathlib.Path(_p).name)
        elif not any(s.name == "@feat.00" for s in _co.syms):
            _co.add_symbol("@feat.00", 1, CE.IMAGE_SYM_ABSOLUTE, 0, CE.IMAGE_SYM_CLASS_STATIC)
            _co.save(_p)
    # math names a DDK object calls that the extracted set does not define: they keep resolving in the VS2022 CRT
    math_plain = {"sin", "cos", "tan", "atan", "atan2", "asin", "acos", "sqrt", "floor", "ceil", "pow", "exp", "log",
                  "log10", "fmod", "fabs", "ldexp", "frexp", "modf", "sinh", "cosh", "tanh"}
    ddkcrt_used = collections.Counter()
    math_other = collections.Counter()

    def bind_to(s, target, label):
        """Rename undefined symbol s to what a wrapper binds its name to; returns the class label."""
        if target.startswith("@abs:"):
            fa = int(target[5:], 16)
            nm = f"__ddkabsf_{fa:08x}"
            abs_calls[nm] = fa     # a `push imm32 / ret` thunk (ddk_thunks.obj): REL32 cannot target an absolute
            s.name = nm
            return "abs-call"
        if target.startswith("@cxx:"):
            parts = target[5:].split("::")
            pref = "?" + "@".join(reversed(parts)) + "@@"
            hits = [n for n in defmap if n.startswith(pref)]
            if len(hits) == 1:
                s.name = hits[0]
                return "cxx-bound"
            return "cxx-unresolved"
        s.name = CE.redecorate(s.name, target)
        return "in-set" if target in exe_names else label
    wr = exe_wrappers()

    # candidate units: (source, wrapper, defines)
    cand = []
    for wpath, wrel, incs in wr:
        for src, defs in incs:
            cand.append((src, wpath, wrel, defs))
    want = None
    if a.units and a.units != "all":
        want = {int(x, 16) for x in a.units.replace(";", ",").split(",") if x.strip()}
    if a.units_file:
        want = {int(l.split()[0], 16) for l in open(a.units_file) if l.strip().startswith("0x")}

    units = []
    seen_src = set()
    for src, wpath, wrel, defs in cand:
        info = parse_source(src, cxx=wpath.suffix.lower() != ".c")
        rvas = [r for r, _ in info["matches"]]
        if not rvas:
            continue
        if want is not None and not (set(rvas) & want):
            continue
        if a.matched_only and not any(B.get(r, {}).get("kind") == "matched" for r in rvas):
            continue
        key = (str(src), str(wpath))
        if key in seen_src:
            continue
        seen_src.add(key)
        units.append({"src": src, "wrapper": wpath, "wrel": wrel, "defs": defs, "info": info, "rvas": rvas,
                      "wstatics": wrapper_statics(wpath)})

    report = {"units": [], "wrappers": {}}
    # global binding table: a name every exe wrapper that defines it binds to the same target
    gseen = collections.defaultdict(set)
    for _w, _r, incs in wr:
        for _s, d in incs:
            for k, v in d.items():
                if k.startswith(("FUN_", "DAT_", "thunk_")) and not v.startswith(("@samedata", "@portdata:",
                                                                                     "@unparsed:")):
                    gseen[k].add(v)
    gdefs = {k: next(iter(v)) for k, v in gseen.items() if len(v) == 1}
    report["global_bindings"] = {"consistent": len(gdefs), "conflicting": sum(1 for v in gseen.values() if len(v) > 1)}
    exe_names = {}      # exe name (plain) -> unit index, for the in-set classification
    for u in units:
        for r, mname in u["info"]["matches"]:
            plain = CE.undecorate(mname)
            if plain in u["info"]["ported"] and not is_prov(r, u["src"]):   # a provisional body stays the VS2022 copy
                exe_names[u["defs"].get(plain, plain)] = u
    wrapper_edits = collections.defaultdict(list)   # wrapper obj path -> [(exe plain name, rva)]
    # PORT-TOP-08: `__ddkreg_<rva>` -> the source that took it. A second source that holds the same static
    # register-convention body (re/match/s08/004332a0.c keeps 0x0042ac50 as a file-static local, re/match/s06/0042ac50.c
    # is its own unit) takes `__ddkreg_<rva>_<source stem>`, so the link has one definition per name. The byte check
    # looks each name up in its own object (main_check), so both copies are checked at the same RVA.
    ddkreg_owner = {}

    def process_unit(co, u, rec_base, ext_statics):
        """Symbol rewrite of one DDK object (see the module docstring). ext_statics: also send port-excluded STATIC
        helpers to the exe body by name (second attempt, used when the local copies pull in callees the exe lacks)."""
        info, defs = u["info"], u["defs"]
        rec = rec_base
        rec["undef"], rec["defs"], rec["_edits"] = [], [], []
        rec["ext_statics"] = ext_statics
        match_plain = {CE.undecorate(n): r for r, n in info["matches"]}
        # DDKOBJ-PROV-MIXED-UNIT (L-126 (6a) per function): a provisional MATCH function in a unit that also holds a
        # linked function keeps its VS2022 body. Its DDK copy is treated like a port-excluded helper below: renamed to
        # a dead local, and every in-object reference repointed to the exe name, so the DDK functions of the unit call
        # the VS2022 body and the byte check never sees it.
        prov_plain = {p for p, r in match_plain.items() if is_prov(r, u["src"])}
        ported = info["ported"] - prov_plain
        excluded = info["port_excluded"]
        regconv = u.get("regconv") or {}     # DDKOBJ-REGCONV: static MATCH name -> adapter cc (None: no VS2022 copy)
        mode = os.environ.get("DDKOBJ_REGCONV", "adapter")
        keep_secs = set()
        # 1. definitions
        for s in list(co.syms):
            if s.sec <= 0 or s.name.startswith((".", "@feat", "@comp")):
                continue
            plain = CE.undecorate(s.name)
            if plain.startswith(ADAPT_PREFIX) and s.is_func and s.cls == CE.IMAGE_SYM_CLASS_EXTERNAL:
                # DDKOBJ-REGCONV: the generated adapter (stack arguments in, the DDK body's own convention out) takes
                # the exe name, so every VS2022 caller reaches the DDK body through it
                target = plain[len(ADAPT_PREFIX):]
                new = CE.redecorate(s.name, defs.get(target, target))
                rec.setdefault("adapters", []).append({"rva": f"0x{match_plain[target]:08x}", "adapter": s.name,
                                                       "exe": new})
                s.name = new
                keep_secs.add(s.sec)
                rec["_edits"].append((new, match_plain[target]))
                continue
            is_port_match = plain in match_plain and plain in ported
            ext_ok = s.cls == CE.IMAGE_SYM_CLASS_EXTERNAL or (ext_statics and s.cls == CE.IMAGE_SYM_CLASS_STATIC)
            # a provisional body is sent to the exe body whatever its storage class (a static DDK copy left in place
            # would still run from the unit's linked functions)
            prov_ext = plain in prov_plain and s.cls in (CE.IMAGE_SYM_CLASS_EXTERNAL, CE.IMAGE_SYM_CLASS_STATIC)
            if s.is_func and not is_port_match and ((ext_ok and plain in excluded) or prov_ext):
                # a helper copy the port leaves out (`#ifndef MATCH_PORT`): the port calls the one exe body by name,
                # so the DDK object does too. The local copy goes dead; its callers get an external reference.
                # RWC-FRAME-CLUMP: a static copy the DDK gave a private register convention keeps that convention at
                # its in-object call sites (re/match/s06/00427ca0.c: 0x00427880 takes the name in EAX, 0x00427d41), so
                # the external it is repointed to would get its argument in a register. Refused like a MATCH static
                # (static_convention_ok); the unit keeps its VS2022 body.
                if s.cls == CE.IMAGE_SYM_CLASS_STATIC and mode != "promote":
                    ok, why = static_convention_ok(u["src"], info, plain, co.section(s.sec))
                    if not ok:
                        rec.setdefault("externalized_regconv", []).append(f"{plain}: {why}")
                        continue
                if prov_ext:
                    rec.setdefault("provisional_externalized", []).append(f"0x{match_plain[plain]:08x}")
                deco = s.name if s.cls == CE.IMAGE_SYM_CLASS_EXTERNAL else "_" + plain
                s.name = s.name + f"__ddkx{u['rvas'][0]:08x}"
                s.cls = CE.IMAGE_SYM_CLASS_STATIC
                ref = co.add_symbol(deco, 0, 0, s.type, CE.IMAGE_SYM_CLASS_EXTERNAL)
                skip = {s.sec} | {x.index for x in co.sections if x.name.startswith(".debug")}
                co.repoint(s.index, ref.index, skip_sections=skip)
                rec.setdefault("externalized", []).append(deco)
                continue
            if s.cls == CE.IMAGE_SYM_CLASS_STATIC and not s.is_func and _STATICDAT_RE.match(plain):
                # DDKOBJ-STATIC-GLOBALS: an original global the C view declares as a file-static (`static T DAT_x;`
                # under #ifndef __cplusplus, pilot finding 2: the static is what gives the original's register use)
                # while the port view maps it (`MGLOBAL(T, DAT_x, 0x00xxxxxx)`). The DDK object would read a private
                # zero copy (0x0047ab30, RESULT_RACE-PIZ-DEVICE section 3). Its references go to `__ddkabs_<addr>`,
                # the address the VS2022 body uses; `check` then compares those dwords exactly (not masked).
                sfx = int(plain[4:], 16)
                maddr = info["globals"].get(plain)
                if maddr is None:
                    rec["status"] = "fail:static-global-unmapped"
                    rec["evidence"] = (f"{plain}: file-static in the C view and no MGLOBAL in the source (the port view "
                                       "keeps a private copy as well); no address to bind")
                    rec["unbindable"] = []
                    return rec
                if maddr != sfx or not (0x00400000 <= maddr < 0x00a00000):
                    rec["status"] = "fail:static-global-address-mismatch"
                    rec["evidence"] = f"{plain}: MGLOBAL address 0x{maddr:08x} differs from the name or is out of range"
                    rec["unbindable"] = []
                    return rec
                nm = f"__ddkabs_{maddr:08x}"
                abs_syms[nm] = maddr
                ref = co.add_symbol(nm, 0, 0, s.type, CE.IMAGE_SYM_CLASS_EXTERNAL)
                skip = {x.index for x in co.sections if x.name.startswith(".debug")}
                n = co.repoint(s.index, ref.index, skip_sections=skip)
                rec.setdefault("static_globals", []).append({"name": plain, "addr": f"0x{maddr:08x}", "refs": n,
                                                             "ddk": nm})
                s.name = s.name + f"__ddkstatic{u['rvas'][0]:08x}"
                continue
            if s.cls == CE.IMAGE_SYM_CLASS_STATIC and not (s.is_func and is_port_match):
                continue
            if s.cls not in (CE.IMAGE_SYM_CLASS_EXTERNAL, CE.IMAGE_SYM_CLASS_STATIC):
                continue
            if is_port_match:
                if s.cls == CE.IMAGE_SYM_CLASS_STATIC and plain in regconv:
                    # DDKOBJ-REGCONV: the body keeps its private convention. It becomes an external under a unique
                    # name (the byte check finds it in the map); its in-object callers keep calling it directly.
                    regname = f"__ddkreg_{match_plain[plain]:08x}"
                    # RWC-FRAME-492E90: the owner is the unit (source + wrapper). Two wrappers of one source (the
                    # MatchS06 body and its RW core closure copy RwCore_<rva>) take two names: + the wrapper stem.
                    unit_key = str(u["src"]) + "|" + str(u["wrel"])
                    owner = ddkreg_owner.setdefault(regname, unit_key)
                    if owner != unit_key:
                        if owner.split("|")[0] != str(u["src"]):
                            regname += "_" + pathlib.Path(u["src"]).stem
                        else:
                            regname += "_" + pathlib.Path(u["wrel"]).stem
                    new = CE.redecorate(s.name, regname)
                    rec.setdefault("static_promotions", []).append(
                        {"name": plain, "standard_convention": False,
                         "evidence": "register convention kept; " + ("adapter " + regconv[plain] if regconv[plain]
                                                                     else "no VS2022 copy, no adapter")})
                    rec["defs"].append({"rva": f"0x{match_plain[plain]:08x}", "ddk": s.name, "exe": new, "sec": s.sec,
                                        "regconv": True})
                    s.name, s.cls = new, CE.IMAGE_SYM_CLASS_EXTERNAL
                    keep_secs.add(s.sec)
                    continue
                if s.cls == CE.IMAGE_SYM_CLASS_STATIC:
                    if mode == "promote":   # diagnostic only: the first DDKOBJ-SPIKE build (no guard), for bisects
                        ok, why = True, "DDKOBJ_REGCONV=promote: not checked"
                    else:
                        ok, why = static_convention_ok(u["src"], info, plain, co.section(s.sec))
                    rec.setdefault("static_promotions", []).append({"name": plain, "standard_convention": ok,
                                                                    "evidence": why})
                    if not ok:
                        rec["status"] = "fail:static-register-convention"
                        rec["unbindable"] = []
                        rec.setdefault("regconv_needed", []).append(plain)
                        continue    # collect every such static of the unit, then refuse below
                s.cls = CE.IMAGE_SYM_CLASS_EXTERNAL   # MATCH_STATIC: static under C, external under the port
                tgt = defs.get(plain, plain)
                if tgt.startswith(("@unparsed:", "@samedata", "@portdata:")):   # DDKOBJ-TRAIN: no exe name to take
                    rec["status"] = "fail:unparsed-wrapper-define"
                    rec["fatal"] = True
                    rec["evidence"] = f"{plain}: {tgt}"
                    rec["unbindable"] = []
                    return rec
                new = CE.redecorate(s.name, tgt)
                rec["defs"].append({"rva": f"0x{match_plain[plain]:08x}", "ddk": s.name, "exe": new, "sec": s.sec})
                s.name = new
                keep_secs.add(s.sec)
                rec["_edits"].append((new, match_plain[plain]))
            elif s.name.startswith(("__real@", "??_C@", "__xmm@", "__mask@")):
                pass
            else:
                rec.setdefault("dropped_defs", []).append(s.name)
                s.name = s.name + f"__ddk{u['rvas'][0]:08x}"
        if rec["status"] == "fail:static-register-convention":
            return rec
        if not keep_secs:
            rec["status"] = "skip:no-ported-match-function"
            rec["unbindable"] = []
            return rec
        # 2. reachability inside the object from the kept functions (relocations to defined symbols)
        reach, work = set(keep_secs), list(keep_secs)
        while work:
            sec = co.section(work.pop())
            for _off, si, _typ in sec.relocs:
                t = co.slots[si]
                if t is not None and t.sec > 0 and t.sec not in reach:
                    reach.add(t.sec)
                    work.append(t.sec)
        used = set()
        for sn in reach:
            for _off, si, _typ in co.section(sn).relocs:
                used.add(si)
        rec["local_helpers"] = sorted({co.slots[si].name for sn in reach for _o, si, _t in co.section(sn).relocs
                                       if co.slots[si] is not None and co.slots[si].sec > 0 and co.slots[si].is_func
                                       and co.slots[si].sec not in keep_secs})
        # 3. undefined symbols
        unb = []
        for s in co.syms:
            if s.cls != CE.IMAGE_SYM_CLASS_EXTERNAL or s.sec != 0 or s.name.startswith((".", "@feat", "@comp")):
                continue
            plain = CE.undecorate(s.name)
            if s.index not in used:
                rec.setdefault("dropped_refs", []).append(s.name)
                s.name = "__ddk_dropped"
                continue
            # DDKOBJ-TRAIN: the wrapper's #define of this name, when the tool could not parse it as a binding
            dv = defs.get(plain, "")
            if dv.startswith("@unparsed:") or (dv == "@samedata" and s.is_func):
                rec["status"] = "fail:unparsed-wrapper-define"
                rec["fatal"] = True
                rec["evidence"] = f"{plain}: {dv[10:] if dv.startswith('@unparsed:') else 'data #define on a function'}"
                rec["unbindable"] = []
                return rec
            if dv.startswith("@portdata:"):
                rec["status"] = "fail:wrapper-redefines-globals"
                rec["evidence"] = dv[10:]
                rec["unbindable"] = []
                return rec
            addr = info["globals"].get(plain)
            if not s.is_func and dv.startswith("@abs:"):
                addr = int(dv[5:], 16)    # `#define DAT_x (*(T*)0x00yyyyyy)`: the wrapper's address wins
            if addr is None and not s.is_func:
                mm = re.search(r"_([0-9a-fA-F]{8})$", plain)
                if mm and 0x00400000 <= int(mm.group(1), 16) < 0x00a00000:
                    addr = int(mm.group(1), 16)
            # DDKOBJ-ADDR-REGISTERED: a function the source names as data (`extern undefined1 FUN_x;` then `&FUN_x`, the
            # registrar form of 0x00440bc0) that the wrapper #defines to an exe function: the reference takes the exe
            # body's address, as in the VS2022 build, not the original code address (`__ddkabs_<rva>`)
            fn_addr = (s.value == 0 and not s.is_func and plain not in info["globals"] and _FNADDR_RE.match(plain)
                       and dv and not dv.startswith("@") and re.match(r"^[A-Za-z_]\w*$", dv))
            crt_hit = crtrva.get(plain)
            if crt_hit is not None:
                crtrva_used[plain] += 1
                s.name = crt_hit
                cls = "ddkcrt-rva"
            elif fn_addr:
                hit = fnaddr_target(defmap, dv)
                if hit is not None:
                    s.name = hit
                    cls = "fn-addr"
                else:
                    cls = "unbound:fn-addr"
                    unb.append(s.name)
            elif s.value != 0:
                cls = "common"
            elif addr is not None and not s.is_func and plain in info["port_copies"]:
                nm = f"__ddkcopy_{addr:08x}"
                data_copies[nm] = M.pe().get_data(addr - 0x00400000, info["port_copies"][plain])
                s.name = nm
                cls = "data-copy"
            elif addr is not None and not s.is_func:
                nm = f"__ddkabs_{addr:08x}"
                abs_syms[nm] = addr
                s.name = nm
                cls = "data-abs"
            elif plain in defs and dv != "@samedata":
                cls = bind_to(s, defs[plain], "wrapper-bound")
            elif plain in exe_names:
                cls = "in-set"
            elif s.name in ddkcrt_defs:
                ddkcrt_used[s.name] += 1
                s.name = DCR.PREFIX + s.name
                cls = "ddkcrt"
            elif s.name in crt:
                cls = "crt"
                _pl = plain.lstrip("_")
                if _pl in math_plain or re.match(r"_*CI(sin|cos|tan|atan|atan2|asin|acos|sqrt|pow|exp|log|log10|fmod|floor|ceil)$", plain):
                    math_other[s.name] += 1
            elif plain in gdefs:
                cls = bind_to(s, gdefs[plain], "global-bound")
            else:
                cls = "exe-by-name"
            if cls in ("wrapper-bound", "global-bound") and CE.undecorate(s.name) in u["wstatics"]:
                cls = "wrapper-static"   # promoted to an external in the wrapper surgery
            elif cls in ("wrapper-bound", "global-bound", "exe-by-name") and defmap and s.name not in defmap:
                cls = "unbound:" + cls
                unb.append(s.name)
            elif cls == "cxx-unresolved":
                unb.append(s.name)
            mm = re.match(r"FUN_([0-9a-fA-F]{8})$", plain)
            bkind = B.get(int(mm.group(1), 16), {}).get("kind", "") if mm else ""
            rec["undef"].append({"name": s.name, "orig": plain, "class": cls, "bind": bkind})
        rec["unbindable"] = unb
        rec["status"] = "ok"
        return rec

    for u in units:
        src, info, defs = u["src"], u["info"], u["defs"]
        rec = {"src": str(src.relative_to(ROOT) if src.is_relative_to(ROOT) else src).replace("\\", "/"), "wrapper": u["wrel"], "rvas": [f"0x{r:08x}" for r in u["rvas"]],
               "status": "ok", "undef": [], "defs": []}
        if info["lang"] != "c":
            rec["status"] = "skip:lang-" + info["lang"]
            report["units"].append(rec)
            continue
        if all(is_prov(r, u["src"]) for r in u["rvas"]):
            rec["status"] = "skip:provisional"      # L-126 (6a): VS2022 body on the knob path, no byte-check
            report["units"].append(rec)
            continue
        if "@mglobal" in defs:
            rec["status"] = "fail:wrapper-redefines-globals"
            rec["evidence"] = defs["@mglobal"]
            report["units"].append(rec)
            continue
        if "@mglobal_enum" in defs:
            bad = mglobal_enum_mismatch(defs, info["globals"])
            if bad:
                rec["status"] = "fail:wrapper-redefines-globals"
                rec["evidence"] = defs["@mglobal_enum"] + " ; not at the source address: " + ", ".join(bad)
                report["units"].append(rec)
                continue
            rec["mglobal_enum"] = f"accepted: {len(info['globals'])} source MGLOBAL name(s) #defined at their own address"
        obj, log = ddk_compile(src, info, objdir, u["wrapper"].stem)
        if obj is None:
            rec["status"] = "fail:ddk-compile"
            rec["log"] = log[-600:]
            report["units"].append(rec)
            continue
        pristine = obj.read_bytes()
        # DDKOBJ-REGCONV: a unit whose static MATCH function has a private register convention is recompiled once
        # with generated adapters (regconv_recompile); DDKOBJ_REGCONV=refuse keeps the DDKOBJ-SPIKE refusal
        probe = process_unit(CE.Coff(pristine), u, rec_base=dict(rec), ext_statics=False)
        if probe["status"] == "fail:static-register-convention" and \
                os.environ.get("DDKOBJ_REGCONV", "adapter") == "adapter":
            rc, why = regconv_recompile(u, probe["regconv_needed"], pristine, obj)
            if rc is None:
                probe.pop("_edits", None)
                probe["evidence"] = "adapter refused: " + why
                report["units"].append(probe)
                continue
            u["regconv"] = rc
            rec["regconv"] = {k: (v or "no-adapter") for k, v in rc.items()}
            pristine = obj.read_bytes()
        def attempts(data, base):
            att, first_unb = None, None
            for ext_statics in (False, True):
                co_ = CE.Coff(data)
                r_ = process_unit(co_, u, rec_base=dict(base), ext_statics=ext_statics)
                att = (co_, r_)
                if r_["status"] != "ok" or not r_["unbindable"]:
                    break
                first_unb = list(r_["unbindable"])
            if first_unb is not None and att[1].get("ext_statics"):
                # DDKOBJ-REGCONV-FALLBACK-7: why the local-static attempt was not kept (the callees the local helper
                # copies pull in that the exe does not define)
                att[1]["local_statics_unbindable"] = first_unb
            return att
        base_rec = dict(rec)
        co, rec = attempts(pristine, base_rec)
        if rec["status"] == "ok" and rec.get("externalized_regconv") and \
                os.environ.get("DDKOBJ_REGCONV", "adapter") == "adapter":
            # DDKOBJ-REGCONV-FALLBACK-7: the helper copies keep their private convention as generated forwarders
            helpers = [x.split(":")[0] for x in rec["externalized_regconv"]]
            fdata, fccs, why = regconv_forwarder_recompile(u, helpers, pristine)
            if fdata is None:
                rec["forwarder_refused"] = why
            else:
                co2, rec2 = attempts(fdata, base_rec)
                if rec2["status"] == "ok" and not rec2.get("externalized_regconv"):
                    rec2["regconv_forwarders"] = fccs
                    rec2["regconv_forwarders_replaced"] = rec["externalized_regconv"]
                    co, rec, pristine = co2, rec2, fdata
                else:
                    rec["forwarder_refused"] = "forwarder object: " + (rec2["status"] if rec2["status"] != "ok"
                                                                       else "; ".join(rec2["externalized_regconv"]))
        # SafeSEH: cl 13.00 predates the @feat.00 flag, and one unmarked object makes the linker drop the exe's whole
        # safe-handler table. An object that registers no SEH handler (no __except_handler* reference, no .sxdata)
        # is SafeSEH-compatible by definition, so it is marked below. One that does cannot be marked honestly.
        # DDKOBJ-TRAIN (RESULT_DDKOBJ-SPIKE section 10 item 4): such an object now FAILS the object build instead
        # of being linked unmarked and reported. Checked before the unbindable refusal, so a later binding fix
        # cannot let it in silently.
        seh = any(s.name.startswith(("__except_handler", "___except_handler")) for s in co.syms) or \
            any(x.name == ".sxdata" for x in co.sections)
        if rec["status"] == "ok" and seh:
            rec["status"] = "fail:seh-unmarked"
            rec["fatal"] = True
            rec["evidence"] = "registers SEH handlers (" + ", ".join(sorted(
                {s.name for s in co.syms if s.name.startswith(("__except_handler", "___except_handler"))} |
                {x.name for x in co.sections if x.name == ".sxdata"})) + "): @feat.00 would be a false SafeSEH claim"
        if rec["status"] == "ok" and rec.get("externalized_regconv"):
            # RWC-FRAME-CLUMP: a helper copy with a private register convention cannot be repointed (process_unit)
            # L-156 (2026-11-14): 0x00427e00 0x00427f00 0x00427ff0 0x00428140 0x00458920 stay refused here by decision.
            # Reasons and evidence per unit: re/match/REFUSED_UNITS.tsv (data only, not read by this tool).
            rec["status"] = "fail:externalized-static-register-convention"
            rec["evidence"] = "; ".join(rec["externalized_regconv"]) + (
                f"; forwarder refused: {rec['forwarder_refused']}" if rec.get("forwarder_refused") else "")
        if rec["status"] == "ok" and rec["unbindable"]:
            rec["status"] = "fail:unbindable-callee"   # stays on its VS2022 body in the variant
        edits = rec.pop("_edits", [])
        if rec["status"] != "ok":
            report["units"].append(rec)
            continue
        for new, rva in edits:
            wrapper_edits[u["wrapper"]].append((new, rva))
        if not any(s.name == "@feat.00" for s in co.syms):
            co.add_symbol("@feat.00", 1, CE.IMAGE_SYM_ABSOLUTE, 0, CE.IMAGE_SYM_CLASS_STATIC)
        rec["safeseh_marked"] = True
        co.save(obj)
        rec["obj"] = str(obj)
        rec["drectve"] = co.drectve().strip()
        u["obj"] = obj
        report["units"].append(rec)

    # DDKOBJ-TRAIN: the two fail-loudly classes stop the object build here (no wrapper recompile, no link).
    fatal = [r for r in report["units"] if r.get("fatal")]
    if fatal:
        report["fatal"] = [{"src": r["src"], "wrapper": r["wrapper"], "status": r["status"],
                            "evidence": r.get("evidence", "")} for r in fatal]
        out.mkdir(parents=True, exist_ok=True)
        (out / "ddkobj_build.json").write_text(json.dumps(report, indent=1, default=str))
        for r in fatal:
            print(f"[ddkobj] FATAL {r['status']}: {r['src']} (wrapper {r['wrapper']}): {r.get('evidence', '')}")
        print(f"[ddkobj] object build FAILED: {len(fatal)} unit(s) in a fail-loudly class "
              f"(RESULT_DDKOBJ-SPIKE section 10 items 4 and 9)")
        return 3

    # wrapper recompile (variant only): same flags as build_objs.ps1 plus /Ob0, so VS2022 cannot inline a matched body
    # into another function of the wrapper (an inlined copy would keep running VS2022 code where the DDK body is meant)
    vsdir = objdir / "vsrc"
    vsdir.mkdir()
    recompile_wrappers(list(wrapper_edits), vsdir, out)

    # wrapper surgery
    for wpath, edits in wrapper_edits.items():
        base = vsdir / (wpath.stem + ".obj")
        dst = objdir / ("vs_" + wpath.stem + ".obj")
        wrec = {"default_obj": str(base), "edited_obj": str(dst), "names": []}
        if not base.exists():
            wrec["error"] = "wrapper object missing after the variant recompile"
            report["wrappers"][str(wpath)] = wrec
            continue
        co = CE.Coff.load(base)
        for name, rva in edits:
            hits = [s for s in co.syms if s.name == name and s.cls in (CE.IMAGE_SYM_CLASS_EXTERNAL, CE.IMAGE_SYM_CLASS_STATIC)]
            dfn = [s for s in hits if s.sec > 0 and s.is_func]   # a MATCH_STATIC copy is STATIC in the wrapper
            und = [s for s in hits if s.sec == 0 and s.cls == CE.IMAGE_SYM_CLASS_EXTERNAL]
            ent = {"name": name, "rva": f"0x{rva:08x}"}
            if dfn:
                d = dfn[0]
                d.name = name + "__vs"
                if und:
                    newi = und[0].index
                else:
                    newi = co.add_symbol(name, 0, 0, d.type, CE.IMAGE_SYM_CLASS_EXTERNAL).index
                skip = {d.sec} | {s.index for s in co.sections if s.name.startswith(".debug")}
                ent["repointed"] = co.repoint(d.index, newi, skip_sections=skip)
                ent["vs_definition"] = "renamed"
            else:
                ent["vs_definition"] = "absent (inlined or not emitted)"
            wrec["names"].append(ent)
        # promote wrapper statics that DDK objects of this wrapper reference (C names, or C++ mangled ?name@@...):
        # the static gets a unique external name and the DDK objects' references are renamed to it
        mine = [u for u in units if u["wrapper"] == wpath and "obj" in u]
        needed = set()
        for u in mine:
            for s in CE.Coff.load(u["obj"]).syms:
                if s.sec == 0 and s.cls == CE.IMAGE_SYM_CLASS_EXTERNAL:
                    needed.add(s.name)
        defined_ext = {s.name for s in co.syms if s.sec > 0 and s.cls == CE.IMAGE_SYM_CLASS_EXTERNAL}
        prom, ren = [], {}
        for need in sorted(needed - defined_ext):
            plain = CE.undecorate(need)
            hits = [s for s in co.syms if s.cls == CE.IMAGE_SYM_CLASS_STATIC and s.sec > 0 and s.is_func and
                    (s.name == need or s.name.startswith("?" + plain + "@@"))]
            if len(hits) != 1:
                continue
            h = hits[0]
            newname = CE.redecorate(need, f"{plain}__w_{wpath.stem}")
            prom.append(f"{h.name} -> {newname}")
            h.name, h.cls = newname, CE.IMAGE_SYM_CLASS_EXTERNAL
            ren[need] = newname
        if ren:
            for u in mine:
                dco = CE.Coff.load(u["obj"])
                for s in dco.syms:
                    if s.sec == 0 and s.name in ren:
                        s.name = ren[s.name]
                dco.save(u["obj"])
        wrec["promoted_statics"] = prom
        co.save(dst)
        report["wrappers"][str(wpath)] = wrec

    absobj = objdir / "ddk_abs.obj"
    abs_syms["__ddk_dropped"] = 0
    CE.build_absolute_obj(absobj, abs_syms)
    copyobj = objdir / "ddk_copies.obj"
    CE.build_data_obj(copyobj, data_copies)
    report["data_copies"] = {k: v.hex() for k, v in data_copies.items()}
    thunkobj = objdir / "ddk_thunks.obj"
    CE.build_thunk_obj(thunkobj, abs_calls)
    report["n_abs_call_thunks"] = len(abs_calls)

    # link response: default link.rsp with edited wrapper objects swapped, plus the DDK objects
    deflink = [l.strip().strip('"') for l in (DEF_OBJ / "link.rsp").read_text().splitlines() if l.strip()]
    swap = {str((DEF_OBJ / (pathlib.Path(w).stem + ".obj"))).lower(): r["edited_obj"]
            for w, r in report["wrappers"].items() if "error" not in r}
    # PAD-FIRST-LINK-LAYOUT (run 63): the B17 pad leaves exe_main.obj's .bss for its own section placed after .text
    pf = padfirst_objs(out)
    report["padfirst"] = pf
    if pf.get("error"):
        print(f"[ddkobj] FATAL pad-first: {pf['error']} (DDKOBJ_PADFIRST=0 links the old layout)")
        (out / "ddkobj_build.json").write_text(json.dumps(report, indent=1, default=str))
        return 3
    if pf.get("on"):
        swap[str(DEF_OBJ / "exe_main.obj").lower()] = pf["exe_main_obj"]
    lines = []
    for l in deflink:
        lines.append(swap.get(str(pathlib.Path(l)).lower(), l))
    ddk_objs = [str(u["obj"]) for u in units if "obj" in u]
    lines += ddk_objs + [str(absobj), str(thunkobj), str(copyobj)]
    if pf.get("on"):
        lines.append(pf["pad_obj"])
    report["ddkcrt"] = {"members": ddkcrt_members, "renamed_definitions": len(ddkcrt_defs),
                        "externals_left": sorted(ddkcrt_left), "objs": [str(p) for p in ddkcrt_objs],
                        "seh_unmarked": ddkcrt_seh, "referenced_by_ddk_objects": dict(ddkcrt_used),
                        "crt_math_still_vs2022": dict(math_other), "rva_table": crtrva_rows,
                        "rva_bound_refs": dict(crtrva_used)}
    if ddkcrt_seh:
        print(f"[ddkobj] FATAL ddkcrt objects register SEH handlers (unmarked SafeSEH): {ddkcrt_seh}")
        (out / "ddkobj_build.json").write_text(json.dumps(report, indent=1, default=str))
        return 3
    lines += [str(p) for p in ddkcrt_objs]
    print(f"[ddkobj] ddkcrt: {len(ddkcrt_defs)} renamed definitions in {len(ddkcrt_objs)} objects, referenced by DDK "
          f"objects: {dict(ddkcrt_used) or 'none'}; crt math left on VS2022: {dict(math_other) or 'none'}")
    print(f"[ddkobj] ddkcrt rva table: {sum(r['bound'] for r in crtrva_rows)} of {len(crtrva_rows)} rows bindable "
          f"(IDENTICAL); references bound: {dict(crtrva_used) or 'none'}")
    (out / "link_ddk.rsp").write_text("\n".join('"' + l + '"' for l in lines) + "\n")
    report["n_units"] = len(units)
    report["n_ddk_objs"] = len(ddk_objs)
    report["n_abs"] = len(abs_syms)
    (out / "ddkobj_build.json").write_text(json.dumps(report, indent=1, default=str))
    print(f"[ddkobj] units {len(units)}  ddk objects {len(ddk_objs)}  wrappers edited {len(report['wrappers'])}  "
          f"absolute data symbols {len(abs_syms)}")
    bad = [u for u in report["units"] if u["status"] != "ok"]
    for u in bad[:20]:
        print(f"[ddkobj]   {u['status']}: {u['src']}")
    if a.link:
        return do_link(out)
    return 0


_SC_CACHE = {}


def static_convention_ok(src: pathlib.Path, info, plain: str, sec):
    """A MATCH function that is `static` under C (MATCH_STATIC) may get a compiler-chosen register convention from the
    DDK (re/match/s08/004325c0.c: 0x0042ac50 takes EAX/ECX). Promoting such a body to an external that VS2022 code
    calls with stack arguments would break the call. Check: recompile the source with that function non-static and
    compare its code bytes (relocation fields masked). Same bytes = standard convention = safe to promote."""
    key = (str(src), plain)
    if key in _SC_CACHE:
        return _SC_CACHE[key]
    import tempfile
    t = info["text"]
    t2 = re.sub(r"#\s*define\s+MATCH_STATIC\s+static\b", "#define MATCH_STATIC", t)
    t2 = re.sub(r"(^|\n)([ \t]*)static(\s+[^;{(]*\b" + re.escape(plain) + r"\s*\()", r"\1\2\3", t2)
    tmp = pathlib.Path(tempfile.mkdtemp(prefix="ddksc_")) / src.name
    tmp.write_text(t2, encoding="utf-8")
    r = M.compile_obj(tmp, info["flags"], info["lang"], info["toolchain"], errors_ok=True)
    if r[0] is None:
        _SC_CACHE[key] = (False, "non-static recompile failed")
        return _SC_CACHE[key]
    co2 = CE.Coff.load(r[0])
    hit = [s for s in co2.syms if s.sec > 0 and s.is_func and CE.undecorate(s.name) == plain]
    if not hit:
        _SC_CACHE[key] = (False, "function absent from the non-static compile")
        return _SC_CACHE[key]
    s2 = co2.section(hit[0].sec)

    def masked(sc):
        b = bytearray(sc.data)
        for off, _si, _ty in sc.relocs:
            b[off:off + 4] = b"\0\0\0\0"
        return bytes(b)
    same = masked(sec) == masked(s2)
    _SC_CACHE[key] = (same, "identical bytes when non-static" if same else
                      f"bytes differ when non-static ({len(sec.data)} vs {len(s2.data)} B)")
    return _SC_CACHE[key]


# ------------------------------------------------------------------ DDKOBJ-REGCONV (2026-11-12)
# A MATCH function that is `static` under C may get a private register convention from cl 13.00 (EAX/EBX/ECX args, no
# stack args). VS2022 code calls the exe name with stack arguments. Recovery: the DDK compiles the same source with one
# generated adapter per such function appended, `<ret> <cc> __ddkadapt_<name>(<params>) { return <name>(<args>); }`,
# where <cc> is the convention the VS2022 wrapper object gives the exe name. The DDK itself emits the call into the
# private convention, so no convention has to be read by hand. The adapter takes the exe name; the body keeps its
# original bytes under `__ddkreg_<rva>` (byte-checked at its RVA). Refused when the appended adapter changes the bytes
# of any function the plain compile emits, or when the declaration cannot be adapted (named here, not worked around).
ADAPT_PREFIX = "__ddkadapt_"
CC_KW = ("__cdecl", "__stdcall", "__fastcall")
_TYPE_WORDS = {"int", "char", "short", "long", "float", "double", "void", "unsigned", "signed", "const", "volatile",
               "struct", "union", "enum"}


def _cc_drop_tokens(text: str):
    """Tokens dropped from an adapter's return type: storage class, conventions, and macros #define'd (in any view) to
    nothing, to `static` or to a convention keyword (MATCH_STATIC, MATCH_ECX)."""
    out = {"static", "MATCH_STATIC", "__inline", "inline"} | set(CC_KW)
    for m in re.finditer(r"^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)[ \t]*(\w*)[ \t]*(?://.*|/\*.*)?$", text, re.M):
        if m.group(2) in ("", "static") + CC_KW:
            out.add(m.group(1))
    return out


def _c_view(text: str) -> str:
    v = "\n".join(active_lines(text, {"_MSC_VER", "_WIN32"}))
    v = re.sub(r"/\*.*?\*/", " ", v, flags=re.S)
    return re.sub(r"//[^\n]*", "", v)


def _definition(text: str, plain: str):
    """(prefix, params) of plain's definition in the C view, or None."""
    v = _c_view(text)
    for m in re.finditer(r"(?:^|(?<=[;}\n]))([^;{}#]*?)\b" + re.escape(plain) + r"\s*\(", v):
        i, depth = m.end(), 1
        while i < len(v) and depth:
            depth += {"(": 1, ")": -1}.get(v[i], 0)
            i += 1
        if v[i:].lstrip().startswith("{"):
            return m.group(1), v[m.end():i - 1]
    return None


def _param_names(params: str):
    p = " ".join(params.split())
    if p in ("", "void"):
        return []
    parts, depth, cur = [], 0, ""
    for ch in p:
        depth += {"(": 1, ")": -1, "[": 1, "]": -1}.get(ch, 0)
        if ch == "," and depth == 0:
            parts.append(cur)
            cur = ""
        else:
            cur += ch
    parts.append(cur)
    names = []
    for q in (x.strip() for x in parts):
        if q == "...":
            return None
        m = re.search(r"\(\s*\*\s*([A-Za-z_]\w*)\s*\)", q)      # function pointer parameter
        if m:
            names.append(m.group(1))
            continue
        q2 = re.sub(r"(\s*\[[^\]]*\])+\s*$", "", q)
        m = re.search(r"([A-Za-z_]\w*)\s*$", q2)
        head = q2[:m.start()].strip() if m else ""
        if not m or m.group(1) in _TYPE_WORDS or not head or head in ("struct", "union", "enum"):
            return None                                          # unnamed parameter
        names.append(m.group(1))
    return names


def cc_of_decoration(deco: str):
    if deco.startswith("@"):
        return "__fastcall"
    if deco.startswith("_") and re.search(r"@\d+$", deco):
        return "__stdcall"
    if deco.startswith("_"):
        return "__cdecl"
    return None


def wrapper_decoration(wstem: str, exe_plain: str):
    """The decorated symbol the default VS2022 wrapper object uses for exe_plain (definition or reference), or None."""
    p = DEF_OBJ / (wstem + ".obj")
    if not p.exists():
        return None
    hits = {s.name for s in CE.Coff.load(p).syms if s.is_func and not s.name.startswith("?")
            and CE.undecorate(s.name) == exe_plain}
    return sorted(hits)[0] if len(hits) == 1 else None


def regconv_adapter(text: str, plain: str, cc: str):
    """C text of the adapter for plain, or (None, reason)."""
    d = _definition(text, plain)
    if d is None:
        return None, "definition not found in the C view"
    pre, params = d
    drop = _cc_drop_tokens(text)
    ret = " ".join(t for t in re.findall(r"[A-Za-z_]\w*|\*", pre) if t not in drop)
    if not ret:
        return None, "no return type"
    names = _param_names(params)
    if names is None:
        return None, f"parameter list not adaptable ({' '.join(params.split())})"
    call = f"{plain}({', '.join(names)})"
    body = f"{call};" if ret == "void" else f"return {call};"
    p = " ".join(params.split()) or "void"
    return (f"\n/* DDKOBJ-REGCONV: generated adapter (ddkobj.py), not part of the matched source */\n"
            f"{ret} {cc} {ADAPT_PREFIX}{plain}({p})\n{{\n    {body}\n}}\n"), "ok"


def _masked_funcs(co):
    out = {}
    for s in co.syms:
        if s.sec > 0 and s.is_func and not CE.undecorate(s.name).startswith(ADAPT_PREFIX):
            sec = co.section(s.sec)
            b = bytearray(sec.data)
            rl = []
            for off, si, ty in sec.relocs:
                b[off:off + 4] = b"\0\0\0\0"
                t = co.slots[si]
                if t is None:
                    key = None
                elif t.sec == s.sec:
                    key = ("self", t.value)          # a label in the function's own section (jump table, $L...)
                elif t.name.startswith(("$", ".")):
                    key = ("local", co.section(t.sec).name if t.sec > 0 else t.name, t.value)   # numbering shifts
                else:
                    key = t.name
                rl.append((off, ty, key))
            out[s.name] = (bytes(b), tuple(rl))
    return out


def regconv_recompile(u, needed, pristine: bytes, obj: pathlib.Path):
    """Recompile u's source with adapters for the statics in `needed`. Returns (regconv map, None) after writing the
    adapted object over obj, or (None, refusal reason)."""
    import tempfile
    info, defs = u["info"], u["defs"]
    text = info["text"]
    regconv, add = {}, ""
    for plain in needed:
        tgt = defs.get(plain, plain)
        deco = wrapper_decoration(u["wrapper"].stem, tgt)
        if deco is None:
            # no single C-named VS2022 symbol of the exe name in the wrapper object: nothing outside the DDK object
            # reaches the body by that name (the default link would need it), so no adapter
            regconv[plain] = None
            continue
        cc = cc_of_decoration(deco)
        a, why = regconv_adapter(text, plain, cc)
        if a is None:
            return None, f"{plain}: {why}"
        regconv[plain] = cc
        add += a
    if not add:
        return regconv, None
    src = u["src"]
    tmp = pathlib.Path(tempfile.mkdtemp(prefix="ddkrc_")) / src.name
    tmp.write_text(text + add, encoding="utf-8")
    r = M.compile_obj(tmp, info["flags"], info["lang"], info["toolchain"], errors_ok=True)
    if r[0] is None:
        return None, "adapter compile failed: " + " ".join(r[1].split())[-300:]
    before = _masked_funcs(CE.Coff(pristine))
    after = _masked_funcs(CE.Coff.load(r[0]))
    for name, v in before.items():
        if after.get(name) != v:
            return None, f"the adapter changes {name}'s bytes" if name in after else f"the adapter drops {name}"
    shutil.copyfile(r[0], obj)
    return regconv, None


# ------------------------------------------------------------------ DDKOBJ-REGCONV-FALLBACK-7 (2026-11-13)
# A unit whose port-excluded `static` helper copy has a private register convention cannot have that copy repointed
# to the exe body (process_unit, RWC-FRAME-CLUMP refusal): its in-object call sites pass arguments in registers.
# Recovery: replace the helper copy's BODY with a forwarder `{ return __ddkfwd_<name>(<args>); }` to an external
# declared with the convention the VS2022 wrapper object gives the exe name, keep it `static`, and recompile. cl then
# emits both sides of the helper's convention itself, as it does for the original body. Accepted only when every
# other function of the object (the matched callers) is byte-identical to the plain compile, relocation targets
# included: the call sites are then exactly the original's, and the forwarder pushes the arguments to the one exe body.
# The forwarder's def is renamed `<name>__ddkfwd` (local), its external `__ddkfwd_<name>` takes the exe-name form and
# binds like any other undefined symbol.
FWD_PREFIX = "__ddkfwd_"


def forwarder_source(text: str, plain: str, cc: str):
    """text with plain's static definition body replaced by a forwarder, or (None, reason)."""
    hits = list(re.finditer(r"(^|\n)([ \t]*)static\s+[^;{(]*\b" + re.escape(plain) + r"\s*\(", text))
    if len(hits) != 1:
        return None, f"{len(hits)} static definitions of {plain} in the text"
    d = _definition(text, plain)
    if d is None:
        return None, "definition not found in the C view"
    pre, params = d
    drop = _cc_drop_tokens(text)
    ret = " ".join(t for t in re.findall(r"[A-Za-z_]\w*|\*", pre) if t not in drop)
    if not ret:
        return None, "no return type"
    names = _param_names(params)
    if names is None:
        return None, f"parameter list not adaptable ({' '.join(params.split())})"
    m = hits[0]
    i, depth = m.end(), 1
    while i < len(text) and depth:
        depth += {"(": 1, ")": -1}.get(text[i], 0)
        i += 1
    j = text.find("{", i)
    if j < 0 or text[i:j].strip():
        return None, "no body after the parameter list"
    k, depth = j + 1, 1
    while k < len(text) and depth:
        depth += {"{": 1, "}": -1}.get(text[k], 0)
        k += 1
    call = f"{FWD_PREFIX}{plain}({', '.join(names)})"
    body = "{\n    " + (f"{call};" if ret == "void" else f"return {call};") + \
        "   /* DDKOBJ-REGCONV-FALLBACK-7: generated forwarder (ddkobj.py) */\n}"
    p = " ".join(params.split()) or "void"
    decl = f"{ret} {cc} {FWD_PREFIX}{plain}({p});\n"
    start = m.start() + len(m.group(1))
    return text[:start] + decl + text[start:j] + body + text[k:], None


def regconv_forwarder_recompile(u, helpers, pristine: bytes):
    """(object bytes with forwarders, {helper: cc}, None) or (None, None, refusal reason)."""
    import tempfile
    info, defs = u["info"], u["defs"]
    text, ccs = info["text"], {}
    for plain in helpers:
        tgt = defs.get(plain, plain)
        deco = wrapper_decoration(u["wrapper"].stem, tgt)
        cc = cc_of_decoration(deco) if deco else None
        if cc is None:
            return None, None, f"{plain}: no single C-named symbol of {tgt} in the VS2022 wrapper object"
        text, why = forwarder_source(text, plain, cc)
        if text is None:
            return None, None, f"{plain}: {why}"
        ccs[plain] = cc
    src = u["src"]
    tmp = pathlib.Path(tempfile.mkdtemp(prefix="ddkfwd_")) / src.name
    tmp.write_text(text, encoding="utf-8")
    r = M.compile_obj(tmp, info["flags"], info["lang"], info["toolchain"], errors_ok=True)
    if r[0] is None:
        return None, None, "forwarder compile failed: " + " ".join(r[1].split())[-300:]
    data = pathlib.Path(r[0]).read_bytes()
    before, after = _masked_funcs(CE.Coff(pristine)), _masked_funcs(CE.Coff(data))
    for name, v in before.items():
        if CE.undecorate(name) in helpers:
            continue
        if after.get(name) != v:
            return None, None, (f"the forwarder changes {name}'s bytes" if name in after
                                else f"the forwarder drops {name}")
    co = CE.Coff(data)
    for s in co.syms:
        pl = CE.undecorate(s.name)
        if s.sec > 0 and s.is_func and pl in helpers and s.cls == CE.IMAGE_SYM_CLASS_STATIC:
            s.name = s.name + "__ddkfwd"
        elif s.sec == 0 and pl.startswith(FWD_PREFIX) and pl[len(FWD_PREFIX):] in helpers:
            s.name = CE.redecorate(s.name, pl[len(FWD_PREFIX):])
    out = tmp.with_suffix(".fwd.obj")
    co.save(out)
    return out.read_bytes(), ccs, None


def x87_set():
    s = set()
    for line in (MOD / "x87_tus.txt").read_text().splitlines():
        line = line.strip()
        if line and not line.startswith("#"):
            s.add(pathlib.Path(line).stem.lower())
    return s


def recompile_wrappers(wrappers, vsdir: pathlib.Path, out: pathlib.Path):
    x87 = x87_set()
    groups = {"sse2": [w for w in wrappers if w.stem.lower() not in x87],
              "x87": [w for w in wrappers if w.stem.lower() in x87]}
    NL = "\n"
    pre = "" if os.environ.get("VCINSTALLDIR") else f'call "{VCVARS}" >nul' + NL
    body = "@echo off" + NL + pre + f'pushd "{SRC}"' + NL
    for g, ws in groups.items():
        if not ws:
            continue
        rsp = out / f"vsrc_{g}.rsp"
        rsp.write_text(NL.join('"' + str(w) + '"' for w in ws) + NL)
        extra = "/arch:IA32 " if g == "x87" else ""
        fo = str(vsdir) + "\\\\"
        body += (f'cl /nologo /EHa /W3 /O2 /DMASHED_STANDALONE {extra}/Ob0 /c /MP "/Fo{fo}" "@{rsp}"' + NL +
                 "if errorlevel 1 (popd & exit /b 1)" + NL)
    body += "popd" + NL + "exit /b 0" + NL
    bat = out / "vsrc_compile.bat"
    bat.write_text(body)
    # cl output read as bytes and decoded with replace. With text=True under PYTHONUTF8=1 a non-UTF-8 cl message
    # (the Spanish cl, OEM codepage) raised in the reader thread, r.stdout stayed None and the log write raised TypeError.
    r = subprocess.run(["cmd", "/c", str(bat)], capture_output=True)
    so = (r.stdout or b"").decode("mbcs", errors="replace")
    se = (r.stderr or b"").decode("mbcs", errors="replace")
    (out / "vsrc_compile.log").write_text(so + se, encoding="utf-8")
    if r.returncode != 0:
        raise SystemExit("wrapper recompile failed:" + NL + so[-3000:] + se[-2000:])


LUA_STDIO_SRC = SRC / "Match" / "PortTop_DdkLuaStdio.c"
LUA_STDIO_RENAME = {"_fprintf": "_ddklua_fprintf"}   # lstate.obj errormessage (deps/lua-4.0/src/lstate.c:36)


def lua_stdio_lib(out: pathlib.Path) -> tuple[pathlib.Path, list[str]]:
    """LUA-ERR-STDERR-IOB: a link-time copy of lua_4_0_ddk.lib whose stdio calls reach a working stream.

    The DDK headers spell stderr `(&_iob[2])` (legacy 0x20-byte FILE), so the DDK lstate.obj passes `__iob + 0x40`; in this
    link `__iob` is libucrt _file.obj's array of 0x38-byte __crt_stdio_stream_data, and UCRT _lock_file faults on that
    address (every Lua error was an AV). Every member's external `_fprintf` is renamed `_ddklua_fprintf` (only the symbol a
    relocation names changes, no code byte), defined by Match/PortTop_DdkLuaStdio.c, which maps `__iob + 0x20*k` to
    __acrt_iob_func(k) and logs stdout / stderr text to mashed_re.log. Returns (lib, extra link inputs)."""
    if str(HERE / "mathprobe") not in sys.path:
        sys.path.insert(0, str(HERE / "mathprobe"))
    import ddkcrt_rename as DCR  # noqa: E402
    src_lib = MOD / "deps" / "lua-4.0" / "lua_4_0_ddk.lib"
    work = out / "lua_stdio"
    if work.exists():
        shutil.rmtree(work)
    work.mkdir(parents=True)
    env = {"PATH": str(DCR.DDK / "bin"), "SystemRoot": r"C:\Windows"}
    libexe = str(DCR.DDK / "bin" / "lib.exe")
    members = subprocess.run([libexe, "/nologo", "/LIST", str(src_lib)], capture_output=True, text=True,
                             env=env).stdout.split()
    objs, renamed = [], []
    for mem in members:
        dst = work / pathlib.PureWindowsPath(mem).name
        subprocess.run([libexe, "/nologo", f"/EXTRACT:{mem}", f"/OUT:{dst}", str(src_lib)], capture_output=True,
                       text=True, env=env, check=True)
        co = CE.Coff.load(dst)
        hit = False
        for s in co.syms:
            if s.cls == CE.IMAGE_SYM_CLASS_EXTERNAL and s.sec == 0 and s.name in LUA_STDIO_RENAME:
                renamed.append(f"{dst.name}:{s.name}->{LUA_STDIO_RENAME[s.name]}")
                s.name = LUA_STDIO_RENAME[s.name]
                hit = True
        if hit:
            co.save(dst)
        objs.append(dst)
    lib = work / "lua_4_0_ddk_stdio.lib"
    subprocess.run([libexe, "/nologo", f"/OUT:{lib}"] + [str(p) for p in objs], capture_output=True, text=True,
                   env=env, check=True)
    (work / "renamed.txt").write_text("\n".join(renamed) + "\n")
    print(f"[ddkobj] lua stdio route: {len(members)} members, renamed {renamed}")
    return lib, renamed


# ------------------------------------------------------------------ pad-first layout (PAD-FIRST-LINK-LAYOUT, run 63)
# The B17 pad (exe_main.cpp g_b17_low_arena_pad, 10 MB of .bss) must cover the original's code range from 0x00401000 so
# the code trap (Compat/CodeTrap.cpp) traps all of it. In the default layout it is the tail of .data/.bss, after .text,
# .rdata and .data: in run 62 the exe below it reached 0x00441FFF, an untrapped head that grows with every bind
# (T2-STUDY-PADFIRST, re/orchestrator/UNCERTAIN_REGISTER.md). The object build now links the pad in its own
# uninitialized section (.b17pad), which link.exe places right after the code sections and before .rdata/.data, and
# drops it from a copy of exe_main.obj (symbol made undefined, .bss shrunk). The default VS2022 build is not touched.
# DDKOBJ_PADFIRST=0 links the old layout (A/B). After the link the layout is read back from the exe's section table and
# the link fails (rc 5) when the pad starts above 0x00401000 (the code sections alone grew past it).
PAD_SYM = "_g_b17_low_arena_pad"
PAD_SIZE = 0x00A00000
PAD_SECTION = ".b17pad"
ORIG_CODE_LO = 0x00401000


def padfirst_objs(out: pathlib.Path) -> dict:
    if os.environ.get("DDKOBJ_PADFIRST", "1") == "0":
        return {"on": False, "why": "DDKOBJ_PADFIRST=0"}
    src = DEF_OBJ / "exe_main.obj"
    pdir = out / "padfirst"
    pdir.mkdir(parents=True, exist_ok=True)
    try:
        co = CE.Coff.load(src)
    except Exception as e:   # noqa: BLE001
        return {"error": f"exe_main.obj not editable: {e}"}
    defs = [s for s in co.by_name(PAD_SYM) if s.defined]
    if len(defs) != 1:
        return {"error": f"{PAD_SYM}: {len(defs)} definitions in exe_main.obj (want 1)"}
    s = defs[0]
    sec = co.section(s.sec)
    if not (sec.flags & 0x80) or sec.rawptr:
        return {"error": f"{PAD_SYM} is in {sec.name} (flags {sec.flags:#x}), not an uninitialized section"}
    shrunk = s.value + PAD_SIZE == sec.size
    info = {"on": True, "bss_section": sec.name, "pad_offset": s.value, "bss_size": sec.size, "bss_shrunk": shrunk}
    if shrunk:   # the pad is the tail of exe_main.obj's .bss: drop its 10 MB there (SizeOfRawData at header +16)
        struct.pack_into("<I", co.d, sec.hdr_off + 16, sec.size - PAD_SIZE)
    s.sec, s.value = 0, 0   # undefined external: exe_main's references now bind to the pad section's symbol
    s.aux = b""
    edited = pdir / "exe_main.obj"
    co.save(edited)
    padobj = pdir / "b17pad.obj"
    CE.build_bss_obj(padobj, PAD_SECTION, PAD_SYM, PAD_SIZE)
    info["exe_main_obj"] = str(edited)
    info["pad_obj"] = str(padobj)
    print(f"[ddkobj] pad-first: {PAD_SYM} moved from exe_main.obj {sec.name}+{info['pad_offset']:#x} (size "
          f"{sec.size:#x}) to section {PAD_SECTION} ({'.bss shrunk' if shrunk else '.bss kept: other statics follow the pad, so its 10 MB stays as unused .bss'})")
    return info


def exe_layout(exe: pathlib.Path, map_path: pathlib.Path) -> dict:
    """Section table of the linked exe and the pad's place in it (from the PE headers and the map)."""
    d = exe.read_bytes()
    pe = struct.unpack_from("<I", d, 0x3C)[0]
    nsec = struct.unpack_from("<H", d, pe + 6)[0]
    optsz = struct.unpack_from("<H", d, pe + 20)[0]
    base = struct.unpack_from("<I", d, pe + 24 + 28)[0]
    secs = []
    for i in range(nsec):
        o = pe + 24 + optsz + 40 * i
        name = d[o:o + 8].rstrip(b"\0").decode("latin-1")
        vsize, va = struct.unpack_from("<II", d, o + 8)
        chars = struct.unpack_from("<I", d, o + 36)[0]
        secs.append({"name": name, "lo": base + va, "hi": base + va + vsize, "chars": chars})
    syms, _ = read_map(map_path)
    pad = syms.get(PAD_SYM)
    lay = {"image_base": base, "sections": [{**s, "lo": f"{s['lo']:#010x}", "hi": f"{s['hi']:#010x}",
                                              "chars": f"{s['chars']:#010x}"} for s in secs]}
    if pad is None:
        lay["error"] = f"{PAD_SYM} not in the map"
        return lay
    pad_lo = (pad + 0xFFF) & ~0xFFF
    lay["pad"] = f"{pad:#010x}..{pad + PAD_SIZE - 1:#010x}"
    lay["pad_section"] = next((s["name"] for s in secs if s["lo"] <= pad < s["hi"]), "?")
    lay["below_pad_original_range"] = (f"{ORIG_CODE_LO:#010x}..{pad_lo - 1:#010x}" if pad_lo > ORIG_CODE_LO else "none")
    lay["below_pad_pages"] = max(0, (pad_lo - ORIG_CODE_LO) >> 12)
    code_hi = max((s["hi"] for s in secs if s["lo"] < pad), default=base)
    lay["exe_below_pad_end"] = f"{code_hi:#010x}"
    lay["headroom_to_0x00401000"] = ORIG_CODE_LO - pad_lo
    return lay


def do_link(out: pathlib.Path):
    exe = out / "mashed_re_ddk.exe"
    mp = out / "mashed_re_ddk.map"
    o = BUILD
    q = '"'
    extra = " ".join(q + str(o / n) + q for n in ("mashed_re.res", "QhullBridge_exe.obj", "RwBridge_exe.obj",
                                                  "RwRasterBridge_exe.obj", "RwSceneBuild_exe.obj",
                                                  "RwRaceSubmit_exe.obj", "RwRaceFx_exe.obj", "RwApiBind_exe.obj"))
    lua_lib, lua_renamed = lua_stdio_lib(out)   # LUA-ERR-STDERR-IOB
    lua_shim = out / "lua_stdio" / "PortTop_DdkLuaStdio.obj"
    shim_cc = (f'cl /nologo /c /O2 /W3 /D_CRT_SECURE_NO_WARNINGS /Fo"{lua_shim}" "{LUA_STDIO_SRC}"\n'
               "if errorlevel 1 (popd & exit /b 1)\n") if lua_renamed else ""
    if lua_renamed:
        extra += f' "{lua_shim}"'
    libs = f'user32.lib d3d9.lib gdi32.lib {os.environ.get("DDKOBJ_EXTRA_LIBS", "")} "{MOD / "deps" / "qhull-2002.1" / "qhull_2002_1.lib"}" ' \
           f'"{MOD / "deps" / "librw" / "librw_d3d9.lib"}" "{lua_lib}" legacy_stdio_definitions.lib'
    ddkcrt_lib = BUILD / "ddkcrt_exe" / "ddkcrt_exe.lib"   # BIND-DDKCRT-ROUTE: the default link's ddkcrt route members
    if ddkcrt_lib.exists():
        libs += f' "{ddkcrt_lib}"'
    linkcmd = (f'cl /nologo /EHa /W3 /O2 /DMASHED_STANDALONE /Fe"{exe}" @"{out / "link_ddk.rsp"}" {extra} '
               f'/link /SUBSYSTEM:WINDOWS /BASE:0x10000 /FIXED:NO /DYNAMICBASE:NO /MAP:"{mp}" '
               f'/DELAYLOAD:d3d9.dll /DELAYLOAD:dinput8.dll /NODEFAULTLIB:libc.lib {libs}')
    bat = out / "link_ddk.bat"
    pre = "" if os.environ.get("VCINSTALLDIR") else f'call "{VCVARS}" >nul\n'
    bat.write_text("@echo off\n" + pre + f'pushd "{SRC}"\n' + shim_cc + linkcmd +"\nset RC=%errorlevel%\npopd\nexit /b %RC%\n")
    r = subprocess.run(["cmd", "/c", str(bat)], capture_output=True, text=True)
    (out / "link_ddk.log").write_text(r.stdout + r.stderr)
    print(r.stdout[-6000:] + r.stderr[-2000:])
    print(f"[ddkobj] link rc={r.returncode} -> {exe if r.returncode == 0 else '(failed)'}")
    if r.returncode != 0:
        return r.returncode
    lay = exe_layout(exe, mp)   # PAD-FIRST-LINK-LAYOUT: the pad's place in the linked image
    lay["padfirst"] = os.environ.get("DDKOBJ_PADFIRST", "1") != "0"
    (out / "padfirst_layout.json").write_text(json.dumps(lay, indent=1))
    print(f"[ddkobj] layout: pad {lay.get('pad')} in {lay.get('pad_section')}; exe below the pad ends "
          f"{lay.get('exe_below_pad_end')}; untrapped original range below the pad: {lay.get('below_pad_original_range')}"
          f" ({lay.get('below_pad_pages')} pages); headroom to 0x00401000: {lay.get('headroom_to_0x00401000')} bytes")
    if lay.get("error"):
        print(f"[ddkobj] FATAL layout: {lay['error']}")
        return 5
    if lay["padfirst"] and lay["below_pad_pages"]:
        print("[ddkobj] FATAL pad-first: the code sections reach past 0x00401000, the pad no longer covers the "
              "original code range (fail-closed; see PAD-FIRST-LINK-LAYOUT RESULT for the merge-into-pad fallback)")
        return 5
    return 0


# ------------------------------------------------------------------ post-link byte check
def read_map(mp: pathlib.Path):
    syms = {}
    pref = None
    for line in mp.read_text(errors="replace").splitlines():
        m = re.match(r"\s*Preferred load address is ([0-9a-fA-F]+)", line)
        if m:
            pref = int(m.group(1), 16)
        m = re.match(r"\s*[0-9a-fA-F]{4}:[0-9a-fA-F]{8}\s+(\S+)\s+([0-9a-fA-F]{8})\s", line)
        if m:
            syms.setdefault(m.group(1), int(m.group(2), 16))
            objm = re.search(r"\s(\S+\.obj)\s*$", line)
            if objm:
                syms.setdefault((m.group(1), objm.group(1).lower()), int(m.group(2), 16))
    return syms, pref


def main_check(a):
    import pefile
    out = pathlib.Path(a.out).resolve()
    rep = json.loads((out / "ddkobj_build.json").read_text())
    syms, _pref = read_map(out / "mashed_re_ddk.map")
    pe = pefile.PE(str(out / "mashed_re_ddk.exe"), fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    img = pe.get_memory_mapped_image()
    ope = M.pe()
    obase = ope.OPTIONAL_HEADER.ImageBase
    oimg = ope.get_memory_mapped_image()
    rows = []
    for u in rep["units"]:
        if u["status"] != "ok":
            continue
        co = CE.Coff.load(u["obj"])
        for d in u["defs"]:
            rva = int(d["rva"], 16)
            sec = co.section(d["sec"])
            n = len(sec.data)
            va = syms.get((d["exe"], pathlib.Path(u["obj"]).name.lower()))
            row = {"rva": d["rva"], "exe_symbol": d["exe"], "src": u["src"], "size": n}
            if va is None:
                row["result"] = "not-in-map"
                rows.append(row)
                continue
            got = img[va - base:va - base + n]
            want = oimg[rva - obase:rva - obase + n]
            mask = bytearray(n)
            exact_abs = 0
            fnaddr_names = {x["name"] for x in u.get("undef", []) if x.get("class") == "fn-addr"}
            fn_ok, fn_bad = 0, []
            for (off, si, typ) in sec.relocs:
                tsym = co.slots[si]
                w = 4
                if tsym is not None and tsym.name in fnaddr_names and typ == CE.REL_I386_DIR32:
                    # DDKOBJ-ADDR-REGISTERED: the linked dword must be the exe body's address (masked in the compare,
                    # since the original holds its own code address there)
                    tva = syms.get(tsym.name)
                    got_d = struct.unpack_from("<I", img, va - base + off)[0]
                    if tva is not None and got_d == tva:
                        fn_ok += 1
                    else:
                        fn_bad.append(f"+0x{off:x}:{tsym.name}=0x{got_d:08x}")
                if tsym is not None and tsym.name.startswith("__ddkabs_") and typ == CE.REL_I386_DIR32:
                    exact_abs += 1       # absolute data address: compared, not masked
                    continue
                for k in range(off, min(off + w, n)):
                    mask[k] = 1
            diff = [k for k in range(n) if not mask[k] and got[k] != want[k]]
            row.update({"exe_va": f"0x{va:08x}", "relocs_masked": sum(1 for r in sec.relocs) - exact_abs,
                        "abs_data_refs_exact": exact_abs, "diff_bytes": len(diff),
                        "result": "IDENTICAL" if not diff else "DIFFERENT",
                        "first_diff": f"+0x{diff[0]:x}" if diff else ""})
            if fnaddr_names:
                row["fn_addr_refs_ok"] = fn_ok
                row["fn_addr_refs_bad"] = ";".join(fn_bad)
            # the wrapper's VS copy must be gone from the image (dead, /OPT:REF) or at least not be the bound name
            row["vs_copy_in_map"] = (d["exe"] + "__vs") in syms
            rows.append(row)
    with open(out / "BYTECHECK.tsv", "w", newline="", encoding="utf-8") as fh:
        cols = ["rva", "exe_symbol", "exe_va", "size", "relocs_masked", "abs_data_refs_exact", "diff_bytes", "result",
                "first_diff", "vs_copy_in_map", "fn_addr_refs_ok", "fn_addr_refs_bad", "src"]
        w = csv.DictWriter(fh, cols, delimiter="\t", extrasaction="ignore")
        w.writeheader()
        for r in rows:
            w.writerow(r)
    c = collections.Counter(r["result"] for r in rows)
    print(f"[ddkobj check] {dict(c)} -> {out / 'BYTECHECK.tsv'}")
    # DDKOBJ-TRAIN: one summary the merge train reports (IDENTICAL count, refusals, differences)
    st = collections.Counter(u["status"] for u in rep["units"])
    PROV = load_provisional()
    summ = {"identical": c.get("IDENTICAL", 0), "different": c.get("DIFFERENT", 0),
            "not_in_map": c.get("not-in-map", 0), "functions": len(rows),
            "provisional_units_skipped": st.get("skip:provisional", 0),
            # DDKOBJ-PROV-MIXED-UNIT: provisional functions of linked units that keep their VS2022 body
            "provisional_functions_vs2022_in_linked_units": sorted(
                x for u in rep["units"] if u["status"] == "ok" for x in u.get("provisional_externalized", [])),
            "units": len(rep["units"]), "units_linked": st.get("ok", 0),
            "refusals": {k: v for k, v in sorted(st.items()) if k.startswith("fail:")},
            "skips": {k: v for k, v in sorted(st.items()) if k.startswith("skip:")},
            # L-178: IDENTICAL functions whose rva also has a listed provisional body (another exe body, not this unit's
            # source). They are pre-bound: never report them as "the path runs matched bytes".
            "dual_body_rvas": sorted(r["rva"] for r in rows if r["result"] == "IDENTICAL" and _dual(PROV, r)),
            "different_rvas": sorted(r["rva"] for r in rows if r["result"] == "DIFFERENT"),
            "not_in_map_rvas": sorted(r["rva"] for r in rows if r["result"] == "not-in-map"),
            # DDKOBJ-ADDR-REGISTERED: function addresses a DDK body passes as data, bound to exe bodies
            "fn_addr_refs_ok": sum(r.get("fn_addr_refs_ok", 0) for r in rows),
            "fn_addr_refs_bad": [r["rva"] + " " + r["fn_addr_refs_bad"] for r in rows if r.get("fn_addr_refs_bad")]}
    (out / "ddkobj_summary.json").write_text(json.dumps(summ, indent=1))
    ref = ",".join(f"{k[5:]}={v}" for k, v in summ["refusals"].items()) or "none"
    print(f"[ddkobj summary] IDENTICAL {summ['identical']}/{summ['functions']}  DIFFERENT {summ['different']} "
          f"[{' '.join(summ['different_rvas'])}]  not-in-map {summ['not_in_map']}  units linked "
          f"{summ['units_linked']}/{summ['units']}  refusals {sum(summ['refusals'].values())} ({ref})  "
          f"provisional kept VS2022 {summ['provisional_units_skipped']} units + "
          f"{len(summ['provisional_functions_vs2022_in_linked_units'])} fns in linked units  "
          f"dual body {len(summ['dual_body_rvas'])} (IDENTICAL, rva also has a listed provisional body: pre-bound)  "
          f"fn-addr refs ok {summ['fn_addr_refs_ok']} bad {len(summ['fn_addr_refs_bad'])}")
    return 0


def _dual(prov, row):
    r = int(row["rva"], 16)
    return r in prov and not prov_applies(prov, r, row.get("src"))


# ------------------------------------------------------------------ selftest (DDKOBJ-TRAIN)
# Four fixture units outside the tree (temp dir, wrappers fed through DDKOBJ_EXTRA_WRAPPERS, RVAs in the PE header
# range 0x00400010..0x00400050 so no real unit is selected with them). Needs the default build's objects (link.rsp)
# and tools\vc7ddk, like `build`.
_ST_MGPRE = ("#ifndef MATCH_PREAMBLE\n#define MATCH_PREAMBLE\n#ifdef __cplusplus\n"
             "#define MGLOBAL(T, n, a) static T &n = *(T *)(a)\n"
             "#define MGLOBALA(T, n, N, a) static T (&n)[N] = *(T (*)[N])(a)\n#else\n"
             "#define MGLOBAL(T, n, a) extern T n\n#define MGLOBALA(T, n, N, a) extern T n[N]\n"
             "#endif\n#endif\n")
_ST_SRC = {
    # an object that registers an SEH handler (__try/__except -> __except_handler3 + .sxdata): fails the build
    "seh": ("0x00400010", "int FUN_00400010(int a)\n{\n    int r = 0;\n    __try { r = 100 / a; }\n"
                          "    __except (1) { r = -1; }\n    return r;\n}\n",
            "#define FUN_00400010 DdkSt_Seh\n"),
    # a callee bound by a function-like #define the tool does not parse (arguments swapped): fails the build
    "def": ("0x00400020", "int FUN_00400030(int a, int b);\nint FUN_00400020(int a)\n{\n"
                          "    return FUN_00400030(a, 2) + 1;\n}\n",
            "#define FUN_00400020 DdkSt_Def\n#define FUN_00400030(a, b) DdkSt_Callee((b), (a))\n"),
    # a data name the wrapper re-binds to a port cell: the unit is refused, the build goes on
    "port": ("0x00400040", "#ifndef MATCH_PORT\nextern int DAT_00400044;\n#endif\nint FUN_00400040(void)\n{\n    return DAT_00400044 + 1;\n}\n",
             "#define FUN_00400040 DdkSt_Port\n#define DAT_00400044 (g_ddkst_cell)\n"),
    # a data name the wrapper binds to its own address through a k_ constant: parsed, linked as data-abs
    "same": ("0x00400050", "#ifndef MATCH_PORT\nextern int DAT_00400054;\n#endif\nint FUN_00400050(void)\n{\n    return DAT_00400054 + 1;\n}\n",
             "static const std::uintptr_t k_00400054 = 0x00400054u;\n#define FUN_00400050 DdkSt_Same\n"
             "#define DAT_00400054 (*reinterpret_cast<const int*>(k_00400054))\n"),
    # DDKOBJ-REGCONV: a static MATCH function cl 13.00 gives a private register convention (stand-in caller in C only).
    # No VS2022 wrapper object exists for the fixture, so no adapter: the body links as __ddkreg_00400060.
    "reg": ("0x00400060", "#ifdef __cplusplus\n#define MATCH_STATIC\n#else\n#define MATCH_STATIC static\n#endif\n"
                          "MATCH_STATIC int FUN_00400060(int row, int id)\n{\n  switch (id) {\n"
                          "  case 2: return row * 3;\n  case 3: return row + 7;\n  case 4: return row ^ 9;\n"
                          "  case 6: return row - 5;\n  }\n  return 0;\n}\n"
                          "#ifndef __cplusplus\nint ddkst_standin(int a, int b)\n{\n"
                          "  return FUN_00400060(a, b) + FUN_00400060(b, a);\n}\n#endif\n",
            "#define FUN_00400060 DdkSt_Reg\n"),
    # DDKOBJ-CELLS: a wrapper MGLOBAL in the preamble's original-address form: accepted, the global links as data-abs
    "mgaddr": ("0x00400080", _ST_MGPRE + "MGLOBAL(int, DAT_00400084, 0x00400084);\nint FUN_00400080(void)\n{\n"
                             "    return DAT_00400084 + 1;\n}\n",
               "#define FUN_00400080 DdkSt_MgAddr\n#define MATCH_PREAMBLE 1\n"
               "#define MGLOBAL(T, n, a) static T &n = *(T *)(a)\n"),
    # DDKOBJ-CRTMATH: a DDK object that calls CRT math (/O2 emits the intrinsic forms __CIsin / __CIcos): its references
    # are renamed to the renamed DDK libc objects (_ddkcrt__CIsin ...), not left to the VS2022 CRT
    "math": ("0x004000a0", "double sin(double);\ndouble cos(double);\n#pragma function(sin, cos)\ndouble FUN_004000a0(double x)\n{\n    return sin(x) + cos(x);\n}\n",
             "#define FUN_004000a0 DdkSt_Math\n"),
    # CRT-MATH-FINAL-FORM: a DDK object that calls an original CRT math entry by its address name (FUN_004a3090 = _floor,
    # crtmath_bind.tsv) binds to the renamed DDK body _ddkcrt_floor, class ddkcrt-rva
    "mathrva": ("0x004000d0", "double FUN_004a3090(double x);\ndouble FUN_004000d0(double x)\n{\n"
                              "    return FUN_004a3090(x) + 1.0;\n}\n",
                "#define FUN_004000d0 DdkSt_MathRva\n"),
    # DDKOBJ-PROV-MIXED-UNIT: one unit, a linked function (0x004000b0) that calls a provisional one (0x004000c0, listed
    # through DDKOBJ_EXTRA_PROVISIONAL by the selftest): only 0x004000b0 is defined by the DDK object, the provisional
    # copy goes dead and the call binds to the exe name DdkSt_ProvB (the VS2022 body)
    "provmix": ("0x004000b0", "// MATCH: 0x004000c0 FUN_004000c0\n#pragma auto_inline(off)\nint FUN_004000c0(int a)\n{\n    return a * 7 + 3;\n}\n"
                              "int FUN_004000b0(int a)\n{\n    return FUN_004000c0(a + 1) ^ 5;\n}\n",
                "#define FUN_004000b0 DdkSt_ProvA\n#define FUN_004000c0 DdkSt_ProvB\n"),
    # DDKOBJ-CELLS: a wrapper MGLOBAL through a cell indirection (the DDKOBJ-SPIKE refusal): still refused, not fatal
    "mgcell": ("0x00400090", _ST_MGPRE + "MGLOBAL(int, DAT_00400094, 0x00400094);\nint FUN_00400090(void)\n{\n"
                             "    return DAT_00400094 + 1;\n}\n",
               "#define FUN_00400090 DdkSt_MgCell\n#define MATCH_PREAMBLE 1\nstatic int g_ddkst_mgcell = 0;\n"
               "#define MATCH_CELL_DAT_00400094 (&g_ddkst_mgcell)\n"
               "#define MGLOBAL(T, n, a) static T &n = *(T *)(MATCH_CELL_##n)\n"),
    # DDKOBJ-ADDR-REGISTERED: a function named as data and passed by address (the 0x00440bc0 registrar form). The wrapper
    # #defines it to an exe function: the reference binds to that body (fn-addr). FUN_00400108 has no #define: data-abs.
    "fnaddr": ("0x00400100", "extern unsigned char FUN_00400104;\nextern unsigned char FUN_00400108;\n"
                             "void FUN_004000f0(void *p);\nint FUN_00400100(void)\n{\n    FUN_004000f0(&FUN_00400104);\n"
                             "    FUN_004000f0(&FUN_00400108);\n    return 0;\n}\n",
               "#define FUN_00400100 DdkSt_FnAddr\n#define FUN_00400104 PortTop_Bound_0047a180\n"
               "#define FUN_004000f0 PortTop_Bound_0047b980\n"),
    # the same with an exe name the default link does not define: fail:unbindable-callee (VS2022 body), not fatal
    "fnaddrnx": ("0x00400110", "extern unsigned char FUN_00400114;\nvoid FUN_004000f0(void *p);\nint FUN_00400110(void)\n{\n"
                               "    FUN_004000f0(&FUN_00400114);\n    return 0;\n}\n",
                 "#define FUN_00400110 DdkSt_FnAddrNx\n#define FUN_00400114 DdkSt_NoSuchExeFunction\n"
                 "#define FUN_004000f0 PortTop_Bound_0047b980\n"),
    # the C-unit preamble form: MGLOBAL suppressed (enum), each name #defined at the source's address: accepted
    "mgenum": ("0x00400120", _ST_MGPRE + "MGLOBAL(int, DAT_00400124, 0x00400124);\nint FUN_00400120(void)\n{\n"
                             "    return DAT_00400124 + 1;\n}\n",
               "#define FUN_00400120 DdkSt_MgEnum\n#define MATCH_PREAMBLE 1\n#define MGLOBAL(T, n, a) enum { mglobal_##n }\n"
               "#define MGLOBALA(T, n, N, a) enum { mglobala_##n }\n#define DAT_00400124 (*(int *)0x00400124u)\n"),
    # the same form with the name #defined at another address: refused, not fatal
    "mgenumbad": ("0x00400130", _ST_MGPRE + "MGLOBAL(int, DAT_00400134, 0x00400134);\nint FUN_00400130(void)\n{\n"
                                "    return DAT_00400134 + 1;\n}\n",
                  "#define FUN_00400130 DdkSt_MgEnumBad\n#define MATCH_PREAMBLE 1\n#define MGLOBAL(T, n, a) enum { mglobal_##n }\n"
                  "#define DAT_00400134 (*(int *)0x00400138u)\n"),
    # DDKOBJ-STATIC-GLOBALS: an original global the C view holds as a file-static (pilot finding 2) and the port view
    # maps with MGLOBAL at its own address: every reference binds to __ddkabs_<addr>, the private copy goes dead.
    # The array form keeps its element addend on the repointed relocation.
    "stat": ("0x00400140", _ST_MGPRE + "#ifndef __cplusplus\nstatic int DAT_00400144;\nstatic int DAT_00400148[4];\n#else\n"
                           "MGLOBAL(int, DAT_00400144, 0x00400144);\nMGLOBALA(int, DAT_00400148, 4, 0x00400148);\n#endif\n"
                           "int FUN_00400140(int a)\n{\n    DAT_00400144 += a;\n    DAT_00400148[2] = a;\n"
                           "    return DAT_00400144 + DAT_00400148[3];\n}\n",
             "#define FUN_00400140 DdkSt_Stat\n#define MATCH_PREAMBLE 1\n"
             "#define MGLOBAL(T, n, a) static T &n = *(T *)(a)\n"
             "#define MGLOBALA(T, n, N, a) static T (&n)[N] = *(T (*)[N])(a)\n"),
    # a file-static with no MGLOBAL in the source (the port keeps a private copy too): refused, not fatal
    "statnomg": ("0x00400150", "static int DAT_00400154;\nint FUN_00400150(int a)\n{\n    DAT_00400154 += a;\n"
                               "    return DAT_00400154;\n}\n",
                 "#define FUN_00400150 DdkSt_StatNoMg\n"),
    # a file-static whose MGLOBAL names another address: refused, not fatal
    "statbad": ("0x00400160", _ST_MGPRE + "#ifndef __cplusplus\nstatic int DAT_00400164;\n#else\n"
                              "MGLOBAL(int, DAT_00400164, 0x00400168);\n#endif\nint FUN_00400160(int a)\n{\n"
                              "    DAT_00400164 += a;\n    return DAT_00400164;\n}\n",
                "#define FUN_00400160 DdkSt_StatBad\n#define MATCH_PREAMBLE 1\n"
                "#define MGLOBAL(T, n, a) static T &n = *(T *)(a)\n"),
}


def _st_write(tmp: pathlib.Path):
    (tmp / "re" / "match").mkdir(parents=True, exist_ok=True)
    (tmp / "w").mkdir(exist_ok=True)
    wr = []
    for k, (rva, body, defs) in _ST_SRC.items():
        fn = "FUN_" + rva[2:]
        (tmp / "re" / "match" / f"ddkst_{k}.c").write_text(f"// FLAGS: /O2\n// MATCH: {rva} {fn}\n" + body)
        w = tmp / "w" / f"DdkSt_{k}.cpp"
        w.write_text("#include <cstdint>\n#ifdef MASHED_STANDALONE\n#define MATCH_PORT 1\n" + defs +
                     'extern "C" {\n#include "../re/match/ddkst_' + k + '.c"\n}\n#endif\n')
        wr.append(str(w))
    return wr


def main_selftest(a):
    import tempfile
    fails = []

    def check(ok, what):
        print(f"[ddkobj selftest] {'PASS' if ok else 'FAIL'}: {what}")
        if not ok:
            fails.append(what)
    # pure classification
    kc = {"k_00400054": 0x00400054}
    check(classify_unparsed_define("DAT_00400054", " (*reinterpret_cast<const int*>(k_00400054))", kc, "x")
          == "@samedata", "k_ constant naming the same address -> @samedata")
    check(classify_unparsed_define("DAT_00400054", " (g_cell)", kc, "x").startswith("@portdata:"),
          "data name bound to a port cell -> @portdata")
    check(classify_unparsed_define("DAT_00400054", " (*(int*)0x00400058u)", kc, "x").startswith("@unparsed:"),
          "data name bound to another address in an unparsed form -> @unparsed")
    check(classify_unparsed_define("FUN_00400030", "(a, b) DdkSt_Callee((b), (a))", kc, "x").startswith("@unparsed:"),
          "function-like define with the arguments swapped -> @unparsed")
    check(fnlike_target("name, ...", "FUN_0042a5d0(name)") == "FUN_0042a5d0",
          "variadic tail dropped (PortTop_004039c0.cpp form) -> parsed, binds FUN_0042a5d0")
    check(fnlike_target("a, ...", "T((a), __VA_ARGS__)") == "T", "variadic tail forwarded -> parsed")
    check(fnlike_target("a, b", "T((b), (a))") is None, "swapped arguments -> not parsed")
    # DDKOBJ-REGCONV adapter generator (pure text)
    src = ("#define MATCH_STATIC static\n#define MATCH_ECX\ntypedef struct E E;\n"
           "MATCH_STATIC void MATCH_ECX FUN_00400070(E *e, float v[3])\n{\n}\n"
           "static int FUN_00400074(int)\n{\n  return 0;\n}\nstatic int FUN_00400078(int a, ...)\n{\n  return a;\n}\n")
    a7, _w = regconv_adapter(src, "FUN_00400070", "__fastcall")
    check(a7 is not None and "void __fastcall __ddkadapt_FUN_00400070(E *e, float v[3])" in a7 and
          "FUN_00400070(e, v);" in a7 and "return" not in a7, f"adapter: void fastcall, array param ({a7!r})")
    check(regconv_adapter(src, "FUN_00400074", "__cdecl")[0] is None, "adapter: unnamed parameter -> refused")
    check(regconv_adapter(src, "FUN_00400078", "__cdecl")[0] is None, "adapter: variadic -> refused")
    # DDKOBJ-REGCONV-FALLBACK-7 forwarder generator (pure text)
    fsrc = ("#ifndef __cplusplus\nstatic int FUN_00400090(char *name)\n{\n    int f = 0;\n    if (name) { f = 1; }\n"
            "    return f;\n}\n#else\nint FUN_00400090(char *name);\n#endif\n"
            "static void FUN_00400094(short *a, float *b)\n{\n    a[0] = 0;\n}\n")
    f1, _w = forwarder_source(fsrc, "FUN_00400090", "__cdecl")
    check(f1 is not None and "int __cdecl __ddkfwd_FUN_00400090(char *name);\nstatic int FUN_00400090(char *name)\n{"
          in f1 and "return __ddkfwd_FUN_00400090(name);" in f1 and "f = 1" not in f1 and
          "#else\nint FUN_00400090(char *name);" in f1, f"forwarder: int, body replaced, port view kept ({f1!r})")
    f2, _w = forwarder_source(fsrc, "FUN_00400094", "__stdcall")
    check(f2 is not None and "void __stdcall __ddkfwd_FUN_00400094(short *a, float *b);" in f2 and
          "__ddkfwd_FUN_00400094(a, b);" in f2 and "return __ddkfwd" not in f2 and "a[0] = 0" not in f2,
          "forwarder: void stdcall")
    check(forwarder_source(fsrc + "static int FUN_00400090(char *name)\n{\n    return 0;\n}\n", "FUN_00400090",
                           "__cdecl")[0] is None, "forwarder: two static definitions -> refused")
    check([cc_of_decoration(x) for x in ("_a", "_a@8", "@a@4")] == ["__cdecl", "__stdcall", "__fastcall"],
          "decoration -> calling convention")
    tmp = pathlib.Path(tempfile.mkdtemp(prefix="ddkst_"))
    os.environ["DDKOBJ_EXTRA_WRAPPERS"] = os.pathsep.join(_st_write(tmp))
    try:
        def run(keys, tag):
            out = tmp / ("out_" + tag)
            ns = argparse.Namespace(units=",".join(_ST_SRC[k][0] for k in keys), units_file="", matched_only=False,
                                    out=str(out), link=False)
            rc = main_build(ns)
            rep = json.loads((out / "ddkobj_build.json").read_text())
            by = {}
            for u in rep["units"]:
                for k in keys:
                    if u["src"].endswith(f"ddkst_{k}.c") or pathlib.Path(u["src"]).name == f"ddkst_{k}.c":
                        by[k] = u
            return rc, rep, by
        rc, rep, by = run(["seh", "def", "port", "same"], "all")
        check(rc == 3, f"all four fixtures: build returns 3 (got {rc})")
        check(by.get("seh", {}).get("status") == "fail:seh-unmarked" and by["seh"].get("fatal"),
              f"SEH object -> fail:seh-unmarked, fatal ({by.get('seh', {}).get('status')}: {by.get('seh', {}).get('evidence')})")
        check(by.get("def", {}).get("status") == "fail:unparsed-wrapper-define" and by["def"].get("fatal"),
              f"unparsed #define -> fail:unparsed-wrapper-define, fatal ({by.get('def', {}).get('evidence')})")
        check(by.get("port", {}).get("status") == "fail:wrapper-redefines-globals" and not by["port"].get("fatal"),
              "port-cell data #define -> fail:wrapper-redefines-globals, not fatal")
        check(by.get("same", {}).get("status") == "ok", f"k_ same-address data #define -> ok ({by.get('same', {}).get('status')})")
        check(len(rep.get("fatal", [])) == 2, f"build json lists 2 fatal units ({len(rep.get('fatal', []))})")
        rc, rep, by = run(["port", "same", "mgaddr", "mgcell"], "clean")
        check(rc == 0, f"without the two fatal fixtures the build goes on (rc {rc})")
        # DDKOBJ-CELLS
        und = {x["orig"]: x for x in by.get("mgaddr", {}).get("undef", [])}
        check(by.get("mgaddr", {}).get("status") == "ok" and
              und.get("DAT_00400084", {}).get("name") == "__ddkabs_00400084",
              f"original-address MGLOBAL -> ok, __ddkabs_00400084 ({by.get('mgaddr', {}).get('status')}: "
              f"{und.get('DAT_00400084')})")
        check(by.get("mgcell", {}).get("status") == "fail:wrapper-redefines-globals" and
              not by["mgcell"].get("fatal"), f"cell MGLOBAL -> fail:wrapper-redefines-globals, not fatal "
              f"({by.get('mgcell', {}).get('status')})")
        und = {x["orig"]: x for x in by.get("same", {}).get("undef", [])}
        check(und.get("DAT_00400054", {}).get("class") == "data-abs" and
              und["DAT_00400054"]["name"] == "__ddkabs_00400054", f"same-address data binds to __ddkabs_00400054 ({und.get('DAT_00400054')})")
        check(by.get("same", {}).get("safeseh_marked") is True, "non-SEH object is marked @feat.00")
        # DDKOBJ-ADDR-REGISTERED
        rc, rep, by = run(["fnaddr", "fnaddrnx", "mgenum", "mgenumbad"], "addrreg")
        check(rc == 0, f"address-registration fixtures: build goes on (rc {rc})")
        und = {x["orig"]: x for x in by.get("fnaddr", {}).get("undef", [])}
        check(by.get("fnaddr", {}).get("status") == "ok" and
              und.get("FUN_00400104", {}).get("class") == "fn-addr" and
              und["FUN_00400104"]["name"] == "_PortTop_Bound_0047a180",
              f"function passed by address, wrapper-bound -> fn-addr _PortTop_Bound_0047a180 "
              f"({by.get('fnaddr', {}).get('status')}: {und.get('FUN_00400104')})")
        check(und.get("FUN_00400108", {}).get("class") == "data-abs" and
              und["FUN_00400108"]["name"] == "__ddkabs_00400108",
              f"function passed by address, no wrapper #define -> data-abs __ddkabs_00400108 ({und.get('FUN_00400108')})")
        und = {x["orig"]: x for x in by.get("fnaddrnx", {}).get("undef", [])}
        check(by.get("fnaddrnx", {}).get("status") == "fail:unbindable-callee" and not by["fnaddrnx"].get("fatal") and
              und.get("FUN_00400114", {}).get("class") == "unbound:fn-addr",
              f"fn-addr to a name the exe does not define -> fail:unbindable-callee, not fatal "
              f"({by.get('fnaddrnx', {}).get('status')}: {und.get('FUN_00400114')})")
        und = {x["orig"]: x for x in by.get("mgenum", {}).get("undef", [])}
        check(by.get("mgenum", {}).get("status") == "ok" and
              und.get("DAT_00400124", {}).get("name") == "__ddkabs_00400124",
              f"enum-form MGLOBAL, name at its own address -> ok, __ddkabs_00400124 "
              f"({by.get('mgenum', {}).get('status')}: {und.get('DAT_00400124')})")
        check(by.get("mgenumbad", {}).get("status") == "fail:wrapper-redefines-globals" and
              not by["mgenumbad"].get("fatal") and "DAT_00400134@0x00400134" in by["mgenumbad"].get("evidence", ""),
              f"enum-form MGLOBAL, name at another address -> refused, not fatal "
              f"({by.get('mgenumbad', {}).get('status')}: {by.get('mgenumbad', {}).get('evidence')})")
        check(not MGLOBAL_ENUM_RE.match("#define MGLOBAL(T, n, a) enum { other_##n }") and
              bool(MGLOBAL_ENUM_RE.match("#define MGLOBALA(T, n, N, a) enum { mglobala_##n }")),
              "MGLOBAL_ENUM_RE: only the two exact enum forms")
        # DDKOBJ-STATIC-GLOBALS
        rc, rep, by = run(["stat", "statnomg", "statbad"], "statglob")
        check(rc == 0, f"static-global fixtures: build goes on (rc {rc})")
        s_ = by.get("stat", {})
        sg = {x["name"]: x for x in s_.get("static_globals", [])}
        check(s_.get("status") == "ok" and sg.get("DAT_00400144", {}).get("ddk") == "__ddkabs_00400144" and
              sg["DAT_00400144"].get("refs", 0) >= 1 and sg.get("DAT_00400148", {}).get("ddk") == "__ddkabs_00400148"
              and sg["DAT_00400148"].get("refs", 0) >= 1,
              f"file-static + MGLOBAL at its own address -> ok, bound to __ddkabs_00400144 / __ddkabs_00400148 "
              f"({s_.get('status')}: {s_.get('static_globals')})")
        sco = CE.Coff.load(s_["obj"]) if s_.get("obj") else None
        left, abs_rel = [], []
        for x in (sco.sections if sco else []):
            if x.name.startswith(".debug"):
                continue
            for off, si, _typ in x.relocs:
                tn = sco.slots[si].name if sco.slots[si] is not None else ""
                if "DAT_0040014" in tn:
                    left.append(tn)
                if tn.startswith("__ddkabs_0040014"):
                    abs_rel.append((tn, struct.unpack_from("<i", bytes(x.data), off)[0]))
        check(sco is not None and not left and len(abs_rel) >= 3,
              f"no relocation left on the private copies, >= 3 on __ddkabs_ ({left}; {abs_rel})")
        check(any(tn == "__ddkabs_00400148" and ad in (8, 12) for tn, ad in abs_rel),
              f"array element addend kept on the repointed relocation ({abs_rel})")
        check(by.get("statnomg", {}).get("status") == "fail:static-global-unmapped" and not by["statnomg"].get("fatal"),
              f"file-static, no MGLOBAL -> fail:static-global-unmapped, not fatal ({by.get('statnomg', {}).get('status')})")
        check(by.get("statbad", {}).get("status") == "fail:static-global-address-mismatch" and
              not by["statbad"].get("fatal"),
              f"file-static, MGLOBAL at another address -> fail:static-global-address-mismatch, not fatal "
              f"({by.get('statbad', {}).get('status')}: {by.get('statbad', {}).get('evidence')})")
        # DDKOBJ-CRTMATH
        rc, rep, by = run(["math"], "math")
        m = by.get("math", {})
        mund = {x["orig"]: x for x in m.get("undef", [])}
        renamed = sorted(x["name"] for x in m.get("undef", []) if x.get("class") == "ddkcrt")
        check(m.get("status") == "ok" and bool(renamed) and all(n.startswith("_ddkcrt") for n in renamed),
              f"CRT math reference -> ok, renamed to _ddkcrt* ({m.get('status')}: {renamed})")
        mco = CE.Coff.load(m["obj"]) if m.get("obj") else None
        left = sorted(s.name for s in mco.syms if s.sec == 0 and s.cls == CE.IMAGE_SYM_CLASS_EXTERNAL and
                      re.match(r"_+(CI)?(sin|cos)$", s.name)) if mco else ["(no object)"]
        check(not left, f"no un-renamed sin/cos reference left in the DDK object ({left})")
        check(bool(rep.get("ddkcrt", {}).get("referenced_by_ddk_objects")),
              f"build json counts the references ({rep.get('ddkcrt', {}).get('referenced_by_ddk_objects')})")
        # CRT-MATH-FINAL-FORM
        rc, rep, by = run(["mathrva"], "mathrva")
        m = by.get("mathrva", {})
        hit = [x for x in m.get("undef", []) if x["orig"] == "FUN_004a3090"]
        check(m.get("status") == "ok" and len(hit) == 1 and hit[0]["class"] == "ddkcrt-rva" and
              hit[0]["name"] == "_ddkcrt_floor",
              f"FUN_004a3090 reference -> ddkcrt-rva, renamed to _ddkcrt_floor ({m.get('status')}: {hit})")
        rt = {r["rva"]: r for r in rep.get("ddkcrt", {}).get("rva_table", [])}
        check(rt.get("0x004a3090", {}).get("bound") is True and rt.get("0x004a371d", {}).get("bound") is False,
              f"rva table: 0x004a3090 bound (IDENTICAL), 0x004a371d not bound (DIFFERENT) "
              f"({rt.get('0x004a3090', {}).get('verdict')}, {rt.get('0x004a371d', {}).get('verdict')})")
        dobj = [x for x in rep.get("ddkcrt", {}).get("objs", []) if x.endswith("ddkcrt_data.obj")]
        dco = CE.Coff.load(dobj[0]) if dobj else None
        dsyms = {x.name: x for x in dco.syms} if dco else {}
        flag = (int.from_bytes(dco.sections[0].data[dsyms["_ddkcrt___use_sse2_mathfcns"].value:][:4], "little")
                if "_ddkcrt___use_sse2_mathfcns" in dsyms else None)
        check(flag == 1 and bool(dco.sections[0].flags & 0x80000000),
              f"ddkcrt_data.obj defines _ddkcrt___use_sse2_mathfcns = 1 in a writable section (got {flag})")
        # DDKOBJ-REGCONV
        rc, rep, by = run(["reg"], "reg")
        r = by.get("reg", {})
        check(r.get("status") == "ok" and r.get("regconv") == {"FUN_00400060": "no-adapter"},
              f"register-convention static -> ok, kept as its own body ({r.get('status')}: {r.get('regconv')})")
        check(any(d.get("exe") == "___ddkreg_00400060" and d.get("regconv") for d in r.get("defs", [])),
              f"its body is defined as __ddkreg_00400060 for the byte check ({[d.get('exe') for d in r.get('defs', [])]})")
        os.environ["DDKOBJ_REGCONV"] = "refuse"
        try:
            rc, rep, by = run(["reg"], "regref")
        finally:
            os.environ.pop("DDKOBJ_REGCONV", None)
        check(by.get("reg", {}).get("status") == "fail:static-register-convention",
              f"DDKOBJ_REGCONV=refuse -> the DDKOBJ-SPIKE refusal ({by.get('reg', {}).get('status')})")
        # DDKOBJ-PROV-MIXED-UNIT
        os.environ["DDKOBJ_EXTRA_PROVISIONAL"] = "0x004000c0"
        try:
            rc, rep, by = run(["provmix"], "provmix")
        finally:
            os.environ.pop("DDKOBJ_EXTRA_PROVISIONAL", None)
        p = by.get("provmix", {})
        pdefs = sorted(d.get("rva") for d in p.get("defs", []))
        pund = {x["orig"]: x for x in p.get("undef", [])}
        check(p.get("status") != "skip:provisional" and pdefs == ["0x004000b0"],
              f"mixed unit -> not skipped, only the matched function defined (fixture wrappers are not in the default link, so unbound is expected) ({p.get('status')}: {pdefs})")
        check(p.get("provisional_externalized") == ["0x004000c0"] and
              pund.get("FUN_004000c0", {}).get("name") == "_DdkSt_ProvB",
              f"provisional function -> DDK copy dead, call bound to the exe name _DdkSt_ProvB "
              f"({p.get('provisional_externalized')}: {pund.get('FUN_004000c0')})")
        os.environ["DDKOBJ_EXTRA_PROVISIONAL"] = "0x004000b0,0x004000c0"
        try:
            rc, rep, by = run(["provmix"], "provall")
        finally:
            os.environ.pop("DDKOBJ_EXTRA_PROVISIONAL", None)
        check(by.get("provmix", {}).get("status") == "skip:provisional",
              f"every function provisional -> skip:provisional ({by.get('provmix', {}).get('status')})")
        # L-178 (BIND-CUNCLEAN-AS-C): provisional rows keyed by (rva, listed source). A row whose listed source is not a
        # re/match file (the L-137 lifted scaffolding) is another exe body: the matched unit of the same rva is checked.
        os.environ["DDKOBJ_EXTRA_PROVISIONAL"] = ("0x004000b0=RwCore/RwCore_Lifted_NN.cpp,"
                                                  "0x004000c0=RwCore/RwCore_Lifted_NN.cpp")
        try:
            rc, rep, by = run(["provmix"], "provlift")
        finally:
            os.environ.pop("DDKOBJ_EXTRA_PROVISIONAL", None)
        check(by.get("provmix", {}).get("status") == "ok",
              f"lifted rows (listed source RwCore/RwCore_Lifted_NN.cpp) + matched unit -> checked "
              f"({by.get('provmix', {}).get('status')})")
        # a row whose listed source is the re/match file still skips every unit of that rva, as before
        os.environ["DDKOBJ_EXTRA_PROVISIONAL"] = ("0x004000b0=re/match/ddkst_provmix.c,"
                                                  "0x004000c0=re/match/ddkst_provmix.c")
        try:
            rc, rep, by = run(["provmix"], "provsrc")
        finally:
            os.environ.pop("DDKOBJ_EXTRA_PROVISIONAL", None)
        check(by.get("provmix", {}).get("status") == "skip:provisional",
              f"row listing the re/match source -> still skip:provisional ({by.get('provmix', {}).get('status')})")
        pv = {0x1: {"rwcore/rwcore_lifted_nn.cpp"}, 0x2: {"*"}}
        check(not prov_applies(pv, 0x1, "C:/w/re/match/g2sh/x.c") and prov_applies(pv, 0x2, "C:/w/re/match/g2sh/x.c")
              and _dual(pv, {"rva": "0x00000001", "src": "re/match/g2sh/x.c"}),
              "prov_applies / dual body: lifted row -> not applied, dual body; re/match row -> applied")
    finally:
        os.environ.pop("DDKOBJ_EXTRA_WRAPPERS", None)
        if not a.keep:
            shutil.rmtree(tmp, ignore_errors=True)
    print(f"[ddkobj selftest] {'OK' if not fails else 'FAILED'}: {len(fails)} failure(s)" + ("" if not a.keep else f" (kept {tmp})"))
    return 1 if fails else 0


def _wait_for_hold(label):
    """HB-LOCK-ENFORCE: wait while mashed_lock status shows PRIORITY-HOLD or SOLO (prints a line)."""
    sys.path.insert(0, str(HERE.parent.parent / "orchestrator"))
    try:
        import mashed_lock
    finally:
        sys.path.pop(0)
    mashed_lock.wait_clear(label=label)


def main(argv=None):
    p = argparse.ArgumentParser()
    sub = p.add_subparsers(dest="cmd", required=True)
    b = sub.add_parser("build")
    b.add_argument("--units", default="")
    b.add_argument("--units-file", default="")
    b.add_argument("--matched-only", action="store_true")
    b.add_argument("--out", default=str(BUILD / "ddkobj"))
    b.add_argument("--link", action="store_true")
    c = sub.add_parser("check")
    c.add_argument("--out", default=str(BUILD / "ddkobj"))
    s = sub.add_parser("selftest")
    s.add_argument("--keep", action="store_true")
    a = p.parse_args(argv)
    _wait_for_hold("ddkobj " + a.cmd)
    return {"build": main_build, "check": main_check, "selftest": main_selftest}[a.cmd](a)


if __name__ == "__main__":
    sys.exit(main())
