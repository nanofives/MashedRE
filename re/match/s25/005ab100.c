// FLAGS: /O2 /Ob1 /G5
// TOOLCHAIN rw9044
/* MATCH-S25 0x005ab100 (RACE-TICK-SRC-005AB710, run 63): new source. Ghidra's FUN_005ab100 body is 310 B in 3 ranges (0x005ab100..0x005ab12c 45 B, 0x005ab130..0x005ab14a 27 B, 0x005ab200..0x005ab2ed 238 B; FuncRangesPC.java on a read-only pool clone): the last two are the tail-call targets of 0x005ab127 and 0x005ab11e, which have no function entry of their own. Each range is a separate compiled function here (HIDDEN members, re/tools/match/extent_overrides.tsv), all three byte-identical under rw9044 /O2 /Ob1 /G5. */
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

typedef void (*S25_cb5b)(undefined4, undefined4, int, undefined4, undefined4);
typedef void (*S25_cb5h)(undefined4, undefined4, int, undefined4, int *);
void FUN_005ab560(int *param_1, int param_2, int param_3, S25_cb5h param_4, int *param_5);
uint FUN_00550bc0(int p0);
void FUN_005509b0(int p0, uint p1, int p2);
void FUN_005ab100(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4,int *param_5);
// HIDDEN: 0x005ab130 _FUN_005ab130 27
void FUN_005ab130(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4,int *param_5)
{
  *(undefined4 *)(*param_5 + 0xc) = param_1;
  (*(S25_cb5b)param_5[0x11])(param_1,param_2,param_3,param_4,param_5[0x12]);
}
// HIDDEN: 0x005ab200 _FUN_005ab200 238
void FUN_005ab200(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4,int *param_5)
{
  int iVar1;
  if (param_3 == 4) {
    param_5[0x10] = 0;
    *(int *)param_5[0x14] = 0;
    *(int *)(param_5[0x14] + 4) = 0;
    *(int *)(param_5[0x14] + 8) = 0;
    (*(S25_cb5b)param_5[0x11])(*(undefined4 *)(*param_5 + 0xc),0,4,param_4,param_5[0x12]);
    return;
  }
  if (param_5[0x15] != 0) {
    param_5[0x15] = 0;
    FUN_005ab560(param_5,param_5[0x14],0xc,FUN_005ab100,param_5);
    return;
  }
  if (*(int *)param_5[0x14] == param_5[0x13]) {
    param_5[0x10] = 0;
    (*(S25_cb5b)param_5[0x11])(*(undefined4 *)(*param_5 + 0xc),0xc,param_3,param_4,param_5[0x12]);
    return;
  }
  param_5[0x15] = 1;
  iVar1 = FUN_00550bc0(*(int *)(*param_5 + 0xc));
  if (iVar1 < 0) {
    *(int *)param_5[0x14] = 0;
    *(int *)(param_5[0x14] + 4) = 0;
    *(int *)(param_5[0x14] + 8) = 0;
    (*(S25_cb5b)param_5[0x11])(*(undefined4 *)(*param_5 + 0xc),0,4,param_4,param_5[0x12]);
    return;
  }
  FUN_005509b0(*(int *)(*param_5 + 0xc),*(int *)(param_5[0x14] + 4) + iVar1,0);
}
// MATCH: 0x005ab100 FUN_005ab100
void FUN_005ab100(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4,int *param_5)
{
  switch (param_5[0x10]) {
  case 1:
    FUN_005ab130(param_1,param_2,param_3,param_4,param_5);
    return;
  case 2:
    FUN_005ab200(param_1,param_2,param_3,param_4,param_5);
    return;
  case 3:
    (*(S25_cb5b)param_5[0x11])(param_1,param_2,param_3,param_4,param_5[0x12]);
    return;
  }
}
