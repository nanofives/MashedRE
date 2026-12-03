// FLAGS: /O2 /Ob1 /G5
/* RACE-TICK-SRC-005AA180 2026-12-03 (run 62): first-pass source by hand from the Ghidra decompilation (decomp_pc.py, pool slot Mashed_pool10). 0x005aa180..0x005aa1d1, 82 B (re/console/pc_funcs.csv). Callee arity from the call sites in the decompilation: FUN_005ad320 3 args, FUN_005addd0 2 args with an int result, FUN_005ade90 1 arg. */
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

int FUN_005ad320(int p0, int p1, int p2);
int FUN_005addd0(int p0, int p1);
void FUN_005ade90(int p0);
// MATCH: 0x005aa180 FUN_005aa180
int FUN_005aa180(int param_1, int param_2, int *param_3)
{
  if (((*(unsigned char *)(param_2 + 0xc) & 4) != 0) && (param_3[1] != 0)) {
    if (FUN_005ad320(*param_3, param_2, 0) != 0) {
      if (FUN_005addd0(param_3[1], param_2) == 0) {
        FUN_005ade90(param_3[1]);
        param_3[1] = 0;
      }
    }
  }
  return 0;
}
