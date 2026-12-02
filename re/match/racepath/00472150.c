// FLAGS: /O2 /GS /Ob1
/* RACE-TICK-SRC-NOROW-A 0x00472150 (run 60): hand source from the original disassembly (95 B, 0x00472150..0x004721af).
   The callback 0x004721b0 passes to 0x004e89a0 (push 0x00472150 at 0x004721c8).
   Mechanical: f = (d[0] - d[2]) / (d[1] - d[2]) * [0x005cd04c] (0x437f0000 = 255.0f); f above [0x005cd04c] -> 255.0f,
   else f below [0x005d757c] (0.0f) -> 0.0f (fcom / test ah,0x41 / test ah,5 at 0x0047216c..0x0047218e); byte [m+7] =
   0xff - (char)__ftol(f) (0x004a2c48); dword [m+4] = dword [m+4]; returns m. Levers: the m+4 pointer taken first (esi at
   0x0047215a), the alpha written through it and the 4-byte struct copied back from it (0x004721a5..0x004721a8). */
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
typedef struct { unsigned char r, g, b, a; } Rgba_00472150;
MGLOBAL(float, DAT_005cd04c, 0x005cd04c);
MGLOBAL(float, DAT_005d757c, 0x005d757c);

// MATCH: 0x00472150 FUN_00472150
int FUN_00472150(int m, float *d)
{
  float f;
  Rgba_00472150 *col;

  col = (Rgba_00472150 *)(m + 4);
  f = (d[0] - d[2]) / (d[1] - d[2]) * DAT_005cd04c;
  if (f > DAT_005cd04c)
    f = DAT_005cd04c;
  else if (f < DAT_005d757c)
    f = DAT_005d757c;
  col->a = (unsigned char)(0xff - (unsigned char)(int)f);
  *(Rgba_00472150 *)(m + 4) = *col;
  return m;
}
