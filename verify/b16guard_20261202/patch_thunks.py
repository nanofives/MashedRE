"""B16-GUARD-SECTION-CLASS: apply the source change to the worktree's Compat/StandaloneRvaThunks.cpp / .h and
Compat/CodeTrap.cpp / .h (exact-string replacements; refuses when an anchor is missing).
Run from the worktree root: py -3.12 <this>"""
from pathlib import Path

C = Path("mashedmod/src/mashed_re/Compat")


def sub(path, pairs):
    p = C / path
    raw = p.read_bytes()
    crlf = b"\r\n" in raw
    s = raw.decode("utf-8").replace("\r\n", "\n")
    for old, new in pairs:
        if s.count(old) != 1:
            raise SystemExit(f"{path}: anchor found {s.count(old)} times: {old[:80]!r}")
        s = s.replace(old, new)
    if crlf:
        s = s.replace("\n", "\r\n")
    p.write_bytes(s.encode("utf-8"))
    print("patched", path)


# ---------------------------------------------------------------------------------------------------------------- thunks
THUNK_GUARD_OLD = '''static void LogRefused(std::uintptr_t rva, const void* target) {
    ++g_refused;
    const auto padLo = reinterpret_cast<std::uintptr_t>(&g_b17_low_arena_pad[0]);
    const char* top = std::getenv("MASHED_ORIG_TOP");
    const bool knob = top && top[0] && top[0] != '0';
    if (std::FILE* f = std::fopen("mashed_re.log", "a")) {
        std::fprintf(f, "%s[B16] thunk 0x%08X -> %p refused: inside the exe's own sections (B17 pad starts 0x%08X)%s\\n",
                     knob ? "[ORIG_TOP] " : "", static_cast<unsigned>(rva), target, static_cast<unsigned>(padLo),
                     knob ? "; STOP: a call of this RVA would run exe data (fail-closed)" : "");
        std::fclose(f);
    }
}
'''

THUNK_GUARD_NEW = '''// B16-GUARD-SECTION-CLASS (run 61): the section of the exe that holds a refused target decides the line. A refused 5-byte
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
                         "B17 pad starts 0x%08X)\\n", static_cast<unsigned>(rva), target, s0.name,
                         static_cast<unsigned>(s0.chars), static_cast<unsigned>(padLo));
        } else if (named) {
            std::fprintf(f, "[ORIG_TOP] [B16] INFO: B16 REFUSED 0x%08X in %s (characteristics 0x%08X, no MEM_EXECUTE; page "
                         "protect 0x%X; DEP on; NX_COMPAT %d; a probe call faulted and the code trap named it: %s 0x%08X) "
                         "-> %p, B17 pad starts 0x%08X\\n", static_cast<unsigned>(rva), s0.name,
                         static_cast<unsigned>(s0.chars), static_cast<unsigned>(prot0), nx ? 1 : 0, kind,
                         static_cast<unsigned>(pva), target, static_cast<unsigned>(padLo));
        } else {
            std::fprintf(f, "[ORIG_TOP] [B16] thunk 0x%08X -> %p refused: inside the exe's own sections (%s, characteristics "
                         "0x%08X%s; page protect 0x%X / 0x%X; DEP %d; NX_COMPAT %d; trap armed %d; probe %s 0x%08X; B17 pad "
                         "starts 0x%08X); STOP: a call of this RVA could run exe bytes (fail-closed)\\n",
                         static_cast<unsigned>(rva), target, s0.name, static_cast<unsigned>(s0.chars | s4.chars),
                         secExec ? ", MEM_EXECUTE or no section" : "", static_cast<unsigned>(prot0),
                         static_cast<unsigned>(prot4), dep ? 1 : 0, nx ? 1 : 0, CodeTrap_Armed() ? 1 : 0, kind,
                         static_cast<unsigned>(pva), static_cast<unsigned>(padLo));
        }
        std::fclose(f);
    }
}
'''

MAP_OLD = '''            for (std::uintptr_t p = a; p < a + kGran; p += 0x1000u) {
                if (CodeTrap_InRange(p)) { any = true; continue; }
                DWORD old = 0;'''
MAP_NEW = '''            for (std::uintptr_t p = a; p < a + kGran; p += 0x1000u) {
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
                DWORD old = 0;'''

FWD_OLD = '''bool StandaloneThunks_MapRange(std::uintptr_t base, std::size_t bytes) {'''
FWD_NEW = '''extern "C" char g_b17_low_arena_pad[0x00A00000];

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

bool StandaloneThunks_MapRange(std::uintptr_t base, std::size_t bytes) {'''

INC_OLD = '''#include <cstdio>
#include <cstdlib>
'''
INC_NEW = '''#include <cstdio>
#include <cstdlib>
#include <cstring>
'''

MR_HEAD_OLD = '''    const std::uintptr_t hi = (base + bytes + (kGran - 1)) & ~(kGran - 1);
    bool any = false;'''
MR_HEAD_NEW = '''    const std::uintptr_t hi = (base + bytes + (kGran - 1)) & ~(kGran - 1);
    bool any = false;
    unsigned ownKept = 0, ownBad = 0;   // B16-GUARD-SECTION-CLASS (armed path): own-image pages left at their protection
    std::uintptr_t badPage = 0;
    DWORD badLive = 0, badChars = 0;'''
MR_TAIL_OLD = '''    return any;
}'''
MR_TAIL_NEW = '''    if (ownKept) {
        if (std::FILE* f = std::fopen("mashed_re.log", "a")) {
            std::fprintf(f, "[ORIG_TOP] [B16] MapRange 0x%08X+0x%X: %u own-image pages below the B17 pad left at their section "
                         "protection, %u disagree with their section (first 0x%08X live 0x%X characteristics 0x%08X)\\n",
                         static_cast<unsigned>(base), static_cast<unsigned>(bytes), ownKept, ownBad,
                         static_cast<unsigned>(badPage), static_cast<unsigned>(badLive), static_cast<unsigned>(badChars));
            std::fclose(f);
        }
    }
    return any;
}'''

sub("StandaloneRvaThunks.cpp", [(INC_OLD, INC_NEW), (FWD_OLD, FWD_NEW), (MAP_OLD, MAP_NEW), (MR_HEAD_OLD, MR_HEAD_NEW),
                                (MR_TAIL_OLD, MR_TAIL_NEW),
                                (THUNK_GUARD_OLD, THUNK_GUARD_NEW)])

sub("StandaloneRvaThunks.h", [(
    "// Each refusal writes one `[B16] thunk ... refused` line to mashed_re.log (a STOP line when MASHED_ORIG_TOP=1).",
    "// Each refusal writes one line to mashed_re.log. With MASHED_ORIG_TOP=1 it is a STOP line, except (B16-GUARD-SECTION-CLASS)\n"
    "// an INFO line `B16 REFUSED <rva> in <section>` when the target lies in a non-executable section and page, DEP is on and\n"
    "// a probe call through the armed code trap was reported as kind execute-exe-data naming that RVA.")])

# -------------------------------------------------------------------------------------------------------------- codetrap
sub("CodeTrap.h", [(
    "// After the per-run log truncate: the \"[code-trap]\" lines held since Arm.",
    "// B16-GUARD-SECTION-CLASS: call addr once under SEH through the armed handler (probe mode: recorded, not reported, no\n"
    "// exit). True when the call faulted and the handler classified it; kind / va receive what the report would say. The\n"
    "// caller must have checked that addr is not executable (the call would otherwise run it). False when not armed.\n"
    "bool CodeTrap_ProbeExecute(std::uintptr_t addr, char* kind, std::size_t kindLen, std::uint32_t* va);\n\n"
    "// After the per-run log truncate: the \"[code-trap]\" lines held since Arm."),
    ("#include <cstdint>\n", "#include <cstddef>\n#include <cstdint>\n")])

HANDLER_OLD = '''        if (va >= s_lo && va < kHi) kind = op == 8 ? "execute" : op == 1 ? "write" : "read";
        else if (op == 8 && va < 0x10000u) kind = "execute-null";'''
HANDLER_NEW = '''        if (va >= s_lo && va < kHi) kind = op == 8 ? "execute" : op == 1 ? "write" : "read";
        else if (op == 8 && va < 0x10000u) kind = "execute-null";
        else if (op == 8 && ExeDataVa(va)) kind = "execute-exe-data";   // B16-GUARD-SECTION-CLASS: DEP fault in our own
                                                                        // non-executable section (a refused B16 target)'''

EXEDATA_OLD = '''// Self-test probe state (CodeTrap_Arm): while active the handler records instead of reporting.'''
EXEDATA_NEW = '''// B16-GUARD-SECTION-CLASS: va lies in a section of this exe without IMAGE_SCN_MEM_EXECUTE (a DEP execute fault there is a
// call into exe data: a refused B16 thunk target below the B17 pad, or any other stray pointer into .data / .rdata).
bool ExeDataVa(std::uintptr_t va) {
    const auto base = reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    const auto* nt  = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    const IMAGE_SECTION_HEADER* s = IMAGE_FIRST_SECTION(nt);
    for (unsigned i = 0; i < nt->FileHeader.NumberOfSections; ++i, ++s) {
        const std::uintptr_t lo = base + s->VirtualAddress;
        const std::uintptr_t sz = s->Misc.VirtualSize > s->SizeOfRawData ? s->Misc.VirtualSize : s->SizeOfRawData;
        if (va >= lo && va < lo + sz) return (s->Characteristics & IMAGE_SCN_MEM_EXECUTE) == 0;
    }
    return false;
}

// Self-test probe state (CodeTrap_Arm): while active the handler records instead of reporting.'''

SELFTEST_OLD = '''    TrapLog("self-test %s (%u of %u checks failed)", fail ? "FAIL" : "PASS", fail, checks);'''
SELFTEST_NEW = '''    // B16-GUARD-SECTION-CLASS: a call into a word of this file's .data (non-executable) reports kind execute-exe-data with
    // that VA. Probed only with DEP on and the page not executable (otherwise the call would run the word).
    {
        static volatile std::uint32_t s_dataWord = 0;
        const std::uintptr_t a = reinterpret_cast<std::uintptr_t>(&s_dataWord);
        MEMORY_BASIC_INFORMATION mbi{};
        const bool pageNx = VirtualQuery(reinterpret_cast<LPCVOID>(a), &mbi, sizeof(mbi)) &&
            !(mbi.Protect & (PAGE_EXECUTE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY));
        typedef BOOL(WINAPI * GetDep_t)(HANDLE, LPDWORD, PBOOL);
        const auto dep = reinterpret_cast<GetDep_t>(GetProcAddress(GetModuleHandleA("kernel32.dll"), "GetProcessDEPPolicy"));
        DWORD flags = 0;
        BOOL perm = FALSE;
        const bool depOn = dep && dep(GetCurrentProcess(), &flags, &perm) && (flags & PROCESS_DEP_ENABLE);
        const bool f2 = pageNx && depOn && ExeDataVa(a) && RunProbe(2, a);
        const bool ok2 = f2 && std::strcmp(s_probe.kind, "execute-exe-data") == 0 && s_probe.va == a && s_probe.hasSlot &&
                         s_probe.slot == slot;
        ++checks; if (!ok2) ++fail;
        TrapLog("self-test exe-data     0x%08X: page protect 0x%X DEP %d faulted %d kind %s va 0x%08X %s",
                static_cast<unsigned>(a), static_cast<unsigned>(mbi.Protect), depOn ? 1 : 0, f2,
                s_probe.kind[0] ? s_probe.kind : "-", s_probe.va, ok2 ? "ok" : "FAIL");
    }
    TrapLog("self-test %s (%u of %u checks failed)", fail ? "FAIL" : "PASS", fail, checks);'''

API_OLD = '''void CodeTrap_Log(const char* logPath) {'''
API_NEW = '''bool CodeTrap_ProbeExecute(std::uintptr_t addr, char* kind, std::size_t kindLen, std::uint32_t* va) {
    if (!s_armed) return false;
    // A second registration at the head of the chain for the probe only: other vectored handlers added after Arm
    // (RwCore_Veh logs the first AV as an "AV at" line) must not see the deliberate fault. In resume mode the handler
    // records the report and returns from the probe call itself (eip = [esp], esp + 4), so no handler after it runs.
    PVOID h = AddVectoredExceptionHandler(1, CodeTrapVeh);
    std::memset(&s_probe, 0, sizeof(s_probe));
    s_probe.active = true;
    s_probe.resume = true;
    bool faulted = false;
    __try {
        s_probeSlot = reinterpret_cast<ProbeFn>(addr);
        s_probeSlot();
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        faulted = true;
    }
    const bool resumed = s_probe.resumed;
    s_probe.active = false;
    s_probe.resume = false;
    s_probeSlot = nullptr;
    if (h) RemoveVectoredExceptionHandler(h);
    if (kind && kindLen) std::snprintf(kind, kindLen, "%s", s_probe.kind[0] ? s_probe.kind : "-");
    if (va) *va = s_probe.va;
    TrapLog("B16 probe 0x%08X: handler at head %d, resumed %d, seh %d, kind %s va 0x%08X", static_cast<unsigned>(addr),
            h ? 1 : 0, resumed, faulted, s_probe.kind[0] ? s_probe.kind : "-", s_probe.va);
    return h && (resumed || faulted) && s_probe.kind[0];
}

void CodeTrap_Log(const char* logPath) {'''

PROBE_OLD = '''struct Probe { bool active; char kind[16]; std::uint32_t va, slot, ret; bool hasSlot; };'''
PROBE_NEW = '''struct Probe { bool active; char kind[24]; std::uint32_t va, slot, ret; bool hasSlot; bool resume, resumed; };'''
REC_OLD = '''        s_probe.ret = r;
        return EXCEPTION_CONTINUE_SEARCH;'''
REC_NEW = '''        s_probe.ret = r;
        if (s_probe.resume && hr && kind[0] == 'e') {   // CodeTrap_ProbeExecute: return from the probe call here
            s_probe.resumed = true;
            c->Eax = 0;
            c->Eip = r;
            c->Esp += 4;
            return EXCEPTION_CONTINUE_EXECUTION;
        }
        return EXCEPTION_CONTINUE_SEARCH;'''

sub("CodeTrap.cpp", [(HANDLER_OLD, HANDLER_NEW), (EXEDATA_OLD, EXEDATA_NEW), (SELFTEST_OLD, SELFTEST_NEW),
                     (API_OLD, API_NEW), (PROBE_OLD, PROBE_NEW), (REC_OLD, REC_NEW)])
