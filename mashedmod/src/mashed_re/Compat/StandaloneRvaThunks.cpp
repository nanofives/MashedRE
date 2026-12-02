// Mashed RE — standalone RVA-thunk installer implementation (Milestone B16).
// See StandaloneRvaThunks.h for the rationale.

#include "StandaloneRvaThunks.h"
#include "CodeTrap.h"

#include <windows.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>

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

extern "C" char g_b17_low_arena_pad[0x00A00000];

// B16-GUARD-SECTION-CLASS: a page of the exe image that is not inside the B17 pad (the exe's own sections).
static bool OwnPageBelowPad(std::uintptr_t page) {
    const auto base = reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    const auto* nt  = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    const std::uintptr_t end = base + nt->OptionalHeader.SizeOfImage;
    const auto padLo = reinterpret_cast<std::uintptr_t>(&g_b17_low_arena_pad[0]);
    const std::uintptr_t padHi = padLo + sizeof(g_b17_low_arena_pad);
    if (page + 0x1000u <= base || page >= end) return false;
    return !(page >= padLo && page + 0x1000u <= padHi);
}

// B16-GUARD-SECTION-CLASS: the protection a page of the exe's own sections should have from its section characteristics
// (execute -> PAGE_EXECUTE_READ, write -> PAGE_READWRITE / PAGE_WRITECOPY, else PAGE_READONLY), and whether the live
// protection agrees. Used to log the pages MapRange leaves alone on the armed knob path.
static bool OwnPageProtectAsSection(std::uintptr_t page, DWORD* live, DWORD* chars) {
    const auto base = reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    const auto* nt  = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    const IMAGE_SECTION_HEADER* s = IMAGE_FIRST_SECTION(nt);
    *chars = 0;
    for (unsigned i = 0; i < nt->FileHeader.NumberOfSections; ++i, ++s) {
        const std::uintptr_t lo = base + s->VirtualAddress;
        const std::uintptr_t sz = s->Misc.VirtualSize > s->SizeOfRawData ? s->Misc.VirtualSize : s->SizeOfRawData;
        if (page >= lo && page < lo + sz) { *chars = s->Characteristics; break; }
    }
    MEMORY_BASIC_INFORMATION mbi{};
    *live = VirtualQuery(reinterpret_cast<LPCVOID>(page), &mbi, sizeof(mbi)) ? (mbi.Protect & 0xFFu) : 0u;
    if (!*chars) return *live == PAGE_READONLY;   // headers / image tail
    if (*chars & IMAGE_SCN_MEM_EXECUTE) return *live == PAGE_EXECUTE_READ || *live == PAGE_EXECUTE;
    if (*chars & IMAGE_SCN_MEM_WRITE) return *live == PAGE_READWRITE || *live == PAGE_WRITECOPY;
    return *live == PAGE_READONLY;
}

bool StandaloneThunks_MapRange(std::uintptr_t base, std::size_t bytes) {
    const std::uintptr_t lo = base & ~(kGran - 1);
    const std::uintptr_t hi = (base + bytes + (kGran - 1)) & ~(kGran - 1);
    bool any = false;
    unsigned ownKept = 0, ownBad = 0;   // B16-GUARD-SECTION-CLASS (armed path): own-image pages left at their protection
    std::uintptr_t badPage = 0;
    DWORD badLive = 0, badChars = 0;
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
                // B16-GUARD-SECTION-CLASS: the exe's own pages below the B17 pad keep their section protection (a .data
                // page made RWX here would let a refused thunk target run silently; the B16 refusal checks it).
                if (OwnPageBelowPad(p)) {
                    DWORD live = 0, chars = 0;
                    ++ownKept;
                    if (!OwnPageProtectAsSection(p, &live, &chars)) {
                        if (!ownBad++) { badPage = p; badLive = live; badChars = chars; }
                    }
                    continue;
                }
                DWORD old = 0;
                if (VirtualProtect(reinterpret_cast<LPVOID>(p), 0x1000u, PAGE_EXECUTE_READWRITE, &old)) any = true;
            }
        } else {  // MEM_COMMIT — already mapped; ensure RWX
            DWORD old = 0;
            if (VirtualProtect(reinterpret_cast<LPVOID>(a), kGran,
                               PAGE_EXECUTE_READWRITE, &old)) any = true;
        }
    }
    if (ownKept) {
        if (std::FILE* f = std::fopen("mashed_re.log", "a")) {
            std::fprintf(f, "[ORIG_TOP] [B16] MapRange 0x%08X+0x%X: %u own-image pages below the B17 pad left at their section "
                         "protection, %u disagree with their section (first 0x%08X live 0x%X characteristics 0x%08X)\n",
                         static_cast<unsigned>(base), static_cast<unsigned>(bytes), ownKept, ownBad,
                         static_cast<unsigned>(badPage), static_cast<unsigned>(badLive), static_cast<unsigned>(badChars));
            std::fclose(f);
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

// B16-GUARD-SECTION-CLASS (run 61): the section of the exe that holds a refused target decides the line. A refused 5-byte
// target that lies in a section WITHOUT IMAGE_SCN_MEM_EXECUTE, on pages whose live protection has no execute bit, in a
// process with DEP on, cannot run silently: a call there is an execute access violation that the code trap reports as a
// trap line naming the RVA (kind execute-exe-data, CodeTrap.cpp) and the run ends. That is not assumed: on the knob path
// the refusal calls the target once under SEH through the armed handler (CodeTrap_ProbeExecute) and logs
// "B16 REFUSED <rva> in <section>" as an INFO line only when the handler named exactly that RVA. Any other case (an
// executable section, an executable page, DEP off, the trap not armed, a probe the handler did not name) keeps the STOP
// line, because a hard-coded call there would run the exe's own bytes.
namespace {
struct SecInfo { bool found; char name[9]; DWORD chars; };

SecInfo SectionOf(std::uintptr_t va) {
    SecInfo r{};
    const auto base = reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    const auto* nt  = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    const IMAGE_SECTION_HEADER* s = IMAGE_FIRST_SECTION(nt);
    for (unsigned i = 0; i < nt->FileHeader.NumberOfSections; ++i, ++s) {
        const std::uintptr_t lo = base + s->VirtualAddress;
        const std::uintptr_t sz = s->Misc.VirtualSize > s->SizeOfRawData ? s->Misc.VirtualSize : s->SizeOfRawData;
        if (va >= lo && va < lo + sz) {
            r.found = true;
            std::memcpy(r.name, s->Name, 8);
            r.name[8] = 0;
            r.chars = s->Characteristics;
            return r;
        }
    }
    std::snprintf(r.name, sizeof(r.name), "%s", "headers");   // not in a section: the PE headers or the image tail
    return r;
}

bool PageExecutable(std::uintptr_t va, DWORD* prot) {
    MEMORY_BASIC_INFORMATION mbi{};
    if (VirtualQuery(reinterpret_cast<LPCVOID>(va), &mbi, sizeof(mbi)) == 0) { *prot = 0; return true; }
    *prot = mbi.Protect;
    return (mbi.Protect & (PAGE_EXECUTE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY)) != 0;
}

bool DepOn() {
    typedef BOOL(WINAPI * GetDep_t)(HANDLE, LPDWORD, PBOOL);
    const auto fn = reinterpret_cast<GetDep_t>(GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "GetProcessDEPPolicy"));
    DWORD flags = 0;
    BOOL perm = FALSE;
    return fn && fn(GetCurrentProcess(), &flags, &perm) && (flags & PROCESS_DEP_ENABLE);
}

bool NxCompat() {
    const auto base = reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    const auto* nt  = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    return (nt->OptionalHeader.DllCharacteristics & IMAGE_DLLCHARACTERISTICS_NX_COMPAT) != 0;
}
}  // namespace

static void LogRefused(std::uintptr_t rva, const void* target) {
    ++g_refused;
    const auto padLo = reinterpret_cast<std::uintptr_t>(&g_b17_low_arena_pad[0]);
    const char* top = std::getenv("MASHED_ORIG_TOP");
    const bool knob = top && top[0] && top[0] != '0';
    const SecInfo s0 = SectionOf(rva);
    const SecInfo s4 = SectionOf(rva + 4);
    const bool secExec = !s0.found || !s4.found || ((s0.chars | s4.chars) & IMAGE_SCN_MEM_EXECUTE) != 0;
    DWORD prot0 = 0, prot4 = 0;
    const bool pageExec = PageExecutable(rva, &prot0) || PageExecutable(rva + 4, &prot4);
    const bool dep = DepOn();
    const bool nx = NxCompat();
    // The probe runs only when nothing above says the bytes could execute (it would otherwise run them).
    char kind[24] = "-";
    std::uint32_t pva = 0;
    bool named = false;
    if (knob && !secExec && !pageExec && dep && CodeTrap_Armed())
        named = CodeTrap_ProbeExecute(rva, kind, sizeof(kind), &pva) && pva == static_cast<std::uint32_t>(rva) &&
                std::strcmp(kind, "execute-exe-data") == 0;
    if (std::FILE* f = std::fopen("mashed_re.log", "a")) {
        if (!knob) {
            std::fprintf(f, "[B16] thunk 0x%08X -> %p refused: inside the exe's own sections (%s, characteristics 0x%08X; "
                         "B17 pad starts 0x%08X)\n", static_cast<unsigned>(rva), target, s0.name,
                         static_cast<unsigned>(s0.chars), static_cast<unsigned>(padLo));
        } else if (named) {
            std::fprintf(f, "[ORIG_TOP] [B16] INFO: B16 REFUSED 0x%08X in %s (characteristics 0x%08X, no MEM_EXECUTE; page "
                         "protect 0x%X; DEP on; NX_COMPAT %d; a probe call faulted and the code trap named it: %s 0x%08X) "
                         "-> %p, B17 pad starts 0x%08X\n", static_cast<unsigned>(rva), s0.name,
                         static_cast<unsigned>(s0.chars), static_cast<unsigned>(prot0), nx ? 1 : 0, kind,
                         static_cast<unsigned>(pva), target, static_cast<unsigned>(padLo));
        } else {
            std::fprintf(f, "[ORIG_TOP] [B16] thunk 0x%08X -> %p refused: inside the exe's own sections (%s, characteristics "
                         "0x%08X%s; page protect 0x%X / 0x%X; DEP %d; NX_COMPAT %d; trap armed %d; probe %s 0x%08X; B17 pad "
                         "starts 0x%08X); STOP: a call of this RVA could run exe bytes (fail-closed)\n",
                         static_cast<unsigned>(rva), target, s0.name, static_cast<unsigned>(s0.chars | s4.chars),
                         secExec ? ", MEM_EXECUTE or no section" : "", static_cast<unsigned>(prot0),
                         static_cast<unsigned>(prot4), dep ? 1 : 0, nx ? 1 : 0, CodeTrap_Armed() ? 1 : 0, kind,
                         static_cast<unsigned>(pva), static_cast<unsigned>(padLo));
        }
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
