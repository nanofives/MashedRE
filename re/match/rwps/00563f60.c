// FLAGS: /O2 /Ob1 /G5
/* RACE-LOAD-WALLS-PHYS-SRC 2026-12-01 0x00563f60: written from the disassembly. Same node pool as 0x00563e70.
   While node param_2's +2 word e differs from param_2 (0x00563f84, 0x0056402a): unlinks e and its +6 partner tw from
   their +0/+2 lists (0x00563fb5..0x00563ffc), pushes both on the free list at param_1+0xc (0x00564008..0x0056401e). */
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
typedef struct { unsigned short a; unsigned short next; unsigned short c; unsigned short d; } N00563f60;
typedef struct { int pad0; int pad4; N00563f60 *b; unsigned short free; } P00563f60;
// MATCH: 0x00563f60 FUN_00563f60
void FUN_00563f60(P00563f60 *o,unsigned short v)
{
  unsigned short e;
  unsigned short tw;
  unsigned short nx;
  unsigned short pv;

  for (e = o->b[v].next; e != v; e = o->b[v].next) {
    nx = o->b[e].next;
    tw = o->b[e].d;
    pv = o->b[e].a;
    o->b[nx].a = pv;
    o->b[pv].next = nx;
    nx = o->b[tw].next;
    pv = o->b[tw].a;
    o->b[nx].a = pv;
    o->b[pv].next = nx;
    o->b[e].next = o->free;
    o->b[tw].next = e;
    o->free = tw;
  }
}
