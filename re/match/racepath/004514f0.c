// FLAGS: /O2 /GS /Ob1
/* RACE-TICK-SRC-SMALL3-61 0x004514f0 (run 61): hand source from the original disassembly (36 B, 0x004514f0..0x00451513,
   re/console/pc_funcs.csv; Ghidra pool slot Mashed_pool11 has no function there, read with decomp_pc.py --create).
   Reached through the TRAINING hook-record table 0x005f33f8, slot 0x005f3434 (index 10); no direct call xref.
   Mechanical: calls [[0x007d3ff8]+0x20](8, 0) (0x004514f9), 0x0048a430(0) (0x004514fe), [[0x007d3ff8]+0x20](8, 1)
   (0x0045150d), one stack cleanup add esp,0x14 (0x00451510). */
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
MGLOBAL(int, DAT_007d3ff8, 0x007d3ff8);
#ifdef __cplusplus
extern "C" {
#endif
void FUN_0048a430(int param_1);
#ifdef __cplusplus
}
#endif

// MATCH: 0x004514f0 FUN_004514f0
void FUN_004514f0(void)
{
  (*(void (**)(int, int))(DAT_007d3ff8 + 0x20))(8, 0);
  FUN_0048a430(0);
  (*(void (**)(int, int))(DAT_007d3ff8 + 0x20))(8, 1);
}
