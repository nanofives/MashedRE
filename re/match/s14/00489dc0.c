// FLAGS: /O2 /GS /Ob1
/* RACE-TICK-SRC-NOROW-A (run 60): body rewritten from the original disassembly, 657 B whole symbol BYTE-IDENTICAL.
   Levers: float structs for the {0,0,1.0,1.0} / {0.1,0.1} / {0,0,0,1000.0} locals and struct copies to +0xd8 / +0xb8 /
   [[slot+0x18]+0x5c]+4 (copies at 0x00489f0c, 0x00489f52); the two outer locals assigned after the 0x004c0b30 call
   (stores scheduled after test eax,eax at 0x00489dd7); the slot DAT_007067dc[i] re-read at every use; +0x40 |= 0x80000
   written as x = x | 0x80000 (load / or / store at 0x00489f7b..0x00489f87); the {pointer, stride} out record kept. */
/* RACE-LOAD-WALLS-RW (run 58, 2026-12-01): the out pair of FUN_00535700 is one 8-byte record (pointer at [esp+8],
   stride at [esp+0xc] after the call at 0x00489ffe; loop 0x0048a011..0x0048a035). The raw body passed &puStack_30 of two
   separate locals, so FUN_00535700 (re/match/rwl03/00535700.c, which writes out[0] and out[1]) stored the stride over
   another frame slot: replay CRASH "read 0x4 at eip 0x4" (verify/provinsitu_ref1_20261121/VERDICTS.tsv). Now a struct.
   MATCH-S14 0x00489dc0: raw g2s.py output (re/tools/match/g2s.py on decomp_pc.py --port --callees), body
   unchanged; globals moved to MGLOBAL. Score: see verify/matchs14_20261102/results.tsv. */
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
typedef int (*Alloc489dc0)(int, int);
typedef struct { float a, b, c, d; } F4_00489dc0;
typedef struct { float a, b; } F2_00489dc0;
typedef struct { unsigned char *p; int stride; } Out_00489dc0;
MGLOBAL(int, DAT_007d3ff8, 0x007d3ff8);
MGLOBAL(int, DAT_007067ec, 0x007067ec);
MGLOBAL(int, DAT_007dc57c, 0x007dc57c);
MGLOBALA(int, DAT_007067b8, 4, 0x007067b8);
MGLOBALA(int, DAT_007067dc, 4, 0x007067dc);
MGLOBALA(int, DAT_007067fc, 4, 0x007067fc);
#ifdef __cplusplus
extern "C" {
#endif
void FUN_00489da0(int p0);
int FUN_004c0b30(void);
void FUN_004e7e30(int p0, int p1);
void FUN_004e8090(int p0, int p1);
int FUN_00534b60(int p0, int p1, int p2);
int FUN_00535700(int p0, Out_00489dc0 *p1, int p2, int p3);
#ifdef __cplusplus
}
#endif

// MATCH: 0x00489dc0 FUN_00489dc0
void FUN_00489dc0(int param_1, int param_2)
{
  Out_00489dc0 out;
  F2_00489dc0 s;
  F4_00489dc0 d;
  int raster;
  int n;
  int t;

  raster = FUN_004c0b30();
  d.a = 0.0f;
  d.b = 0.0f;
  d.c = 1.0f;
  d.d = 1.0f;
  s.a = 0.1f;
  s.b = 0.1f;
  if (DAT_007067fc[param_1] == 0) {
    DAT_007067fc[param_1] = (*(Alloc489dc0 *)(DAT_007d3ff8 + 0x108))(0x4000, 0);
  }
  if (DAT_007067dc[param_1] == 0) {
    F4_00489dc0 c = { 0.0f, 0.0f, 0.0f, 1000.0f };
    DAT_007067ec = param_2;
    DAT_007067dc[param_1] = FUN_00534b60(0x200, 0x80007, 0);
    *(int *)(*(int *)(DAT_007067dc[param_1] + DAT_007dc57c) + 0xa4) = 5;
    *(int *)(*(int *)(DAT_007dc57c + DAT_007067dc[param_1]) + 0xa8) = 6;
    *(uint *)(*(int *)(DAT_007dc57c + DAT_007067dc[param_1]) + 0x40) |= 0x10000000;
    *(uint *)(*(int *)(DAT_007dc57c + DAT_007067dc[param_1]) + 0x40) |= 0x800000;
    *(int *)(*(int *)(DAT_007dc57c + DAT_007067dc[param_1]) + 4) = 0x200;
    FUN_004e7e30(DAT_007067dc[param_1], raster);
    *(F4_00489dc0 *)(*(int *)(*(int *)(DAT_007067dc[param_1] + 0x18) + 0x5c) + 4) = c;
    *(int *)(*(int *)(DAT_007dc57c + DAT_007067dc[param_1]) + 0xac) = 1;
    *(F4_00489dc0 *)(*(int *)(DAT_007dc57c + DAT_007067dc[param_1]) + 0xd8) = d;
    *(uint *)(*(int *)(DAT_007dc57c + DAT_007067dc[param_1]) + 0x40) =
        *(uint *)(*(int *)(DAT_007dc57c + DAT_007067dc[param_1]) + 0x40) | 0x80000;
    *(F2_00489dc0 *)(*(int *)(DAT_007dc57c + DAT_007067dc[param_1]) + 0xb8) = s;
    *(uint *)(*(int *)(DAT_007dc57c + DAT_007067dc[param_1]) + 0x40) |= 0x4000;
    if (DAT_007067ec != 0) {
      t = DAT_007067ec;
      *(char *)(t + 0x50) = 2;
      FUN_004e8090(**(int **)(*(int *)(DAT_007067dc[param_1] + 0x18) + 0x20), t);
    }
    FUN_00535700(DAT_007067dc[param_1], &out, 2, 0x40000000);
    n = 0x200;
    do {
      out.p[0] = 0xff;
      out.p[1] = 0xff;
      out.p[2] = 0xff;
      out.p[3] = 0xff;
      out.p = out.p + out.stride;
      n = n - 1;
    } while (n != 0);
  }
  DAT_007067b8[param_1] = 0;
  FUN_00489da0(param_1);
}
