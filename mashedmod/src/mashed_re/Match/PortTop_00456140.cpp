// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x00456140 = re/match/s09/00456140.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00456140 PortTop_Bound_00456140
#define FUN_00472650 PortTop_Bound_00472650   // exe body (Match/PortTop_00472650.cpp)
#define FUN_00474de0 PortTop_Bound_00474de0   // exe body (Match/PortTop_00474de0.cpp)
#define FUN_004769a0 ParticleEmitter_SetPosition   // exe body (Match/MatchS12_004769a0.cpp)
#define FUN_004769d0 ParticleEmitter_SetVelocity   // exe body (Match/MatchS12_004769d0.cpp)
#define FUN_004769f0 ParticleEmitter_SetColour   // exe body (Match/MatchS12_004769f0.cpp)
#define FUN_00476a30 ParticleEmitter_SetScalar   // exe body (Match/MatchS12_00476a30.cpp)
#define FUN_00476d00 MultiArrayScatter476d00   // exe body (Match/MatchS12_00476d00.cpp)
extern "C" {
#include "../../../../re/match/s09/00456140.c"
}
extern "C" { void *PortTop_Keep_00456140 = (void *)PortTop_Bound_00456140; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
