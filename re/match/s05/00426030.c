// FLAGS: /O2 /GS /Ob1
/* MATCH-S05 0x00426030: raw g2s.py output (re/tools/match/g2s.py on decomp_pc.py --port --callees), body
   unchanged; globals moved to MGLOBAL. Score: see verify/matchs05_20261031/results.tsv. */
/* ---- MATCH-S05 preamble (same text in every re/match/s05 source; not part of any function body) ----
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
typedef unsigned char undefined1;
typedef unsigned int undefined4;
MGLOBAL(undefined4, DAT_00644158, 0x00644158);
MGLOBAL(undefined1, DAT_005f616c, 0x005f616c);
MGLOBAL(undefined1, DAT_00646e58, 0x00646e58);
void FUN_0041e8f0(int p0);   /* RACE-FRAME-WALL-00426030: 0x0041e8f0 takes one int (re/match/s04/0041e8f0.c); was (void), C2660 under C++ */
bool FUN_0041e9b0(int p0);
undefined4 FUN_0041ea10(void);
MGLOBAL(int, _DAT_005f616c, 0x005f616c);
// MATCH: 0x00426030 FUN_00426030
/* [C1 2026-05-07] WorldRenderPrePass */

void FUN_00426030(void)

{
  int iVar1;
  
  FUN_0041e9b0(DAT_00644158);
  iVar1 = FUN_0041ea10();
  if (iVar1 != 0) {
    FUN_0041e8f0((int)&DAT_00646e58);
    _DAT_005f616c = 1;
  }
  return;
}
