// Mashed RE — standalone RVA-thunk installer implementation (Milestone B16).
// See StandaloneRvaThunks.h for the rationale.

#include "StandaloneRvaThunks.h"
#include "CodeTrap.h"

#include <windows.h>

#include <cstdio>
#include <cstdlib>

namespace mashed_re {
namespace Compat {

namespace {
std::uint32_t g_count = 0;
std::uint32_t g_refused = 0;
constexpr std::uintptr_t kGran = 0x10000u;  // 64KB allocation granularity
}  // namespace

extern "C" std::uint16_t __cdecl Standalone_ScreenWidth()    { return 800; }
extern "C" std::uint16_t __cdecl Standalone_ScreenHeight()   { return 600; }
extern "C" void          __cdecl Standalone_CreditsNoOp(int) {}

bool StandaloneThunks_MapRange(std::uintptr_t base, std::size_t bytes) {
    const std::uintptr_t lo = base & ~(kGran - 1);
    const std::uintptr_t hi = (base + bytes + (kGran - 1)) & ~(kGran - 1);
    bool any = false;
    for (std::uintptr_t a = lo; a < hi; a += kGran) {
        MEMORY_BASIC_INFORMATION mbi{};
        if (VirtualQuery(reinterpret_cast<LPVOID>(a), &mbi, sizeof(mbi)) == 0) continue;
        if (mbi.State == MEM_FREE) {
            if (VirtualAlloc(reinterpret_cast<LPVOID>(a), kGran,
                             MEM_RESERVE | MEM_COMMIT, PAGE_EXECUTE_READWRITE)) any = true;
        } else if (mbi.State == MEM_RESERVE) {
            if (VirtualAlloc(reinterpret_cast<LPVOID>(a), kGran,
                             MEM_COMMIT, PAGE_EXECUTE_READWRITE)) any = true;
        } else if (CodeTrap_Armed()) {
            // IMG-3-TEXT-TRAP (MASHED_CODE_TRAP, ORIG_TOP only): the trapped original code range stays PAGE_NOACCESS;
            // Install carves each thunk page (CodeTrap_AllowPage). Only the granule's pages outside the range get RWX
            // (0x005c0000+0x10000 overlaps .rdata 0x005cc000..0x005cffff, which keeps its image bytes).
            for (std::uintptr_t p = a; p < a + kGran; p += 0x1000u) {
                if (CodeTrap_InRange(p)) { any = true; continue; }
                DWORD old = 0;
                if (VirtualProtect(reinterpret_cast<LPVOID>(p), 0x1000u, PAGE_EXECUTE_READWRITE, &old)) any = true;
            }
        } else {  // MEM_COMMIT — already mapped; ensure RWX
            DWORD old = 0;
            if (VirtualProtect(reinterpret_cast<LPVOID>(a), kGran,
                               PAGE_EXECUTE_READWRITE, &old)) any = true;
        }
    }
    return any;
}

// LUA-ERR-STDERR-IOB (run 61): a thunk may only land in the B17 pad (exe_main.cpp `g_b17_low_arena_pad`) or outside the
// exe image. Below the pad start the MASHED RVA is the exe's own sections: on the object build of ec596257e the pad starts
// at 0x0042C240 and the thunk at 0x0042b8b0 overwrote libucrt's __acrt_lconv_static_decimal, so every Lua number with a
// "." failed to parse (verify/luaerr_20261202/RESULT_LUA-ERR-STDERR-IOB.md). Refused loudly, one line per thunk; on the
// top-down knob path (MASHED_ORIG_TOP=1) the line is a STOP line (fail-closed: the arm is a stop report, never a score).
extern "C" char g_b17_low_arena_pad[0x00A00000];

std::uint32_t StandaloneThunks_RefusedCount() { return g_refused; }

static bool ThunkInsideOwnSections(std::uintptr_t rva) {
    const auto base = reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    const auto* nt  = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    const std::uintptr_t end = base + nt->OptionalHeader.SizeOfImage;
    const auto padLo = reinterpret_cast<std::uintptr_t>(&g_b17_low_arena_pad[0]);
    const std::uintptr_t padHi = padLo + sizeof(g_b17_low_arena_pad);
    if (rva + 5 <= base || rva >= end) return false;          // outside the exe image
    return !(rva >= padLo && rva + 5 <= padHi);                // inside the image, not wholly inside the pad
}

static void LogRefused(std::uintptr_t rva, const void* target) {
    ++g_refused;
    const auto padLo = reinterpret_cast<std::uintptr_t>(&g_b17_low_arena_pad[0]);
    const char* top = std::getenv("MASHED_ORIG_TOP");
    const bool knob = top && top[0] && top[0] != '0';
    if (std::FILE* f = std::fopen("mashed_re.log", "a")) {
        std::fprintf(f, "%s[B16] thunk 0x%08X -> %p refused: inside the exe's own sections (B17 pad starts 0x%08X)%s\n",
                     knob ? "[ORIG_TOP] " : "", static_cast<unsigned>(rva), target, static_cast<unsigned>(padLo),
                     knob ? "; STOP: a call of this RVA would run exe data (fail-closed)" : "");
        std::fclose(f);
    }
}

bool StandaloneThunks_Install(std::uintptr_t rva, const void* target) {
    if (ThunkInsideOwnSections(rva)) {
        LogRefused(rva, target);
        return false;
    }
    MEMORY_BASIC_INFORMATION mbi{};
    if (VirtualQuery(reinterpret_cast<LPVOID>(rva), &mbi, sizeof(mbi)) == 0 ||
        mbi.State != MEM_COMMIT) {
        return false;
    }
    // IMG-3-TEXT-TRAP: carve the thunk's page(s) out of the armed trap range (no-op when the trap is off).
    CodeTrap_AllowPage(rva);
    CodeTrap_AllowPage(rva + 4);
    DWORD old = 0;
    if (!VirtualProtect(reinterpret_cast<LPVOID>(rva), 5, PAGE_EXECUTE_READWRITE, &old)) {
        return false;
    }
    std::uint8_t* p = reinterpret_cast<std::uint8_t*>(rva);
    const std::int32_t rel =
        static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(target) - (rva + 5));
    p[0] = 0xE9;
    *reinterpret_cast<std::int32_t*>(p + 1) = rel;
    DWORD tmp = 0;
    VirtualProtect(reinterpret_cast<LPVOID>(rva), 5, old, &tmp);
    FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<LPVOID>(rva), 5);
    ++g_count;
    return true;
}

std::uint32_t StandaloneThunks_Count() { return g_count; }

}  // namespace Compat
}  // namespace mashed_re
