// TOOLCHAIN rw9044
// FLAGS: /O2 /Ob1 /G5
/* RACE-LOAD-WALLS-PHYS-CRT-2 2026-12-01: 100% BYTE-IDENTICAL under // TOOLCHAIN rw9044 (VC6 SP5 cl 12.00.8804 + Processor
   Pack c2 13.00.9044), the recorded compiler of the Lua 4.0 objects (re/CONFIDENCE.md, L-131 / L-133 (1)). Under ddk the
   one residual was the l+10 store at 0x004bb802 scheduled after push ebx (99.6%); source text unchanged. */
/* RACE-LOAD-WALLS-PHYS-CRT 2026-12-01: Lua 4.0 llex.c read_string (llex.c:229, vendored mashedmod/deps/lua-4.0), static,
   body copied verbatim with the llex.c / lzio.h macros. Identity: checkbuffer(L, 10, 0) = luaO_openspace(L, 0x8a)
   at 0x004bb7b1 (10 + EXTRABUFF 128), TK_STRING 0x11b at 0x004bb9a3 / 0x004bb9d6, the 0x004bba88 switch over
   'a'..'v' and '0'..'9', luaS_newlstr(L, Mbuffer+1, l-3) at 0x004bba4a. Callees: 0x004b7d20 luaO_openspace,
   0x004bb160 inclinenumber, 0x004baa70 luaX_error, 0x004b9950 luaS_newlstr. The libid pass paired nothing here
   (verify/c4rlibid_20261107/lua.tsv: not-compared). */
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
typedef unsigned int size_t;
/* <ctype.h> of the DDK CRT (no include path under match.py): the single-threaded isdigit macro.
   __mb_cur_max 0x006169e0, _pctype 0x006169cc, _isctype 0x004b0068 (0x004bb96a..0x004bb989). */
MGLOBAL(int, DAT_006169e0, 0x006169e0);
MGLOBAL(unsigned short *, DAT_006169cc, 0x006169cc);
int FUN_004b0068(int c, int mask);
#define __mb_cur_max DAT_006169e0
#define _pctype DAT_006169cc
#define _isctype FUN_004b0068
#define _DIGIT 0x4
#define isdigit(_c) (__mb_cur_max > 1 ? _isctype(_c,_DIGIT) : _pctype[_c] & _DIGIT)
typedef struct TString TString;
typedef struct FuncState FuncState;
typedef struct zio ZIO;
struct zio { size_t n; const unsigned char *p; int (*filbuf)(ZIO *z); };   /* lzio.h:43 (first three fields) */
typedef struct lua_State { int pad[6]; char *Mbuffer; size_t Mbuffsize; } lua_State;   /* lstate.h:54-55: +0x18 / +0x1c */
typedef union { double r; TString *ts; } SemInfo;
typedef struct Token { int token; SemInfo seminfo; } Token;
typedef struct LexState { int current; Token t; Token lookahead; FuncState *fs; lua_State *L; ZIO *z; } LexState;
#define EOZ (-1)
#define TK_STRING 0x11b
#define zgetc(z) (((z)->n--)>0 ? ((int)*(z)->p++): (z)->filbuf(z))
#define next(LS) (LS->current = zgetc(LS->z))
#define EXTRABUFF 128
#define checkbuffer(L, n, len)	if ((len)+(n) > L->Mbuffsize) \
                                  luaO_openspace(L, (len)+(n)+EXTRABUFF)

#define save(L, c, l) (L->Mbuffer[l++] = (char)c)
#define save_and_next(L, LS, l)  (save(L, LS->current, l), next(LS))
void FUN_004b7d20(lua_State *L, size_t n);                    /* luaO_openspace */
void FUN_004bb160(LexState *LS);                               /* inclinenumber */
void FUN_004baa70(LexState *ls, const char *s, int token);     /* luaX_error */
TString *FUN_004b9950(lua_State *L, const char *str, size_t l);  /* luaS_newlstr */
#define luaO_openspace FUN_004b7d20
#define inclinenumber FUN_004bb160
#define luaX_error FUN_004baa70
#define luaS_newlstr FUN_004b9950
// MATCH: 0x004bb7a0 read_string
void read_string (LexState *LS, int del, SemInfo *seminfo) {
  lua_State *L = LS->L;
  size_t l = 0;
  checkbuffer(L, 10, l);
  save_and_next(L, LS, l);
  while (LS->current != del) {
    checkbuffer(L, 10, l);
    switch (LS->current) {
      case EOZ:  case '\n':
        save(L, '\0', l);
        luaX_error(LS, "unfinished string", TK_STRING);
        break;  /* to avoid warnings */
      case '\\':
        next(LS);  /* do not save the '\' */
        switch (LS->current) {
          case 'a': save(L, '\a', l); next(LS); break;
          case 'b': save(L, '\b', l); next(LS); break;
          case 'f': save(L, '\f', l); next(LS); break;
          case 'n': save(L, '\n', l); next(LS); break;
          case 'r': save(L, '\r', l); next(LS); break;
          case 't': save(L, '\t', l); next(LS); break;
          case 'v': save(L, '\v', l); next(LS); break;
          case '\n': save(L, '\n', l); inclinenumber(LS); break;
          case '0': case '1': case '2': case '3': case '4':
          case '5': case '6': case '7': case '8': case '9': {
            int c = 0;
            int i = 0;
            do {
              c = 10*c + (LS->current-'0');
              next(LS);
            } while (++i<3 && isdigit(LS->current));
            if (c != (unsigned char)c) {
              save(L, '\0', l);
              luaX_error(LS, "escape sequence too large", TK_STRING);
            }
            save(L, c, l);
            break;
          }
          default:  /* handles \\, \", \', and \? */
            save_and_next(L, LS, l);
        }
        break;
      default:
        save_and_next(L, LS, l);
    }
  }
  save_and_next(L, LS, l);  /* skip delimiter */
  save(L, '\0', l);
  seminfo->ts = luaS_newlstr(L, L->Mbuffer+1, l-3);
}
