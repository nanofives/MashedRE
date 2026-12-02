// FLAGS: /O2 /GS /Ob1
/* RACE-TICK-SRC-NOROW-A 0x004758f0 (run 60): hand source from the original disassembly (177 B, 0x004758f0..0x004759a1,
   flow_extent.py; Ghidra has no function there). Caller found: 0x00451280 (0x0045139f, when dword [0x00636ad4] != 0).
   Mechanical: 0x004b3fc0(arg0, 0) above 0x100 (unsigned, jbe at 0x0047590e) returns 0. Else 0x004b3fc0(arg0, list[256])
   gives n; for each list[i] with 0x0053fba0(list[i]) != 0: g = [list[i]+0x18]; for j < [g+0x24]: m = [[g+0x20]+j*4];
   0x0053fea0(m) == 4 -> 0x0053fbb0(m, 0). Returns 1. */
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
uint FUN_004b3fc0(int p0, int *p1);
int FUN_0053fba0(int p0);
int FUN_0053fea0(int p0);
void FUN_0053fbb0(int p0, int p1);
#ifdef __cplusplus
}
#endif

// MATCH: 0x004758f0 FUN_004758f0
int FUN_004758f0(int param_1)
{
  int list[256];
  int n;
  int i;
  int j;
  int geo;
  int mat;

  if (FUN_004b3fc0(param_1, 0) > 0x100)
    return 0;
  n = FUN_004b3fc0(param_1, list);
  for (i = 0; i < n; i++) {
    if (FUN_0053fba0(list[i]) != 0) {
      geo = *(int *)(list[i] + 0x18);
      for (j = 0; j < *(int *)(geo + 0x24); j++) {
        mat = *(int *)(*(int *)(geo + 0x20) + j * 4);
        if (FUN_0053fea0(mat) == 4)
          FUN_0053fbb0(mat, 0);
      }
    }
  }
  return 1;
}
