// FLAGS: /O2 /Ob1 /G5
/* RO-AUDIOINIT-45D460-REACH-8 0x005ba7f0 (body 0x005ba7f0..0x005baa3e, 0x24f bytes): rewritten from the listing; replaces the
   MATCH-S27 raw g2s body (18.9%), which read the flag dword at +0x48 through a float pointer and converted its VALUE for the
   bit tests ((uint)pfVar1[0x12] & 0x20), stored float VALUES into the dword slots of the loop (puVar3[-0x20] = -*pfVar1),
   and called the COM methods through code(), which promotes the float arguments to double and pops the stack after a
   __stdcall callee. Not byte-matched (see PROVISIONAL.tsv). Mechanical description, every line cited to the listing:
   - 0x005ba7f7..0x005ba802: FUN_005aab70(p, 1), cdecl (add esp,8).
   - 0x005ba7ff / 0x005ba807: q = [p+0x3c]; if q != 0: s = [q+0x20] (ESI, 0x005ba80d), o = [p+0x8c] (EBP, 0x005ba810).
     * 0x005ba819..0x005ba827: if ([s+0x48] & 0x7f) && (byte [p+0x78] & 0x40): [s+0x48] &= 0xffffff80 (and al,0x80).
     * 0x005ba82a..0x005ba842: bit 0x20: o->vtbl[+0x30](o, [s+0x40] as float, 0); [s+0x48] &= ~0x20.
     * 0x005ba845..0x005ba85c: bit 0x40: o->vtbl[+0x2c](o, [s+0x44], 0); &= ~0x40.
     * 0x005ba85f..0x005ba877: bit 0x10: o->vtbl[+0x3c](o, [s+0x3c], 0); &= ~0x10.
     * 0x005ba87a..0x005ba8d3: bits 0xc: for e = [p+0x94]; e != p+0x94; e = [e]: [e-0x80] = -[s+0] (fld/fchs/fstp),
       [e-0x7c] = [s+4], [e-0x78] = [s+8] (dword moves), [e-0xf8] |= 4 (stored at 0x005ba8ac), [e-0x74] = -[s+0xc],
       [e-0x70] = [s+0x10], [e-0x6c] = [s+0x14], [e-0xf8] = the same value again (0x005ba8c9).
     * 0x005ba8d5..0x005ba912: bits 0xc: [p+0x8c] re-read (0x005ba8ea), vtbl[+0x34](o, -[s+0x24], [s+0x28], [s+0x2c],
       -[s+0x18], [s+0x1c], [s+0x20], 0); [s+0x48] &= ~0xc (and al,0xf3).
     * 0x005ba915..0x005ba939: bit 1: o->vtbl[+0x38](o, -[s+0], [s+4], [s+8], 0); &= ~1.
     * 0x005ba93c..0x005ba961: bit 2: o->vtbl[+0x40](o, -[s+0xc], [s+0x10], [s+0x14], 0); &= ~2.
     COM calls: no add esp after any of them (__stdcall).
   - 0x005ba964..0x005ba995: if [p+0x30] == 0 && !([p+0x78] & 0x400): if word [p+0x36] == 0: d = [p+0x7c],
     d->vtbl[+0x18](d, GetForegroundWindow() (IAT 0x005cc230), 2); word [p+0x36] = 0x1e. Then word [p+0x36] -= 1.
   - 0x005ba999..0x005ba9e3: if (signed char)[p+0x78] < 0 (test al,al / jns) && (byte [p+0x78] & 0xf): if (byte & 7):
     FUN_005baa60(p+0x80, dword [p+0x78], p+0x44) (cdecl, add esp,0xc); else if (byte & 8): FUN_005bc750(p+0xa8, p+0x44)
     (cdecl, add esp,8). Then [p+0x78] &= ~0x80.
   - 0x005ba9e6..0x005baa36: if [p+0x78] & 0x100: k = [p+0x74]; table 0x005baa40: 1->4, 2->2, 3->1, 4->5, 5->6, 6->7,
     else 4 (ja 0x005baa21); d = [p+0x7c]; d->vtbl[+0x24](d, k); [p+0x78] &= ~0x100 (and ah,0xfe).
   - 0x005baa39: returns p. */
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
typedef void *HWND_005ba7f0;
typedef long (__stdcall *Vf1_005ba7f0)(void *self, float a, uint b);
typedef long (__stdcall *Vf3_005ba7f0)(void *self, float x, float y, float z, uint b);
typedef long (__stdcall *Vf6_005ba7f0)(void *self, float a, float b, float c, float d, float e, float f, uint g);
typedef long (__stdcall *VfCoop_005ba7f0)(void *self, HWND_005ba7f0 w, uint level);
typedef long (__stdcall *VfU_005ba7f0)(void *self, uint v);
int * FUN_005aab70(int * p0, int p1);
undefined4 FUN_005baa60(int p0, byte p1, uint * p2);
int FUN_005bc750(int **p0, int *p1);
__declspec(dllimport) HWND_005ba7f0 __stdcall GetForegroundWindow(void);
#define VT_005ba7f0(o, off) ((*(void ***)(o))[(off) / 4])
#define U_005ba7f0(b, off) (*(uint *)((char *)(b) + (off)))
#define F_005ba7f0(b, off) (*(float *)((char *)(b) + (off)))
// MATCH: 0x005ba7f0 FUN_005ba7f0
int FUN_005ba7f0(int param_1)
{
  char *p = (char *)param_1;
  char *s;
  void *o;
  char *e;
  uint f;
  uint k;
  void *d;

  FUN_005aab70((int *)param_1, 1);
  if (*(int *)(p + 0x3c) != 0) {
    s = *(char **)(*(char **)(p + 0x3c) + 0x20);
    o = *(void **)(p + 0x8c);
    if ((U_005ba7f0(s, 0x48) & 0x7f) != 0 && (*(byte *)(p + 0x78) & 0x40) != 0) {
      U_005ba7f0(s, 0x48) &= 0xffffff80;
    }
    if ((U_005ba7f0(s, 0x48) & 0x20) != 0) {
      ((Vf1_005ba7f0)VT_005ba7f0(o, 0x30))(o, F_005ba7f0(s, 0x40), 0);
      U_005ba7f0(s, 0x48) &= 0xffffffdf;
    }
    if ((U_005ba7f0(s, 0x48) & 0x40) != 0) {
      ((Vf1_005ba7f0)VT_005ba7f0(o, 0x2c))(o, F_005ba7f0(s, 0x44), 0);
      U_005ba7f0(s, 0x48) &= 0xffffffbf;
    }
    if ((U_005ba7f0(s, 0x48) & 0x10) != 0) {
      ((Vf1_005ba7f0)VT_005ba7f0(o, 0x3c))(o, F_005ba7f0(s, 0x3c), 0);
      U_005ba7f0(s, 0x48) &= 0xffffffef;
    }
    if ((U_005ba7f0(s, 0x48) & 0xc) != 0) {
      for (e = *(char **)(p + 0x94); e != p + 0x94; e = *(char **)e) {
        F_005ba7f0(e, -0x80) = -F_005ba7f0(s, 0);
        U_005ba7f0(e, -0x7c) = U_005ba7f0(s, 4);
        U_005ba7f0(e, -0x78) = U_005ba7f0(s, 8);
        f = U_005ba7f0(e, -0xf8) | 4;
        U_005ba7f0(e, -0xf8) = f;
        F_005ba7f0(e, -0x74) = -F_005ba7f0(s, 0xc);
        U_005ba7f0(e, -0x70) = U_005ba7f0(s, 0x10);
        U_005ba7f0(e, -0x6c) = U_005ba7f0(s, 0x14);
        U_005ba7f0(e, -0xf8) = f;
      }
    }
    if ((U_005ba7f0(s, 0x48) & 0xc) != 0) {
      d = *(void **)(p + 0x8c);
      ((Vf6_005ba7f0)VT_005ba7f0(d, 0x34))(d, -F_005ba7f0(s, 0x24), F_005ba7f0(s, 0x28), F_005ba7f0(s, 0x2c),
                                             -F_005ba7f0(s, 0x18), F_005ba7f0(s, 0x1c), F_005ba7f0(s, 0x20), 0);
      U_005ba7f0(s, 0x48) &= 0xfffffff3;
    }
    if ((U_005ba7f0(s, 0x48) & 1) != 0) {
      ((Vf3_005ba7f0)VT_005ba7f0(o, 0x38))(o, -F_005ba7f0(s, 0), F_005ba7f0(s, 4), F_005ba7f0(s, 8), 0);
      U_005ba7f0(s, 0x48) &= 0xfffffffe;
    }
    if ((U_005ba7f0(s, 0x48) & 2) != 0) {
      ((Vf3_005ba7f0)VT_005ba7f0(o, 0x40))(o, -F_005ba7f0(s, 0xc), F_005ba7f0(s, 0x10), F_005ba7f0(s, 0x14), 0);
      U_005ba7f0(s, 0x48) &= 0xfffffffd;
    }
  }
  if (*(int *)(p + 0x30) == 0 && (U_005ba7f0(p, 0x78) & 0x400) == 0) {
    if (*(short *)(p + 0x36) == 0) {
      d = *(void **)(p + 0x7c);
      ((VfCoop_005ba7f0)VT_005ba7f0(d, 0x18))(d, GetForegroundWindow(), 2);
      *(short *)(p + 0x36) = 0x1e;
    }
    *(short *)(p + 0x36) = (short)(*(short *)(p + 0x36) - 1);
  }
  if (*(signed char *)(p + 0x78) < 0 && (*(byte *)(p + 0x78) & 0xf) != 0) {
    if ((*(byte *)(p + 0x78) & 7) != 0) {
      FUN_005baa60(param_1 + 0x80, (byte)U_005ba7f0(p, 0x78), (uint *)(p + 0x44));
    }
    else if ((*(byte *)(p + 0x78) & 8) != 0) {
      FUN_005bc750((int **)(p + 0xa8), (int *)(p + 0x44));
    }
    U_005ba7f0(p, 0x78) &= 0xffffff7f;
  }
  if ((U_005ba7f0(p, 0x78) & 0x100) != 0) {
    switch (*(int *)(p + 0x74)) {
    case 2: k = 2; break;
    case 3: k = 1; break;
    case 4: k = 5; break;
    case 5: k = 6; break;
    case 6: k = 7; break;
    default: k = 4; break;
    }
    d = *(void **)(p + 0x7c);
    ((VfU_005ba7f0)VT_005ba7f0(d, 0x24))(d, k);
    U_005ba7f0(p, 0x78) &= 0xfffffeff;
  }
  return param_1;
}
