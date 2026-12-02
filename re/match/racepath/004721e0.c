// FLAGS: /O2 /GS /Ob1
/* RACE-TICK-SRC-NOROW-A 0x004721e0 (run 60): hand source from the original disassembly (256 B, 0x004721e0..0x004722df).
   Referenced as data from 0x004722e0 (0x004722e7, 0x004722f4). ref1 census n1: 104 calls warp -> anchor, 248644 total.
   Mechanical: cam = dword [[0x007d3ff8]]; s = 0x004e6100(a); pd = a + dword [0x0086ecd4]. When pd[0] (float) ==
   0xbf800000 (-1.0f; integer compare at 0x00472208): 0x004e5fc0(a) if byte [a+0x4c] & 2; t = [a+0x28] /
   0x004c3b30(0x37826136); pd[0] = t*t. d = (dy*dy + dx*dx + dz*dz) * [cam+0x68] with dx/dy/dz = [[cam+4]+0x40/0x44/0x48]
   - s[0/1/2]. pd[2] != 0: 0x004e68a0(a, [pd[2]+0x18], 1), call [0x0086ecd0](a). Else when d < pd[0]: if pd[1] != 0,
   0x004721b0(a, {d, pd[0], pd[0] * [0x005cc32c]}) ([0x005cc32c] = 0x3f000000, written as the 0.5f literal);
   call [0x0086ecd0](a). Returns a. Levers: dz*dz + (dx*dx + dy*dy) (0x0047224f..0x0047225d), the distance a scalar until it is
   stored after the compare (0x00472295). */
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
typedef int (*AtomCB_004721e0)(int atomic);
typedef struct { float r2; int a; int b; } Pd_004721e0;
MGLOBAL(int *, DAT_007d3ff8, 0x007d3ff8);
MGLOBAL(int, DAT_0086ecd4, 0x0086ecd4);
MGLOBAL(AtomCB_004721e0, DAT_0086ecd0, 0x0086ecd0);
#ifdef __cplusplus
extern "C" {
#endif
float *FUN_004e6100(int p0);
void FUN_004e5fc0(int p0);
float FUN_004c3b30(float p0);
void FUN_004e68a0(int p0, int p1, int p2);
void FUN_004721b0(int p0, float *p1);
#ifdef __cplusplus
}
#endif

// MATCH: 0x004721e0 FUN_004721e0
int FUN_004721e0(int atomic)
{
  int cam;
  float *s;
  Pd_004721e0 *pd;
  float t;
  float dx;
  float dy;
  float dz;
  float dist;
  float d[3];

  cam = *DAT_007d3ff8;
  s = FUN_004e6100(atomic);
  pd = (Pd_004721e0 *)(DAT_0086ecd4 + atomic);
  if (pd->r2 == -1.0f) {
    if (*(unsigned char *)(atomic + 0x4c) & 2)
      FUN_004e5fc0(atomic);
    t = *(float *)(atomic + 0x28) / FUN_004c3b30(1.5542475e-05f);
    pd->r2 = t * t;
  }
  dx = *(float *)(*(int *)(cam + 4) + 0x40) - s[0];
  dy = *(float *)(*(int *)(cam + 4) + 0x44) - s[1];
  dz = *(float *)(*(int *)(cam + 4) + 0x48) - s[2];
  dist = (dz * dz + (dx * dx + dy * dy)) * *(float *)(cam + 0x68);
  if (pd->b != 0) {
    FUN_004e68a0(atomic, *(int *)(pd->b + 0x18), 1);
    DAT_0086ecd0(atomic);
    return atomic;
  }
  if (dist < pd->r2) {
    d[0] = dist;
    if (pd->a != 0) {
      d[2] = pd->r2 * 0.5f;
      d[1] = pd->r2;
      FUN_004721b0(atomic, d);
    }
    DAT_0086ecd0(atomic);
  }
  return atomic;
}
