// FLAGS: /O2 /Ob1 /G5
/* RACE-LOAD-STOP-0055BBF0 2026-12-01: point transform as sums then pos + sum (66.7 -> 68.3%); the residue is the fmul operand order of the quaternion multiply (fld local vs fld [edi]), unchanged under about 40 more variants (declaration order, pointer locals, RwV3d pointers, float-array access, __forceinline, flags /G6 /G7 /Op /O1 /Ox, ddk and rw9044); variants in D:\MashedWT\RACE-LOAD-STOP-0055BBF0_data. */
/* RACE-LOAD-WALLS-PHYS-CRT 2026-12-01: rewritten from the disassembly (0x0055bbf0..0x0055bd6a). The h1 body below read the vtable pointer at +0x5c as a float (fld + _ftol), which is the replay CRASH in verify/provinsitu_ref1_20261121/VERDICTS.tsv (read 0xc at body+0x1c). */
/* MATCH-RWL05 0x0055bbf0: hand-matched (h1). 15.9% (regs 25.8%, ops 38.6%), 132/126 ins. Raw converter body (quaternion-style rotate + transform through plugin vtable +0xc), same x87 class as 0x0055bae0; not worked. Class (a)/(b). code typedef variadic under C++. */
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
typedef struct { float x, y, z; } V3;
typedef struct { V3 imag; float real; } Quat;
typedef struct { V3 right; int flags; V3 up; int pad1; V3 at; int pad2; V3 pos; int pad3; } Mat;
typedef struct { int h[3]; Quat q; } Frame;
typedef float (*BodyFn)(Mat *b, Frame *f, V3 *v);
void FUN_00546b10(Quat *t, Mat *b);
#define QMUL(result, q1, q2) \
  { (result)->real = (q1)->real * (q2)->real - ((q1)->imag.x * (q2)->imag.x + (q1)->imag.y * (q2)->imag.y + (q1)->imag.z * (q2)->imag.z); \
    (result)->imag.x = (q1)->imag.y * (q2)->imag.z - (q1)->imag.z * (q2)->imag.y; \
    (result)->imag.y = (q1)->imag.z * (q2)->imag.x - (q1)->imag.x * (q2)->imag.z; \
    (result)->imag.z = (q1)->imag.x * (q2)->imag.y - (q1)->imag.y * (q2)->imag.x; \
    (result)->imag.x += (q2)->imag.x * (q1)->real; (result)->imag.y += (q2)->imag.y * (q1)->real; (result)->imag.z += (q2)->imag.z * (q1)->real; \
    (result)->imag.x += (q1)->imag.x * (q2)->real; (result)->imag.y += (q1)->imag.y * (q2)->real; (result)->imag.z += (q1)->imag.z * (q2)->real; }
// MATCH: 0x0055bbf0 FUN_0055bbf0
float FUN_0055bbf0(Mat *b, Frame *f, V3 *out)
{
  V3 v;
  Quat t;
  Quat n;
  float r;
  V3 tmp;

  /* 0x0055bc07: call [[b+0x5c]+0xc](b, f, &v); x87 result kept (0x0055bc10) */
  r = (*(BodyFn *)(*(int *)((char *)b + 0x5c) + 0xc))(b, f, &v);
  /* 0x0055bc14: test byte [[b+0x5c]+0x40], 2 */
  if ((*(unsigned char *)(*(int *)((char *)b + 0x5c) + 0x40) & 2) == 0) {
    FUN_00546b10(&t, b);                                      /* 0x0055bc24 */
    QMUL(&n, &t, &f->q);
    f->q = n;                                                 /* 0x0055bcd5..0x0055bcf3 */
    /* 0x0055bcfa..0x0055bd5e: the three sums first (the z sum spilled to [esp+0x10]), then pos + sum per component */
    tmp.x = v.x * b->right.x + v.y * b->up.x + v.z * b->at.x;
    tmp.y = v.x * b->right.y + v.y * b->up.y + v.z * b->at.y;
    tmp.z = v.x * b->right.z + v.y * b->up.z + v.z * b->at.z;
    out->x = b->pos.x + tmp.x;
    out->y = b->pos.y + tmp.y;
    out->z = b->pos.z + tmp.z;
  }
  return r;
}
