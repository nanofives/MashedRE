// FLAGS: /O2 /GS /Ob1
/* MATCH-S07 h4 0x00430250: 100% BYTE-IDENTICAL under ddk /O2 /GS /Ob1 (RACE-TICK-SRC-53DBA0-430250, run 62, 2026-12-03;
   was 71.4%). Lever: `if (param_2 == 0) return 0; else { ... if (i == 0xd) return 0; else return &DAT_007f0cb0[i]; }`.
   The explicit else arms keep the shared `xor eax,eax; ret` right after the param_2 test (0x00430258) and the
   not-found exit jumps back into it (0x0043026f); every form without the else arms placed it at the end. */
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
typedef struct Rec007f0cb0 { int f[5]; } Rec007f0cb0;
MGLOBALA(Rec007f0cb0, DAT_007f0cb0, 13, 0x007f0cb0);
int **FUN_0040d430(void);

// MATCH: 0x00430250 FUN_00430250
Rec007f0cb0 *FUN_00430250(int param_1, int param_2)
{
  int **tbl;
  int i;

  if (param_2 == 0)
    return 0;
  else {
    tbl = FUN_0040d430();
    for (i = 0; i < 0xd; i++) {
      if (*tbl[i] == param_1)
        break;
    }
    if (i == 0xd)
      return 0;
    else
      return &DAT_007f0cb0[i];
  }
}
