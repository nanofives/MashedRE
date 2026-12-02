"""B16-GUARD-SECTION-CLASS priority 1: the exe calls our own screen-dimension getters instead of reaching 0x0042b8b0 /
0x0042b8c0 by address, and exe_main installs no thunk at those two RVAs. Only exe-compiled TUs change; .asi-only TUs keep
the address (it is the original's code inside MASHED.exe). Run from the worktree root: py -3.12 <this>"""
import re
from pathlib import Path

S = Path("mashedmod/src/mashed_re")
HDR = S / "Compat/ScreenDimRoute.h"
HDR.write_text(
    "// B16-GUARD-SECTION-CLASS (run 61): the screen-dimension getters the original reaches at 0x0042b8b0 (width) and\n"
    "// 0x0042b8c0 (height). In the dev .asi those RVAs are MASHED.exe's own code. In mashed_re.exe they used to carry a B16\n"
    "// thunk to Standalone_ScreenWidth / Standalone_ScreenHeight (Compat/StandaloneRvaThunks.cpp), which wrote into the\n"
    "// exe's own sections once the image grew past them (LUA-ERR-STDERR-IOB); the exe now calls those getters directly and\n"
    "// installs no thunk there. Same values as before (800 / 600 through the thunk).\n"
    "#pragma once\n"
    "#include <cstdint>\n"
    "#ifdef MASHED_STANDALONE\n"
    "extern \"C\" std::uint16_t __cdecl Standalone_ScreenWidth();\n"
    "extern \"C\" std::uint16_t __cdecl Standalone_ScreenHeight();\n"
    "#define MASHED_FN_0042B8B0 (&Standalone_ScreenWidth)\n"
    "#define MASHED_FN_0042B8C0 (&Standalone_ScreenHeight)\n"
    "#else\n"
    "#define MASHED_FN_0042B8B0 0x0042b8b0u\n"
    "#define MASHED_FN_0042B8C0 0x0042b8c0u\n"
    "#endif\n", encoding="utf-8", newline="\n")
print("wrote", HDR)

FILES = ["Frontend/BucketMixed_t3.cpp", "Frontend/DrawQuadPrimitives.cpp", "Frontend/MenuLeaves_af1.cpp",
         "Frontend/MenuSpriteDispatch.cpp"] + [f"Match/MatchS11_{r}.cpp" for r in
                                               ("00472c60", "00472dc0", "00472f40", "004730b0", "00473540", "004736c0")]
LIT = re.compile(r"\(0x0042b8([bc])0u?\)", re.I)
for rel in FILES:
    p = S / rel
    raw = p.read_bytes()
    crlf = b"\r\n" in raw
    lines = raw.decode("utf-8").replace("\r\n", "\n").split("\n")
    first_use = None
    n = 0
    for i, l in enumerate(lines):
        code, sep, com = l.partition("//")
        if LIT.search(code):
            code = LIT.sub(lambda m: "(MASHED_FN_0042B8" + m.group(1).upper() + "0)", code)
            lines[i] = code + sep + com
            n += 1
            if first_use is None:
                first_use = i
    assert n, rel
    incs = [i for i, l in enumerate(lines[:first_use]) if l.startswith("#include")]
    # after the last #include before the first use; a TU with none gets it before its first #define
    at = incs[-1] + 1 if incs else next(i for i, l in enumerate(lines) if l.startswith("#define"))
    lines.insert(at,'#include "../Compat/ScreenDimRoute.h"   // B16-GUARD-SECTION-CLASS: 0x0042b8b0 / 0x0042b8c0 getters')
    s = "\n".join(lines)
    p.write_bytes((s.replace("\n", "\r\n") if crlf else s).encode("utf-8"))
    print(f"patched {rel}: {n} uses")

# exe_main: no thunk at 0x0042b8b0 / 0x0042b8c0
p = S / "exe_main.cpp"
raw = p.read_bytes()
crlf = b"\r\n" in raw
s = raw.decode("utf-8").replace("\r\n", "\n")
pairs = [
    ("        const bool t1 = StandaloneThunks_Install(0x0042b8b0u, reinterpret_cast<const void*>(&Standalone_ScreenWidth));\n"
     "        const bool t2 = StandaloneThunks_Install(0x0042b8c0u, reinterpret_cast<const void*>(&Standalone_ScreenHeight));\n",
     "        // B16-GUARD-SECTION-CLASS: no thunk at 0x0042b8b0 / 0x0042b8c0 (screen width / height). Every exe caller calls\n"
     "        // Standalone_ScreenWidth / Standalone_ScreenHeight directly (Compat/ScreenDimRoute.h); a thunk there wrote into\n"
     "        // the exe's own sections once the image grew past 0x0042b8b0.\n"),
    ("        const bool thunks_ok = t1 && t2 && t3 && t4 && t5 && t6;\n",
     "        const bool thunks_ok = t3 && t4 && t5 && t6;\n"),
    ('                "thunks=%d/6 (b8b0=%d b8c0=%d d5a0=%d f40=%d 30b0=%d 2c60=%d)\\n"\n',
     '                "thunks=%d/4 (d5a0=%d f40=%d 30b0=%d 2c60=%d; 0x0042b8b0 / 0x0042b8c0 called directly, no thunk)\\n"\n'),
    ("                t1, t2, t3, t4, t5, t6,\n", "                t3, t4, t5, t6,\n"),
    ('                "\\nB17-SUMMARY reached-main-loop chrome=%s thunks=%u/6\\n",\n',
     '                "\\nB17-SUMMARY reached-main-loop chrome=%s thunks=%u/4\\n",\n'),
]
for old, new in pairs:
    assert s.count(old) == 1, old[:90]
    s = s.replace(old, new)
p.write_bytes((s.replace("\n", "\r\n") if crlf else s).encode("utf-8"))
print("patched exe_main.cpp")

# b17_measure.ps1 parses the summary's thunk count
p = Path("scripts/b17_measure.ps1")
raw = p.read_bytes()
crlf = b"\r\n" in raw
s = raw.decode("utf-8-sig" if raw.startswith(b"\xef\xbb\xbf") else "utf-8").replace("\r\n", "\n")
old = "chrome=(\\w+) thunks=(\\d+)/6'"
assert s.count(old) == 1
s = s.replace(old, "chrome=(\\w+) thunks=(\\d+)/\\d+'")
out = (s.replace("\n", "\r\n") if crlf else s).encode("utf-8")
p.write_bytes((b"\xef\xbb\xbf" if raw.startswith(b"\xef\xbb\xbf") else b"") + out)
print("patched scripts/b17_measure.ps1")
