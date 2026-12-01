// TOOLCHAIN rw9044
// FLAGS: /O2 /Ob1 /G5
/* RACE-LOAD-WALLS-RW (run 58, 2026-12-01): 0x0053d460 rewritten from the raw g2s body (47.5%, rw9044) to BYTE-IDENTICAL
   under rw9044 (VC6 SP5 cl 12.00.8804 + c2 13.00.9044, L-131). Levers: typed records; the allocation-failure RwError
   path first (0x0053d4b7..0x0053d4e3) with its 2-dword error record in a block-scope local that shares the frame slot
   of the default options record; tmp = idx + n kept as a variable (ebp, lea at 0x0053d4e9) and the memcpy intrinsic
   (rep movsd at 0x0053d4f5); the reorder loop written as io[i] = tmp[idx[i]] (c2 copies io into ecx after the
   n != 0 guard, 0x0053d518); and the no-flag call as res = FUN_0053dba0(..., 0) in an else arm with one return
   (the dead mov esi,eax at 0x0053d595).
   Mechanics: opts NULL -> a zeroed local {flags, cb, data}. flags bit 0: idx = RwGlobals+0x108 alloc(n*10, 0x1011d)
   (call at 0x0053d4a6); NULL -> RwError {0x11d, FUN_004d7ff0(0x80000013, n*10)} via FUN_004d8480, return 0. Else copy
   the n 8-byte records of io behind the n index words, res = FUN_0053dba0(p2, p3, n, p5, idx); on res != 0 reorder io
   by idx and call opts->cb(p1, res, idx, opts->data) when set; free idx (RwGlobals+0x10c); return res. Without the
   flag: FUN_0053dba0(p2, p3, n, p5, 0). */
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
MGLOBAL(int, DAT_007d3ff8, 0x007d3ff8);
typedef struct { int a; int b; } Pr53d460;
typedef void (*Cb53d460)(int, int, unsigned short *, int);
typedef struct { uint flags; Cb53d460 cb; int data; } Op53d460;
typedef struct { int id; int code; } Er53d460;
typedef void *(*Alloc53d460)(uint, uint);
typedef void (*Free53d460)(void *);
int FUN_004d7ff0(int p0, uint p1);
void FUN_004d8480(Er53d460 *p0);
int FUN_0053dba0(int p0, int p1, uint p2, int p3, unsigned short *p4);
void *memcpy(void *, const void *, unsigned int);
#pragma intrinsic(memcpy)
// MATCH: 0x0053d460 FUN_0053d460
int FUN_0053d460(int p1, int p2, int p3, uint n, int p5, Pr53d460 *io, Op53d460 *opts)
{
  Op53d460 loc;
  unsigned short *idx;
  Pr53d460 *tmp;
  int res;
  uint i;

  if (opts == 0) {
    loc.flags = 0;
    loc.cb = 0;
    loc.data = 0;
    opts = &loc;
  }
  if (opts->flags & 1) {
    idx = (unsigned short *)(*(Alloc53d460 *)(DAT_007d3ff8 + 0x108))(n * 10, 0x1011d);
    if (idx == 0) {
      Er53d460 e;
      e.id = 0x11d;
      e.code = FUN_004d7ff0(0x80000013, n * 10);
      FUN_004d8480(&e);
      return 0;
    }
    tmp = (Pr53d460 *)(idx + n);
    memcpy(tmp, io, n * 8);
    res = FUN_0053dba0(p2, p3, n, p5, idx);
    if (res != 0) {
      for (i = 0; i < n; i++) {
        io[i] = tmp[idx[i]];
      }
      if (opts->cb != 0) {
        opts->cb(p1, res, idx, opts->data);
      }
    }
    (*(Free53d460 *)(DAT_007d3ff8 + 0x10c))(idx);
  } else {
    res = FUN_0053dba0(p2, p3, n, p5, 0);
  }
  return res;
}
