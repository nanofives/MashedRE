// TOOLCHAIN rw9044
// FLAGS: /O2 /Ob1 /G5
/* RACE-LOAD-WALLS-RW (run 58, 2026-12-01): new source for 0x0053d2b0 (no_source wall, 292 B), from the disassembly.
   55.0% under rw9044 (regs 62.2%, ops 91.0%, 111/111 ins); not a match. Mechanics: RwStreamRead (FUN_004cc790) of a
   4-byte version into the obj argument slot (0x0053d2c5); version < 0x36001 (0x0053d2d7): read a 4-byte count
   (0x0053d2ed); when *obj == 8 the 6-float box is {c + r, c - r} of the sphere at *(obj+0x5c)+4 (0x0053d305..0x0053d341),
   else the 24 bytes at obj+0x60 (rep movsd at 0x0053d355); *(obj+offset) = FUN_0053d920(stream, count, version - 1,
   &box, &ok) with ok = 0 in the stream argument slot (0x0053d362); ok != 0 returns stream (0x0053d390). Else
   FUN_004cc5e0(stream, 0x2c, 0, 0) (0x0053d39f) then *(obj+offset) = FUN_0053d820(stream) (0x0053d3b2). Returns stream
   when *(obj+offset) != 0, else 0 (neg/sbb/and at 0x0053d3c9). Residual: the original keeps obj in ebp and recomputes
   obj+offset at each use; c2 here keeps obj+offset in esi (one frame dword more, 0x20 against 0x1c). Tried: call result
   through a temp, int / void* / char* arithmetic for the slot address, a local copy of obj, per-branch return, ddk. */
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
typedef struct { float x, y, z; } V3_53d2b0;
typedef struct { V3_53d2b0 sup; V3_53d2b0 inf; } BBox53d2b0;
typedef struct { V3_53d2b0 c; float r; } Sph53d2b0;
int FUN_004cc790(int stream, void *buf, uint n);
int FUN_004cc5e0(int stream, int type, uint *len, uint *ver);
int FUN_0053d920(int stream, int count, uint ver, BBox53d2b0 *bb, int *ok);
int FUN_0053d820(int stream);
// MATCH: 0x0053d2b0 FUN_0053d2b0
int FUN_0053d2b0(int stream, int len, char *obj, int offset)
{
  uint version;
  int count;
  int ok;
  BBox53d2b0 bb;
  Sph53d2b0 *s;
  char *o;

  o = obj;
  if (!FUN_004cc790(stream, &version, 4)) {
    return 0;
  }
  if (version < 0x36001) {
    if (!FUN_004cc790(stream, &count, 4)) {
      return 0;
    }
    if (*o == 8) {
      s = (Sph53d2b0 *)(*(int *)(o + 0x5c) + 4);
      bb.inf.x = s->c.x - s->r;
      bb.inf.y = s->c.y - s->r;
      bb.inf.z = s->c.z - s->r;
      bb.sup.x = s->r + s->c.x;
      bb.sup.y = s->r + s->c.y;
      bb.sup.z = s->r + s->c.z;
    } else {
      bb = *(BBox53d2b0 *)(o + 0x60);
    }
    ok = 0;
    *(int *)(o + offset) = FUN_0053d920(stream, count, version - 1, &bb, &ok);
    if (ok) {
      return stream;
    }
  } else {
    if (!FUN_004cc5e0(stream, 0x2c, 0, 0)) {
      return 0;
    }
    *(int *)(o + offset) = FUN_0053d820(stream);
  }
  return *(int *)(o + offset) ? stream : 0;
}
