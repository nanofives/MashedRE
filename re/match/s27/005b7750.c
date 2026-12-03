// FLAGS: /O2 /Ob1 /G5
// TOOLCHAIN rw9044
/* RACE-TICK-SRC-AUDIO-62 0x005b7750 (290 B), new source from the listing (decomp_pc.py --create, Ghidra-missed). Stored
   by 0x005b74c0 into slot +0x28 of the audio-stream object (0x005b7714); caller of it is the slot call. Copies the 15
   dwords at param_3+0x1c..+0x54 into a 0x44-byte local with the callback 0x005b78c0 and param_1 at +0x3c / +0x40
   (0x005b77c9 / 0x005b77cd), unlinks param_1 from its list (+0x14 / +0x18), then 0x005b0df0 (5 args pushed,
   0x005b7814..0x005b7818), 0x005b1260(param_1 + 0x5c, &local), and stores
   FUN_005ad0b0(FUN_005ad6a0(&DAT_005e6cf0), *param_1, param_3[5], param_3[6]) at +0x58 (arities from the matched
   sources of 0x005ad6a0 / 0x005ad0b0, as 0x005b0df0's sibling note).
   Toolchain rw9044 (VC6 SP5 + Processor Pack c2 9044, L-131): under the XP DDK c2 threads the two `return 0` paths into
   one `xor eax,eax` epilogue (best 89.9%); c2 9044 keeps the original's two inline epilogues that return the callee's
   zero eax (0x005b7825, 0x005b7840). Copy statements in the order that gives the original's load / store schedule
   (0x005b775d..0x005b77d9); the obvious offset order is 75.8%. */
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
int FUN_005b1160(int *p0, int p1, int p2);
int FUN_005b0df0(int *p0, int p1, int p2, int p3, int p4);
int FUN_005b1260(int *p0, AudCfg_5b77 *p1);
int FUN_005ad6a0(unsigned char *p0);
int FUN_005ad0b0(int p0, int p1, int p2, int p3);
void FUN_005b78c0(void);
MGLOBAL(unsigned char, DAT_005e6cf0, 0x005e6cf0);

// MATCH: 0x005b7750 FUN_005b7750
int *FUN_005b7750(int *param_1, int param_2, int param_3, int param_4, int param_5)
{
  AudCfg_5b77 c;

  c.f[0] = *(int *)(param_3 + 0x1c);
  c.f[6] = *(int *)(param_3 + 0x34);
  c.f[7] = *(int *)(param_3 + 0x38);
  c.f[2] = *(int *)(param_3 + 0x24);
  c.f[4] = *(int *)(param_3 + 0x2c);
  c.f[5] = *(int *)(param_3 + 0x30);
  c.f[3] = *(int *)(param_3 + 0x28);
  c.f[1] = *(int *)(param_3 + 0x20);
  c.f[14] = *(int *)(param_3 + 0x54);
  c.f[13] = *(int *)(param_3 + 0x50);
  c.f[12] = *(int *)(param_3 + 0x4c);
  c.f[8] = *(int *)(param_3 + 0x3c);
  c.f[9] = *(int *)(param_3 + 0x40);
  c.ctx = param_1;
  c.cb = (void *)FUN_005b78c0;
  c.f[11] = *(int *)(param_3 + 0x48);
  c.f[10] = *(int *)(param_3 + 0x44);
  FUN_005b1160(param_1 + 0x7e, 0, 0);
  if (param_1[5] != 0) {
    *(int *)param_1[6] = param_1[5];
    *(int *)(param_1[5] + 4) = param_1[6];
    param_1[6] = 0;
    param_1[5] = 0;
  }
  if (FUN_005b0df0(param_1, param_2, param_3, param_4, param_5) == 0) {
    return 0;
  }
  if (FUN_005b1260(param_1 + 0x17, &c) == 0) {
    return 0;
  }
  param_1[0x16] = FUN_005ad0b0(FUN_005ad6a0(&DAT_005e6cf0), *param_1, *(int *)(param_3 + 0x14),
                               *(int *)(param_3 + 0x18));
  return param_1;
}
