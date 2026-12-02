// FLAGS: /O2 /GS /Ob1
/* RACE-TICK-SRC-NOROW-A 0x0048bc20 (run 60): hand source from the original disassembly (355 B, 0x0048bc20..0x0048bd83,
   flow_extent.py; Ghidra has no function there). Caller found: 0x0048bd90 (call 0x0048bd9d: args [0x00722134],
   0x00722128, 0x20).
   Mechanical: stores 0x004c0b30() to 0x00722138; p = 0x00534b60(arg2, 0x87, 0); with q = [[0x007dc57c] + p] re-read at
   each store: [q+0xa4] = 2, [q+0xa8] = 2, [q+0x40] |= 0x10000000, [q+0xac] = 1, [q+0x40] |= 0x800000, [q+4] = arg2;
   0x004e7e30(p, [0x00722138]); the four dwords {0, 0, 0, 0x42c80000} to [[p+0x18]+0x5c] + 4; [q+0xac] = 1;
   {0x3dcccccd, 0x3dcccccd} to q+0xb8; [q+0x40] |= 0x4000; when arg0 != 0: byte [[0x00722134]+0x50] = 2 and
   0x004e8090([[[p+0x18]+0x20]], [0x00722134]); dword [arg1] = p. Match levers: float struct for the {0,0,0,100.0f} local (an int struct is scalar-replaced),
   0x00722134 read inside the branch into one local, 0x00722138 file-static in the C view. */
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
typedef struct { float a, b, c, d; } QF4_0048bc20;
typedef struct { float a, b; } F2_0048bc20;
/* 0x00722138 is a file-static in the C view (DDKOBJ-STATIC-GLOBALS): extern, cl keeps the 0x00722138 load after the
   [q+4] store (0x0048bcd0 loads it before the store, which is then placed after both pushes at 0x0048bcdb). */
#ifndef __cplusplus
static int DAT_00722138;
#else
MGLOBAL(int, DAT_00722138, 0x00722138);
#endif
MGLOBAL(int, DAT_00722134, 0x00722134);
MGLOBAL(int, DAT_007dc57c, 0x007dc57c);
#ifdef __cplusplus
extern "C" {
#endif
int FUN_004c0b30(void);
int FUN_00534b60(int p0, int p1, int p2);
void FUN_004e7e30(int p0, int p1);
void FUN_004e8090(int p0, int p1);
#ifdef __cplusplus
}
#endif

// MATCH: 0x0048bc20 FUN_0048bc20
void FUN_0048bc20(int param_1, int *param_2, int param_3)
{
  QF4_0048bc20 c = { 0.0f, 0.0f, 0.0f, 100.0f };
  F2_0048bc20 s = { 0.1f, 0.1f };
  int t;
  int p;

  DAT_00722138 = FUN_004c0b30();
  p = FUN_00534b60(param_3, 0x87, 0);
  *(int *)(*(int *)(DAT_007dc57c + p) + 0xa4) = 2;
  *(int *)(*(int *)(DAT_007dc57c + p) + 0xa8) = 2;
  *(uint *)(*(int *)(DAT_007dc57c + p) + 0x40) |= 0x10000000;
  *(int *)(*(int *)(DAT_007dc57c + p) + 0xac) = 1;
  *(uint *)(*(int *)(DAT_007dc57c + p) + 0x40) |= 0x800000;
  *(int *)(*(int *)(DAT_007dc57c + p) + 4) = param_3;
  FUN_004e7e30(p, DAT_00722138);
  *(QF4_0048bc20 *)(*(int *)(*(int *)(p + 0x18) + 0x5c) + 4) = c;
  *(int *)(*(int *)(DAT_007dc57c + p) + 0xac) = 1;
  *(F2_0048bc20 *)(*(int *)(DAT_007dc57c + p) + 0xb8) = s;
  *(uint *)(*(int *)(DAT_007dc57c + p) + 0x40) |= 0x4000;
  if (param_1 != 0) {
    t = DAT_00722134;
    *(char *)(t + 0x50) = 2;
    FUN_004e8090(**(int **)(*(int *)(p + 0x18) + 0x20), t);
  }
  *param_2 = p;
}
