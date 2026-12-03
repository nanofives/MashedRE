// FLAGS: /O2 /Ob1 /G5
/* MATCH-RACETICK 0x0057c3a0 (run 63 RACE-TICK-SRC-0057C3A0): body from decomp_pc.py --create (Ghidra-missed entry), global as MGLOBAL. Levers: loads of *param_1 / param_1[9] / the two counters hoisted into locals (the original loads all four before the compare), param_1[1] through a block local (load order of the call's 2nd/3rd args), ternary return (neg/sbb/and). */
/* ---- MATCH-S11 preamble (same text in every re/match/s11 source; not part of any function body) ----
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
MGLOBAL(int, DAT_007dc8dc, 0x007dc8dc);
int FUN_0055b030(undefined4 param_1,undefined4 param_2,undefined4 param_3);
// MATCH: 0x0057c3a0 FUN_0057c3a0
int *FUN_0057c3a0(int *param_1)
{
  int iVar1;
  int *g;
  int a;
  uint n;
  uint m;

  iVar1 = 0;
  g = (int *)*param_1;
  a = param_1[9];
  n = (uint)g[3];
  m = (uint)g[2];
  if (n < m) {
    { int b = param_1[1]; iVar1 = FUN_0055b030(a,b,*(undefined4 *)(param_1[4] + 8)); }
    *(int *)(param_1[4] + 4) = iVar1;
    *(int *)(*param_1 + 0xc) = *(int *)(*param_1 + 0xc) + 1;
    DAT_007dc8dc = 0;
  }
  return iVar1 ? param_1 : 0;
}
