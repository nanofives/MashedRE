// MATCH-S11-FU-VEHBASE: port body of 0x0046c750 = the byte-matched source re/match/s11/0046c750.c
// (XP DDK cl 13.00.9176 / c2 13.00.9178, /O2 /GS /Ob1, as C; re/tools/match/match.py = 100%, C4 by byte match).
// Replaces the hand body EntityVelocityCounterGet that sat in Race/SubStateCallees.cpp (both targets, as before; same exported name and
// cdecl prototype). The source addresses the original's record array at 0x008815a0 (16 x 0xd04) by absolute,
// through the preamble MGLOBAL. Since L-88 (2026-11-02, MASHED_PORTSTATE_RECORDS default ON) the exe's records
// live at that address (Vehicle/VehiclePhysicsRun.cpp:132), so the exe and the .asi read the same memory and
// the hand body's g_vehicleArrayBase rebind and null-base guard are no longer needed. Like the already-matched
// 0x0046c770 / 0x0046d700 / 0x00468b40, it reads the original address under MASHED_NO_PORTSTATE_RECORDS=1 too.
// verify/portbatch_20261109/RESULT_MATCH-S11-FU-VEHBASE.md
#include "../Core/HookSystem.h"

#define MATCH_PORT 1
#define FUN_0046c750 EntityVelocityCounterGet
#pragma comment(linker, "/EXPORT:EntityVelocityCounterGet=_EntityVelocityCounterGet")
extern "C" {
#include "../../../../re/match/s11/0046c750.c"
}
RH_ScopedInstall(EntityVelocityCounterGet, 0x0046c750);
