// TOOLCHAIN rw9044
// FLAGS: /O2 /Ob1 /G5
/* RACE-LOAD-WALLS-RW (run 58, 2026-12-01): 0x0053e430 rewritten from the h3 hand body (44.2%, ddk) to BYTE-IDENTICAL
   under rw9044 (VC6 SP5 cl 12.00.8804 + c2 13.00.9044, L-131). Levers, in the order they moved the score:
   typed records in place of int arithmetic (73.7), the index vertex list read through a local pointer ix = p->idx so
   c2 keeps j as an index (`mov ax,[esi+edx*2]` at 0x0053e491, `cmp edx,3; jb` at 0x0053e4dd) (88.2), the switch on
   mask & 3 with case 1, case 2/3, case 0 in that source order (blocks at 0x0053e4f5 / 0x0053e507 / 0x0053e519),
   n2 = 0 before n1 = 0 (stores at 0x0053e454 / 0x0053e458) (89.1), and nd = -(d = ...) as one statement before
   mask &= flags, which gives `fst d; fchs; fcom maxneg` (0x0053e4a8..0x0053e4ae) with d kept in its frame slot (100).
   Mechanics: per polygon from b->polys[b->first] (record 8 B: index list, side word at +4), b->npolys times:
   for its 3 vertex indices, d = pos[axis] - value, mask &= vertex flags, track max(-d) and max(d); then side 1 or 2
   by mask (case 0 by comparing the two maxima, also tracking posdist / negdist); out = {n1, n2, posdist + value,
   value - negdist}. posdist starts from the float at 0x005d757c (fld at 0x0053e438, held on the x87 stack). */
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
MGLOBAL(float, DAT_005d757c, 0x005d757c);
typedef struct { char *pos; uint flags; int pad; } BV53e430;
typedef struct { unsigned short *idx; int side; } BP53e430;
typedef struct { int pad0; BV53e430 *verts; BP53e430 *polys; int pad[8]; int npolys; int first; } BB53e430;
// MATCH: 0x0053e430 FUN_0053e430
void FUN_0053e430(int param_1,int param_2,float param_3,int *param_4)
{
  BB53e430 *b;
  BP53e430 *p;
  BV53e430 *verts;
  BV53e430 *v;
  unsigned short *ix;
  int i;
  uint j;
  uint mask;
  int n1;
  int n2;
  float d;
  float nd;
  float maxpos;
  float maxneg;
  float posdist;
  float negdist;

  b = (BB53e430 *)param_1;
  posdist = DAT_005d757c;
  p = &b->polys[b->first];
  verts = b->verts;
  n2 = 0;
  n1 = 0;
  negdist = 0.0f;
  for (i = b->npolys - 1; i >= 0; i--) {
    mask = 3;
    maxpos = 0.0f;
    maxneg = 0.0f;
    ix = p->idx;
    for (j = 0; j < 3; j++) {
      v = &verts[ix[j]];
      nd = -(d = *(float *)(v->pos + param_2) - param_3);
      mask &= v->flags;
      if (nd > maxneg) {
        maxneg = nd;
      } else if (d > maxpos) {
        maxpos = d;
      }
    }
    switch (mask & 3) {
    case 1:
      p->side = 1;
      n1++;
      break;
    case 2:
    case 3:
      p->side = 2;
      n2++;
      break;
    case 0:
      if (maxpos > maxneg) {
        p->side = 2;
        n2++;
        if (maxneg > negdist) {
          negdist = maxneg;
        }
      } else {
        p->side = 1;
        n1++;
        if (maxpos > posdist) {
          posdist = maxpos;
        }
      }
      break;
    }
    p++;
  }
  param_4[0] = n1;
  param_4[1] = n2;
  *(float *)&param_4[2] = posdist + param_3;
  *(float *)&param_4[3] = param_3 - negdist;
}
