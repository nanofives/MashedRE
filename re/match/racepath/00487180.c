// FLAGS: /O2 /GS /Ob1
/* RACE-TICK-SRC-00487280 0x00487180 (247 B): the callback 0x00487280 hands to 0x00538c80 (push 0x487180 at
   0x00487570). Hand source from the decomp and the listing 0x00487180..0x00487276 (re/tools/match/odis.py); it replaces
   the g2s near miss re/match/tlr/00487180.c (11.7%). Literals: 0.02 (0x005ce18c); 2.0 is read through 0x005cf47c
   (fmul dword [0x5cf47c] at 0x0048722e; the literal 2.0f compiles to fadd st0,st0 under the DDK compiler).
   96.2%, 12 B differ: the comma rvalues on line->end place the end.z load (0x0048719d); left: one fxch/fmul pair
   one slot later (0x004871b3) and the store data->f00 = sector after the push (0x00487251); match_permute.py 488
   compiles, no gain. */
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
typedef struct { float x, y, z; } RwV3d;
typedef struct { RwV3d right; unsigned int flags; RwV3d up; unsigned int pad1; RwV3d at; unsigned int pad2;
  RwV3d pos; unsigned int pad3; } RwMatrix;
typedef struct { RwV3d sup; RwV3d inf; } RwBBox;
/* 0x28 B: param 5 of 0x00487280 and the record the callback 0x00487180 copies (rep movsd, 10 dwords) */
typedef struct { RwV3d a; RwV3d b; int f18; RwV3d *v[3]; } Rec28;
/* 0x1c B: two RwV3d and a dword (set to 1 at 0x00487373) */
typedef struct { RwV3d start; RwV3d end; int type; } Line1c;
/* 0x50 B: the record handed to 0x00538c80 (frame -0xa8) */
typedef struct { int f00; int f04; RwV3d a; RwV3d b; int found; Rec28 rec; float f4c; } Hit50;
MGLOBAL(float, DAT_005cf47c, 0x005cf47c);
int FUN_004e55d0(int sector);

// MATCH: 0x00487180 _FUN_00487180
int FUN_00487180(Line1c *line, int sector, Rec28 *tri, float t, Hit50 *data)
{
  RwV3d r;
  RwV3d n;

  r.x = (0, line->end.x) - line->start.x;
  r.y = (0, line->end.y) - line->start.y;
  r.z = (0, line->end.z) - line->start.z;
  r.x = r.x * t;
  r.y = r.y * t;
  r.z = r.z * t;
  data->b.x = r.x + line->start.x;
  data->b.y = r.y + line->start.y;
  data->b.z = r.z + line->start.z;
  data->a = tri->a;
  n.x = tri->a.x * 0.02f;
  n.y = tri->a.y * 0.02f;
  n.z = tri->a.z * 0.02f;
  data->found = 1;
  data->b.x = n.x + data->b.x;
  data->b.y = n.y + data->b.y;
  data->b.z = n.z + data->b.z;
  data->f4c = DAT_005cf47c * t;
  data->rec = *tri;
  data->f00 = sector;
  data->f04 = *(int *)(*(int *)(FUN_004e55d0(sector) + 0x10) +
      (*(unsigned short *)(*(int *)(sector + 4) + tri->f18 * 8 + 6) + *(unsigned short *)(sector + 0x80)) * 4);
  return 0;
}
