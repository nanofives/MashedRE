// FLAGS: /O2 /Ob1 /G5
/* RACE-LOAD-WALLS-PHYS-SRC-2 2026-12-01 0x005646c0: written from the disassembly and checked against it block by block.
   RACE-LOAD-WALLS-PHYS-SRC-3 2026-12-01: 89.7% -> 99.7% (390/390 ins, 16 differing bytes). Levers, each measured:
   cur = boxes[sp] before cell = stk[sp] with cell an unsigned short (sp in EAX and the `mov ebp, eax` copy at 0x005646ff,
   `mov ax` + `and eax, 0xffff` at 0x00564701..0x0056470a); j2 named before j (the dead initializer `j2 = -1`), so the
   visit-exit reloads come in the original's order, `mov ecx, [esp+0x14]` before `mov edx, [esp+0x10]` (0x00564b2e).
   NOT byte-identical: `mov [esp+0x18], 0xff` is scheduled after `fstp [esp+0x3c]` / `fld` / `fmul` in the original
   (0x00564898) and before the fstp in this build; about 90 variants (source position, aliasing, types, scope,
   constant forms, if-forms) leave it there. Frame 0x2ad8 (__chkstk call 0x005646c5). Walks the grid at
   param_1 from the root box param_1+0x7fe0 with an explicit stack (word stk[320] at esp+0x68, 8-float boxes[320] at
   esp+0x2e8; root pushed 0x005646d5..0x005646e9):
   - pop: cell = stk[sp] (0x00564701), node list head = low 10 bits of the word param_1+(cell*5+0x2607)*4 (0x0056471d),
     cur = boxes[sp] (0x00564735);
   - visit (0x0056473d..0x0056485e, same code again at 0x00564a0c..0x00564b28): for each node k = id word & 0x3ff, increments
     the dword 0x007dc8c8, and when the six x87 compares of box k (param_1+k*0x20) against param_2 pass and either the dword
     t = param_1+0xc018 is 0 or bit (w[k] + w[param_3]*t[1]) of the bit array at t+0xc is clear (w = words at
     param_1+0xb810; 0x005647d9..0x00564820), increments the dword 0x007dc8cc and calls 0x00563e70(*(param_1+0xc010),
     param_3, k) (0x00564845);
   - m = cur blended with the constants 0x005cc318 (0.6f) and 0x005e5418 (0.39999998f) (0x0056486c..0x00564920, the same
     statement form as 0x005641b0); mask = 0xff, then 0xaa / &0x55 / &0xcc / &0x33 / &0xf0 / &0xf from six compares of
     param_2 against m (0x00564924..0x0056499f);
   - for j = 0..7 (j2 = -1..-8, 0x005649a4..0x00564c5c) with mask bit j set: w = slot word param_1+0x9820+(cell*10+j)*2;
     bit 15 set: visit the list in its low 10 bits (0x005649eb..0x00564b36); else stk[sp] = w and the child box at
     boxes[sp] gets per-axis (1-b)*cur + b*m with b = bits of j (+0x10..+0x18) and of j2 (+0..+8), sp++ (0x00564b3b..0x00564c4c);
   - repeats while sp > 0 (0x00564c62).
   Node records are 4 bytes at param_1+0x881e (+0 id word, +2 next). Names are mechanical. The child box pointer is a float
   pointer at boxes[sp]+0x14 because the original addresses the child box from ESI = esp+sp*32+0x2fc (0x005649b1).
   FUN_00563e70 is declared here with unsigned int parameters (the original masks param_3 before the push, 0x0056483d);
   its own source re/match/rwps/00563e70.c declares unsigned short: same cdecl stack slots. */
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
#ifndef B5641B0_DEFINED
#define B5641B0_DEFINED
typedef struct { float x; float y; float z; float w; } V5641b0;
typedef struct { V5641b0 a; V5641b0 b; } B5641b0;
#endif
MGLOBAL(int, DAT_007dc8c8, 0x007dc8c8);
MGLOBAL(int, DAT_007dc8cc, 0x007dc8cc);
void FUN_00563e70(int param_1,unsigned int param_2,unsigned int param_3);
#define G_ID(p,i)   (*(unsigned short *)((p) + 0x881e + (i) * 4))
#define G_NEXT(p,i) (*(unsigned short *)((p) + 0x8820 + (i) * 4))
#define G_SLOT(p,i) (*(unsigned short *)((p) + 0x9820 + (i) * 2))
#define G_BOX(p,i)  ((B5641b0 *)((p) + (i) * 0x20))
#define G_W(p,i)    (*(unsigned short *)((p) + 0xb810 + (i) * 2))
/* the node-list visit, the same code at 0x0056473d..0x0056485e and 0x00564a0c..0x00564b28 */
#define BIT ((unsigned int)(G_W(p,k) + G_W(p,id) * *(int *)(t + 4)))
#define VISIT_LIST() \
    for (; node != 0x3ff; node = G_NEXT(p,node)) { \
      k = G_ID(p,node) & 0x3ff; \
      DAT_007dc8c8++; \
      if (G_BOX(p,k)->b.x <= box->a.x && box->b.x <= G_BOX(p,k)->a.x && \
          G_BOX(p,k)->b.y <= box->a.y && box->b.y <= G_BOX(p,k)->a.y && \
          G_BOX(p,k)->b.z <= box->a.z && box->b.z <= G_BOX(p,k)->a.z && \
          ((t = *(int *)(p + 0xc018)) == 0 || \
           (*(unsigned int *)(t + 0xc + (BIT >> 5) * 4) & 1 << (BIT & 0x1f)) == 0)) { \
        DAT_007dc8cc++; \
        FUN_00563e70(*(int *)(p + 0xc010),id,k); \
      } \
    }
// MATCH: 0x005646c0 FUN_005646c0
void FUN_005646c0(int p,B5641b0 *box,unsigned short id)
{
  int sp;
  unsigned short cell;
  unsigned short node;
  unsigned short k;
  int t;
  int mask;
  int j;
  int j2 = -1;
  unsigned short w;
  float *fp;
  B5641b0 m;
  B5641b0 cur;
  unsigned short stk[320];
  B5641b0 boxes[320];

  boxes[0] = *(B5641b0 *)(p + 0x7fe0);
  stk[0] = 0;
  sp = 1;
  do {
    sp--;
    cur = boxes[sp];
    cell = stk[sp];
    node = *(unsigned short *)(p + (cell * 5 + 0x2607) * 4) & 0x3ff;
    VISIT_LIST();
    mask = 0xff;
    m.b.x = cur.b.x * 0.6f;
    m.b.y = cur.b.y * 0.6f;
    m.b.z = cur.b.z * 0.6f;
    m.b.x += cur.a.x * 0.39999998f;
    m.b.y += cur.a.y * 0.39999998f;
    m.b.z += cur.a.z * 0.39999998f;
    m.a.x = cur.a.x * 0.6f;
    m.a.y = cur.a.y * 0.6f;
    m.a.z = cur.a.z * 0.6f;
    m.a.x += cur.b.x * 0.39999998f;
    m.a.y += cur.b.y * 0.39999998f;
    m.a.z += cur.b.z * 0.39999998f;
    if (box->b.x > m.a.x) {
      mask = 0xaa;
    }
    if (box->a.x < m.b.x) {
      mask &= 0x55;
    }
    if (box->b.y > m.a.y) {
      mask &= 0xcc;
    }
    if (box->a.y < m.b.y) {
      mask &= 0x33;
    }
    if (box->b.z > m.a.z) {
      mask &= 0xf0;
    }
    if (box->a.z < m.b.z) {
      mask &= 0xf;
    }
    j = 0;
    j2 = -1;
    fp = &boxes[sp].b.y;
    do {
      if ((mask & 1 << j) != 0) {
        w = G_SLOT(p,cell * 10 + j);
        if ((w & 0x8000) != 0) {
          node = G_SLOT(p,(unsigned short)j + cell * 10) & 0x3ff;
          VISIT_LIST();
        }
        else {
          stk[sp] = w;
          fp[-1] = (float)(1 - (j & 1)) * cur.b.x + (float)(j & 1) * m.b.x;
          fp[0] = (float)(1 - (j >> 1 & 1)) * cur.b.y + (float)(j >> 1 & 1) * m.b.y;
          fp[1] = (float)(1 - (j >> 2 & 1)) * cur.b.z + (float)(j >> 2 & 1) * m.b.z;
          fp[-5] = (float)(1 - (j2 & 1)) * cur.a.x + (float)(j2 & 1) * m.a.x;
          fp[-4] = (float)(1 - (j2 >> 1 & 1)) * cur.a.y + (float)(j2 >> 1 & 1) * m.a.y;
          fp[-3] = (float)(1 - (j2 >> 2 & 1)) * cur.a.z + (float)(j2 >> 2 & 1) * m.a.z;
          sp++;
          fp += 8;
        }
      }
      j++;
      j2--;
    } while (j2 > -9);
  } while (sp > 0);
}
