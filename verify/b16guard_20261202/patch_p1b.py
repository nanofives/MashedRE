"""B16-GUARD-SECTION-CLASS priority 1, second step: 0x0042d5a0 (credits no-op thunk) gets the same treatment as the
screen getters. Its exe by-address callers call Standalone_CreditsNoOp directly and exe_main installs no thunk there.
Run from the worktree root (after patch_p1.py): py -3.12 <this>"""
from pathlib import Path

S = Path("mashedmod/src/mashed_re")


def edit(rel, pairs):
    p = S / rel
    raw = p.read_bytes()
    crlf = b"\r\n" in raw
    s = raw.decode("utf-8").replace("\r\n", "\n")
    for old, new in pairs:
        assert s.count(old) == 1, (rel, old[:80])
        s = s.replace(old, new)
    p.write_bytes((s.replace("\n", "\r\n") if crlf else s).encode("utf-8"))
    print("patched", rel)


edit("Compat/ScreenDimRoute.h", [
    ("// installs no thunk there. Same values as before (800 / 600 through the thunk).\n",
     "// installs no thunk there. Same values as before (800 / 600 through the thunk). The credits sprite-timeline renderer\n"
     "// 0x0042d5a0 (thunk to the no-op Standalone_CreditsNoOp) is routed the same way: once the object build's image grew\n"
     "// past it, its thunk was refused too.\n"),
    ("extern \"C\" std::uint16_t __cdecl Standalone_ScreenHeight();\n",
     "extern \"C\" std::uint16_t __cdecl Standalone_ScreenHeight();\n"
     "extern \"C\" void          __cdecl Standalone_CreditsNoOp(int);\n"),
    ("#define MASHED_FN_0042B8C0 (&Standalone_ScreenHeight)\n",
     "#define MASHED_FN_0042B8C0 (&Standalone_ScreenHeight)\n#define MASHED_FN_0042D5A0 (&Standalone_CreditsNoOp)\n"),
    ("#define MASHED_FN_0042B8C0 0x0042b8c0u\n",
     "#define MASHED_FN_0042B8C0 0x0042b8c0u\n#define MASHED_FN_0042D5A0 0x0042d5a0u\n"),
])
edit("Frontend/MenuSpriteDispatch.cpp", [
    ("    reinterpret_cast<void(__cdecl*)(int)>(0x0042d5a0);\n",
     "    reinterpret_cast<void(__cdecl*)(int)>(MASHED_FN_0042D5A0);\n")])
edit("Match/MatchS07_0042e3a0.cpp", [
    ('#include "../Core/HookSystem.h"\n',
     '#include "../Core/HookSystem.h"\n#include "../Compat/ScreenDimRoute.h"   // B16-GUARD-SECTION-CLASS: 0x0042d5a0 credits no-op\n'),
    ("    reinterpret_cast<void (__cdecl*)(int)>(0x0042d5a0u)(t);\n",
     "    reinterpret_cast<void (__cdecl*)(int)>(MASHED_FN_0042D5A0)(t);\n")])
edit("exe_main.cpp", [
    ("        // Standalone_ScreenWidth / Standalone_ScreenHeight directly (Compat/ScreenDimRoute.h); a thunk there wrote into\n"
     "        // the exe's own sections once the image grew past 0x0042b8b0.\n",
     "        // Standalone_ScreenWidth / Standalone_ScreenHeight directly (Compat/ScreenDimRoute.h); a thunk there wrote into\n"
     "        // the exe's own sections once the image grew past 0x0042b8b0. Same for 0x0042d5a0 (credits, Standalone_CreditsNoOp).\n"),
    ("        const bool t3 = StandaloneThunks_Install(0x0042d5a0u, reinterpret_cast<const void*>(&Standalone_CreditsNoOp));\n", ""),
    ("        const bool thunks_ok = t3 && t4 && t5 && t6;\n", "        const bool thunks_ok = t4 && t5 && t6;\n"),
    ('                "thunks=%d/4 (d5a0=%d f40=%d 30b0=%d 2c60=%d; 0x0042b8b0 / 0x0042b8c0 called directly, no thunk)\\n"\n',
     '                "thunks=%d/3 (f40=%d 30b0=%d 2c60=%d; 0x0042b8b0 / 0x0042b8c0 / 0x0042d5a0 called directly, no thunk)\\n"\n'),
    ("                t3, t4, t5, t6,\n", "                t4, t5, t6,\n"),
    ('                "\\nB17-SUMMARY reached-main-loop chrome=%s thunks=%u/4\\n",\n',
     '                "\\nB17-SUMMARY reached-main-loop chrome=%s thunks=%u/3\\n",\n'),
])
