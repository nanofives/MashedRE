// FLAGS: /O2 /Ob1 /G5
/* RACE-LOAD-WALLS-PHYS-CRT 2026-12-01: Lua 4.0 lparser.c code_string (lparser.c:134, vendored mashedmod/deps/lua-4.0),
   static. Callees: 0x004bcfe0 string_constant (the next function, lparser.c:120), 0x004bf0f0 luaK_kstr (lcode.c:97).
   LexState.fs at +0x28 (llex.h:50-54; Token is 16 B, 8-aligned by the double in SemInfo). The libid pass paired this
   address with new_localvarstr (verify/c4rlibid_20261107/lua.tsv); that pairing is wrong, see the callees. */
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
typedef struct FuncState FuncState;
typedef struct TString TString;
typedef union { double r; TString *ts; } SemInfo;          /* llex.h */
typedef struct Token { int token; SemInfo seminfo; } Token;
typedef struct LexState { int current; Token t; Token lookahead; FuncState *fs; } LexState;   /* fs at +0x28 */
int FUN_004bcfe0(FuncState *fs, TString *s);   /* string_constant */
void FUN_004bf0f0(LexState *ls, int c);        /* luaK_kstr */
// MATCH: 0x004bcfc0 code_string
void code_string(LexState *ls, TString *s)
{
  FUN_004bf0f0(ls, FUN_004bcfe0(ls->fs, s));
}
