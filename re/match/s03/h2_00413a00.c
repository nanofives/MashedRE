// FLAGS: /O2 /GS /Ob1
// MATCH: 0x00413a00 FUN_00413a00
/* h2 0x00413a00 (64 B). Best: 100% BYTE-IDENTICAL (--bytes), 3rd try. Start (g2s) 62.5%.
   Ghidra lost both register args of the call to FUN_004128f0: the caller's stack param (ctx, [esp+4]) goes
   in EAX and &DAT_0089bea0[i] (0x2c stride) in EDI, the 1.6f (0x3fcccccd) on the stack, caller pops 4.
   FUN_004128f0 (1015 B, not matched here) is a `static` callee with its own register convention.
   The static FUN_004128f0 below is a STAND-IN callee (not the original body): its only job is to get that
   convention (ctx used only before its first call -> EAX, entry live across calls and another pointer
   live in ESI -> EDI). A first stand-in where ctx stayed live gave ctx=EDI / entry=ESI (50%).
   Port note: when #included, the real FUN_004128f0 port must be static in the same TU, defined first.
   Class: none (exact for 0x00413a00). */
typedef struct { int d[11]; } Ent2c;
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0089bea0 (*(Ent2c (*)[1])0x0089bea0u)
#else
extern Ent2c DAT_0089bea0[];
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063bc58 (*(int *)0x0063bc58u)
#else
extern int DAT_0063bc58;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_008a94a0 (*(int *)0x008a94a0u)
#else
extern int DAT_008a94a0;
#endif
#ifndef MATCH_PORT
void Ext_004128f0(float *v, Ent2c *e, int n, char *p);
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_00828320 (*(char (*)[1])0x00828320u)
#else
extern char DAT_00828320[];
#endif
#ifndef MATCH_PORT
/* stand-in callee (not matched): FUN_004128f0 is 1015 B; this static stand-in only reproduces its
   register convention (ctx in EAX, entry in EDI kept across calls, float on the stack). */
static void FUN_004128f0(char *ctx, Ent2c *e, float k)
{
  float v[4];
  char *t;

  e->d[4] = 1;
  t = DAT_00828320 + DAT_008a94a0 * 0x70;
  v[0] = *(float *)(ctx + 0x80);
  v[1] = *(float *)(ctx + 0x84);
  Ext_004128f0(v, e, 1, ctx + 0x20);
  *(float *)(t + 4) = *(float *)&e->d[3] * k;
  Ext_004128f0(v, e, 2, t);
}
#else
/* BIND-C-EMIT-MGLOBAL (run 61): the port never runs the stand-in above. It calls the real 0x004128f0
   (0x00413a27 call 0x4128f0, MASHED.exe.unpatched), which the wrapper binds by name (a named stop while
   0x004128f0 has no matched body). The DDK never defines MATCH_PORT, so its object is unchanged. */
void FUN_004128f0(char *ctx, Ent2c *e, float k);
#endif

void FUN_00413a00(char *ctx)
{
  int i;

  DAT_008a94a0 = 0;
  for (i = 0; i < DAT_0063bc58; i++) {
    FUN_004128f0(ctx, &DAT_0089bea0[i], 1.6f);
  }
}
