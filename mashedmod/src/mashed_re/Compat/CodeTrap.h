// Mashed RE - trap on the original's code range (IMG-3-TEXT-TRAP, decision L-149 (a) step 3). Exe only.
// Spec: verify/portstate_20261113/RESULT_PORTSTATE-IMAGE.md section 4. Knob MASHED_CODE_TRAP (default 1 on the knob path since CODEPTR-FAIL-CLOSED), read only
// on WinMain's MASHED_ORIG_TOP branch. The default (hand) path never calls this file.
#pragma once

#include <cstddef>
#include <cstdint>

namespace mashed_re {
namespace Compat {

// MASHED_CODE_TRAP (CODEPTR-FAIL-CLOSED): unset = 1 on the knob path, 0 = off (explicit only), 1 = report the first trap and exit, 2 = report every new execute trap whose call
// site decodes and simulate a return (eax = 0, the callee's arguments left to the caller), exit on anything else.
int CodeTrap_Mode();

// WinMain, MASHED_ORIG_TOP branch, after the image / seed and the code-pointer fix-ups: protects 0x00401000..0x005cbfff
// (the original's .text and _rwcseg, page rounded, inside the B17 pad) PAGE_NOACCESS and installs the vectored handler.
// No-op when the knob is off. Returns true when armed.
bool CodeTrap_Arm();

// CODEPTR-FAIL-CLOSED: true when MASHED_CODE_TRAP=0 was given explicitly (the run is not evidence).
bool CodeTrap_OffExplicit();

// True after a successful CodeTrap_Arm.
bool CodeTrap_Armed();

// The B16 thunk installer (StandaloneRvaThunks.cpp) calls this for each page it writes a thunk into: the page becomes
// PAGE_EXECUTE_READWRITE and, on its first carve, is filled with 0xCC so the bytes around the thunk still trap
// (EXCEPTION_BREAKPOINT). Pages outside the trap range are not touched. Returns true when the page was in the range.
bool CodeTrap_AllowPage(std::uintptr_t page);

// True when the trap is armed and addr lies in the trapped range: 0x00401000..0x005cbfff, or from the B17 pad start (page
// rounded) when the exe image reaches past 0x00401000 (RO-AUDIOINIT-45D460-REACH-7). StandaloneThunks_MapRange clips its granules.
bool CodeTrap_InRange(std::uintptr_t addr);

// B16-GUARD-SECTION-CLASS: call addr once under SEH through the armed handler (probe mode: recorded, not reported, no
// exit). True when the call faulted and the handler classified it; kind / va receive what the report would say. The
// caller must have checked that addr is not executable (the call would otherwise run it). False when not armed.
bool CodeTrap_ProbeExecute(std::uintptr_t addr, char* kind, std::size_t kindLen, std::uint32_t* va);

// After the per-run log truncate: the "[code-trap]" lines held since Arm.
void CodeTrap_Log(const char* logPath);

} // namespace Compat
} // namespace mashed_re
