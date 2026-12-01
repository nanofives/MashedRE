// FLAGS: /O2 /Ob1 /G5
/* RACE-LOAD-WALLS-PHYS-SRC 2026-12-01 0x00563e70: written from the disassembly. Node pool of 8-byte records
   {u16 +0, u16 +2, u16 +4, u16 +6} at *(param_1+8), free-list head u16 at param_1+0xc (0x00563e76). Returns when the
   head is 0xffff (0x00563e7a, 0x00563e83); else takes two nodes e1, e2 from the free list (0x00563ea1, 0x00563eb3),
   writes +4/+6 of both (0x00563ebc..0x00563ede) and links e1 after param_2 and e2 after param_3 through +0/+2
   (0x00563eee..0x00563f55). Field names are mechanical (a, next, c, d). */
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
typedef struct { unsigned short a; unsigned short next; unsigned short c; unsigned short d; } N00563e70;
typedef struct { int pad0; int pad4; N00563e70 *b; unsigned short free; } P00563e70;
// MATCH: 0x00563e70 FUN_00563e70
void FUN_00563e70(P00563e70 *o,unsigned short p2,unsigned short p3)
{
  unsigned short e1;
  unsigned short e2;
  unsigned short n;

  e1 = o->free;
  if (e1 == 0xffff) {
    return;
  }
  e2 = o->b[e1].next;
  o->free = e2;
  o->free = o->b[e2].next;
  o->b[e1].c = p3;
  o->b[e1].d = e2;
  o->b[e2].c = p2;
  o->b[e2].d = e1;
  n = o->b[p2].next;
  o->b[e1].next = n;
  o->b[e1].a = p2;
  o->b[n].a = e1;
  o->b[p2].next = e1;
  n = o->b[p3].next;
  o->b[e2].next = n;
  o->b[e2].a = p3;
  o->b[n].a = e2;
  o->b[p3].next = e2;
}
