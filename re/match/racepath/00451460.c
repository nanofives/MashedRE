// FLAGS: /O2 /GS /Ob1
/* RACE-TICK-SRC-SMALL3-61 0x00451460 (run 61): hand source from the original disassembly (140 B, 0x00451460..0x004514eb,
   re/console/pc_funcs.csv; Ghidra pool slot Mashed_pool11 has no function there, read with decomp_pc.py --create).
   Reached through the TRAINING hook-record table 0x005f33f8, slot 0x005f3414 (index 2); no direct call xref.
   Mechanical: for each dword at [p+0x10134], [p+0x1011c], [p+0x10120], [p+0x10124], [p+0x10128], [p+0x1012c], [p+0x10130]
   (in that order, 0x00451465..0x004514d7) calls 0x004e6680(that dword) when it is non-zero. */
/* ---- MATCH-S07 preamble (same text in every re/match/s07 source; not part of any function body) ----
   C under the DDK (match.py), C++ under VS2022 when the port includes this file (MATCH_PORT). */
#ifndef MATCH_PREAMBLE
#define MATCH_PREAMBLE
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned __int64 undefined8;
typedef unsigned int uint; typedef unsigned short ushort; typedef unsigned char uchar; typedef unsigned char byte;
typedef unsigned long ulong; typedef __int64 longlong; typedef unsigned __int64 ulonglong; typedef signed char sbyte;
typedef unsigned short word; typedef unsigned int dword; typedef long double float10;
#ifndef __cplusplus
typedef unsigned char bool;
#endif
#ifdef __cplusplus
/* port: a global is a reference to its original address (the exe maps the original data range) */
#define MGLOBAL(T, n, a) static T &n = *(T *)(a)
#define MGLOBALA(T, n, N, a) static T (&n)[N] = *(T (*)[N])(a)
#else
#define MGLOBAL(T, n, a) extern T n
#define MGLOBALA(T, n, N, a) extern T n[N]
#endif
#endif
/* ---- end preamble ---- */
#ifdef __cplusplus
extern "C" {
#endif
int FUN_004e6680(int p0);
#ifdef __cplusplus
}
#endif

// MATCH: 0x00451460 FUN_00451460
void FUN_00451460(int param_1)
{
  if (*(int *)(param_1 + 0x10134) != 0) {
    FUN_004e6680(*(int *)(param_1 + 0x10134));
  }
  if (*(int *)(param_1 + 0x1011c) != 0) {
    FUN_004e6680(*(int *)(param_1 + 0x1011c));
  }
  if (*(int *)(param_1 + 0x10120) != 0) {
    FUN_004e6680(*(int *)(param_1 + 0x10120));
  }
  if (*(int *)(param_1 + 0x10124) != 0) {
    FUN_004e6680(*(int *)(param_1 + 0x10124));
  }
  if (*(int *)(param_1 + 0x10128) != 0) {
    FUN_004e6680(*(int *)(param_1 + 0x10128));
  }
  if (*(int *)(param_1 + 0x1012c) != 0) {
    FUN_004e6680(*(int *)(param_1 + 0x1012c));
  }
  if (*(int *)(param_1 + 0x10130) != 0) {
    FUN_004e6680(*(int *)(param_1 + 0x10130));
  }
}
