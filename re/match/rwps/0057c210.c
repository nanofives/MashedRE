// FLAGS: /O2 /Ob1 /G5
/* RACE-LOAD-WALLS-PHYS-SRC 2026-12-01 0x0057c210 (RwpBodyTableLookup): written from the disassembly. Returns the
   dword at byte offset param_1 of the table whose base is DAT_007dc8d8 (0x0057c214, 0x0057c21a). */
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
MGLOBAL(int, DAT_007dc8d8, 0x007dc8d8);
// MATCH: 0x0057c210 FUN_0057c210
int FUN_0057c210(int param_1)
{
  return *(int *)(DAT_007dc8d8 + param_1);
}
