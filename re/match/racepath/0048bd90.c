// FLAGS: /O2 /GS /Ob1
/* RACE-TICK-SRC-NOROW-A 0x0048bd90 (run 60): hand source from the original disassembly (57 B, 0x0048bd90..0x0048bdc9,
   flow_extent.py; Ghidra has no function there). The body reads no argument (0x00451280 pushes one, 0 at 0x00451290).
   Mechanical: calls 0x0048bc20(dword [0x00722134], 0x00722128, 0x20); copies the three dwords at 0x00467210(0) + 0x30 to
   0x0086ae00 / 0x0086ae04 / 0x0086ae08 (one add esp,0x10 for both calls at 0x0048bdc0). */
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
typedef struct { float x, y, z; } V3_0048bd90;
MGLOBAL(int, DAT_00722134, 0x00722134);
MGLOBALA(int, DAT_00722128, 3, 0x00722128);
MGLOBAL(V3_0048bd90, DAT_0086ae00, 0x0086ae00);
#ifdef __cplusplus
extern "C" {
#endif
void FUN_0048bc20(int p0, int *p1, int p2);
int FUN_00467210(int p0);
#ifdef __cplusplus
}
#endif

// MATCH: 0x0048bd90 FUN_0048bd90
void FUN_0048bd90(void)
{
  FUN_0048bc20(DAT_00722134, DAT_00722128, 0x20);
  DAT_0086ae00 = *(V3_0048bd90 *)(FUN_00467210(0) + 0x30);
}
