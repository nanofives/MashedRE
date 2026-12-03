// FLAGS: /O2 /Ob1 /G5
/* RACE-TICK-SRC-005B0F70 (run 63): 0x005b0f70, 17 B (0x005b0f70..0x005b0f80, int3/nop pad from 0x005b0f81).
   Ghidra never created a function here (decomp_pc.py --create). Reached only through table slots: its address is
   initialized data at 0x00634904, 0x006357f4 and 0x00636174 (.data), called by 0x005b10e0 (slot +0 of an 8-byte
   entry, the u16 at +4 passed as the second argument). Body: *p3 = *(*(p1 + 0x20) + 0x28); eax = p1 at the ret (0x005b0f70 mov eax,[esp+4] stays live, the
   store goes through ecx at 0x005b0f7a), so the source returns param_1 (same shape as 0x005b0f10). */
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
typedef unsigned int undefined4;
// MATCH: 0x005b0f70 FUN_005b0f70
int FUN_005b0f70(int param_1,undefined4 param_2,undefined4 *param_3)

{
  *param_3 = *(undefined4 *)(*(int *)(param_1 + 0x20) + 0x28);
  return param_1;
}
