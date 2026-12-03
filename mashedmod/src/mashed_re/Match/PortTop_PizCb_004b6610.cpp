// REPLAY-PIZ-PROGRESS-CB-429290 (run 62, 2026-12-03): exe-only port body of rva 0x004b6610 = re/match/s18/004b6610.c
// (match.py --bytes BYTE-IDENTICAL 20 B, relocheck OK, hooks.csv C4). It stores the piz progress callback and its argument:
// DAT_007d3e5c = param_1, DAT_007d3e60 = param_2 (0x004b6610 body). The thunk 0x004b6560 (jmp 0x004b6610) is bound to
// PortTop_PizFs_SetIdle_004b6560 (Match/PortTop_00402750_Pieces.cpp), which calls this body under MASHED_OT_PIZCB=1.
// The matched reader 0x004b67e0 (Match/PortTop_004b67e0.cpp) then calls [0x007d3e5c](0x008ad8a0, 0x008ab6e0,
// [0x007d3e60]) once per poll of its overlapped read loop (original call 0x004b688f), as the original does.
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_004b6610 PortTop_PizCb_004b6610
extern "C" {
#include "../../../../re/match/s18/004b6610.c"
}
#endif // MASHED_STANDALONE
