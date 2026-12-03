// FLAGS: /O2 /Ob1 /G5
/* RACE-TICK-SRC-AUDIO-62 0x005b7a90 (145 B), new source from the listing (decomp_pc.py --create, Ghidra-missed). Stored
   by 0x005b74c0 into slot +0x3c of the audio-stream object (mov [esi+0x3c],0x5b7a90 at 0x005b770d). Calls 0x005b0f10(param_1, param_2), zeroes *param_2, fills
   a 0x44-byte local with 0x005b11f0 and copies 14 of its 15 leading dwords to param_2+0x1c..+0x54: +0x4c is not
   written (no store to [esi+0x4c] in 0x005b7ab4..0x005b7b18). Returns param_1. */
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
typedef struct {
  int f[15];
  void *cb;
  void *ctx;
} AudCfg_5b77;
int FUN_005b0f10(int p0, int *p1);
void FUN_005b11f0(AudCfg_5b77 *p0);

// MATCH: 0x005b7a90 FUN_005b7a90
int FUN_005b7a90(int param_1, int *param_2)
{
  AudCfg_5b77 c;

  FUN_005b0f10(param_1, param_2);
  *param_2 = 0;
  FUN_005b11f0(&c);
  param_2[7] = c.f[0];
  param_2[0xd] = c.f[6];
  param_2[0xe] = c.f[7];
  param_2[9] = c.f[2];
  param_2[0xb] = c.f[4];
  param_2[0xc] = c.f[5];
  param_2[10] = c.f[3];
  param_2[8] = c.f[1];
  param_2[0x15] = c.f[14];
  param_2[0x14] = c.f[13];
  param_2[0xf] = c.f[8];
  param_2[0x10] = c.f[9];
  param_2[0x12] = c.f[11];
  param_2[0x11] = c.f[10];
  return param_1;
}
