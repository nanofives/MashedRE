// FLAGS: /O1 /G5
/* MATCH-S27 0x005bb750: RO-AUDIOINIT-45D460-REACH-7, see below. */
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
/* RO-AUDIOINIT-45D460-REACH-7 (2026-12-01): new source from the listing of MASHED.exe.unpatched 0x005bb750..0x005bb75d
   (14 B; no Ghidra function, no hooks.csv row, no source before this row; verify/roaudinit_20261201/listing_005bb750.txt).
   Its address is stored in .data at 0x006350e4 (file dword, a record of the 0x006350cc shape; carried from
   RO-AUDIOINIT-45D460-REACH-6 section 3). Body: EAX = param_1 (0x005bb750), ECX = param_3 (0x005bb754), fld [param_1+0x38] (0x005bb758),
   fstp [param_3] (0x005bb75b), ret with EAX = param_1 (0x005bb75d). cdecl. */

// MATCH: 0x005bb750 FUN_005bb750
int FUN_005bb750(int param_1, undefined4 param_2, float *param_3)
{
  *param_3 = *(float *)(param_1 + 0x38);
  return param_1;
}
