// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x00454cd0 = re/match/s09/00454cd0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00454cd0 PortTop_Bound_00454cd0
#define FUN_004769a0 ParticleEmitter_SetPosition   // exe body (Match/MatchS12_004769a0.cpp)
#define FUN_004769d0 ParticleEmitter_SetVelocity   // exe body (Match/MatchS12_004769d0.cpp)
#define FUN_004769f0 ParticleEmitter_SetColour   // exe body (Match/MatchS12_004769f0.cpp)
#define FUN_00476d00 MultiArrayScatter476d00   // exe body (Match/MatchS12_00476d00.cpp)
#define FUN_00476df0 PortTop_Bound_00476df0   // exe body (Match/PortTop_00476df0.cpp)
extern "C" {
#include "../../../../re/match/s09/00454cd0.c"
}
extern "C" { void *PortTop_Keep_00454cd0 = (void *)PortTop_Bound_00454cd0; }   // anchor: BulkRefs /include (the source defines it static)
#endif // MASHED_STANDALONE
