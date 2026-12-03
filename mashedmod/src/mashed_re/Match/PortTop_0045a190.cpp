// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x0045a190 = re/match/s09/0045a190.c
// (hooks.csv C4 c4=frida-replay (L-128)). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0045a190 PortTop_Bound_0045a190
#define FUN_00459400 PortTop_BulkStop_00459400   // named stop
#define FUN_004671a0 RwCore_004671a0   // exe body (RwCore/RwCore_004671a0.cpp)
#define FUN_004671d0 PortTop_Bound_004671d0   // exe body (Match/PortTop_004671d0.cpp)
#define FUN_00474e70 PortTop_BulkStop_00474e70   // named stop
#define FUN_004769a0 ParticleEmitter_SetPosition   // exe body (Match/MatchS12_004769a0.cpp)
#define FUN_004769d0 ParticleEmitter_SetVelocity   // exe body (Match/MatchS12_004769d0.cpp)
#define FUN_004769f0 ParticleEmitter_SetColour   // exe body (Match/MatchS12_004769f0.cpp)
#define FUN_00476d00 MultiArrayScatter476d00   // exe body (Match/MatchS12_00476d00.cpp)
#define FUN_00476df0 PortTop_Bound_00476df0   // exe body (Match/PortTop_00476df0.cpp)
#define FUN_004b5580 PortTop_BulkStop_004b5580   // named stop
#define FUN_004c0e50 RwCore_004c0e50   // exe body (RwCore/RwCore_004c0e50.cpp)
#define FUN_004c45f0 RwCore_004c45f0   // exe body (RwCore/RwCore_004c45f0.cpp)
#define FUN_004c5010 RwCore_004c5010   // exe body (RwCore/RwCore_004c5010.cpp)
#define FUN_004e66d0 RwCore_004e66d0   // exe body (RwCore/RwCore_004e66d0.cpp)
#define FUN_00459480 PortTop_Local_0045a190_00459480   // file-local in this source
extern "C" {
#include "../../../../re/match/s09/0045a190.c"
}
extern "C" { void *PortTop_Keep_0045a190 = (void *)PortTop_Bound_0045a190; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
