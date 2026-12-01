// FLAGS: /O2 /Ob1 /G5
/* MATCH-S28 0x005c7700: RO-AUDIOINIT-45D460-REACH-7, see below. */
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
/* RO-AUDIOINIT-45D460-REACH-7 (2026-12-01): new source from the listing of MASHED.exe.unpatched 0x005c7700..0x005c770d
   (14 B; no Ghidra function, no hooks.csv row, no source before this row; verify/roaudinit_20261201/listing_005c7700.txt).
   Its address is stored in .data at 0x006350fc and 0x00635eec (file dwords, records of the 0x006350cc shape). The port
   calls it from PortTop_Bound_005a6d90+0x21 (entry fn of the table 0x005a6d90 walks). Body: EAX = param_1 (0x005c7700),
   EDX = param_3 (0x005c7704), ECX = [param_1+0x3c] (0x005c7708), [param_3] = ECX (0x005c770b), ret with EAX = param_1
   (0x005c770d). cdecl. */

// MATCH: 0x005c7700 FUN_005c7700
int FUN_005c7700(int param_1, undefined4 param_2, undefined4 *param_3)
{
  *param_3 = *(undefined4 *)(param_1 + 0x3c);
  return param_1;
}
