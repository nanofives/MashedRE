not met (row scope): 0x00544a70 and 0x00544ad0 are byte-identical with relocheck OK (C4 by match, promotion TSV shipped); 0x00420290 is still open.

# RESULT RACE-TICK-SRC-544A70-544AD0-420290 (run 62, 2026-12-03)

Row kind: match + race-path source row. Branch `orch/RACE-TICK-SRC-544A70-544AD0-420290` off `orch/integration` f4cd2d7c6,
worktree `D:\MashedWT\RACE-TICK-SRC-544A70-544AD0-420290`. match.py / relocheck run from D: with
`MASHED_MATCH_MAIN=C:\Users\maria\Desktop\Proyectos\Mashed` (tools\vc7ddk and tools\vc6pp there, read-only use).
This row does not bind: the stack worker binds (L0 brief).

## Part 1: 0x00544a70 and 0x00544ad0 (callees of boot init 0x0048ae00)

| rva | source | toolchain / flags | before | after | --bytes | relocheck |
|---|---|---|---|---|---|---|
| 0x00544a70 | re/match/rwl04/00544a70.c | rw9044, /O2 /Ob1 /G5 | 58.1% (ddk) | 100.0% (31/31 ins) | 96 B whole symbol, 0 differing unmasked bytes, BYTE-IDENTICAL | OK checked=2 unchecked=0 |
| 0x00544ad0 | re/match/rwl04/00544ad0.c | rw9044, /O2 /Ob1 /G5 | 46.0% (ddk) | 100.0% (100/100 ins) | 281 B whole symbol, 0 differing unmasked bytes, BYTE-IDENTICAL | OK checked=9 unchecked=0 |

Extent check (the 0x00404320 short-body trap): `re/console/pc_funcs.csv:4910` gives 0x00544ad0..0x00544be8 = 281 B, and
the next function starts at 0x00544bf0 (`pc_funcs.csv:4911`). 0x00544a70 + 96 B = 0x00544ad0, the next function's start.
Both compares are whole-symbol `--bytes` compares of that full length, not a Ghidra-body prefix.

Toolchain: both bodies are RenderWare plugin code, so they take `// TOOLCHAIN rw9044` (L-131 / L-133 (1),
`re/CONFIDENCE.md` match route). The old sources scored the same under rw9044 as under ddk (58.1% / 46.0%); the gain
came from rewriting them in RenderWare's own shape:

- What the bodies are (identity evidence, by bytes and constants): 0x00544ad0's failure path builds an RwError with
  pluginID 0x105 (`mov dword ptr [esp+8], 0x105` at 0x00544bc6) = rwID_MORPHPLUGIN; the 0x14-byte records
  {int flags, short, short, float, float, next} match `RpMorphInterpolator` in
  `re/prior_art/renderware/gta-reversed-modern/source/game_sa/RenderWare/rw/rpmorph.h`; the four blocks of 0x00544ad0 are
  the `RpInterpolatorSet{StartMorphTarget,EndMorphTarget,Value,Scale}Macro` expansions of `rpworld.h:1714-1760` on the
  atomic's RpInterpolator at +0x4c (flags |= 3, test 4, call FUN_004c0e50 on the parent at +0x4).
  DAT_007dc66c / DAT_007dc670 are read as the atomic / geometry plugin offsets. The RW API names
  (RpMorphGeometrySetInterpolator / RpMorphAtomicSetCurrentInterpolator) are [UNCERTAIN]: the image has no symbols; the
  C4 claim rests on the bytes and relocheck, not on the names. Test: none needed for C4; a name would come from an RW
  3.x SDK symbol file if one is ever vendored.
- 0x00544a70: `&morphData->interpolators[interpNum]` as a struct array index (gives `lea ecx,[esi+esi*4]` +
  `[edi+ecx*4]`), returns the geometry pointer (eax = arg0 survives to both `ret`s).
- 0x00544ad0: the Scale block needs the time in a local (`float t = ...->time; time = t; recipTime = 1.0f / t;`): that
  gives the original's `fst [esi+0x54]` / `fld 1.0` / `fdiv st(1)` and the flags store before it. Taking recipTime from
  `(&atomic->interpolator)->time` scored 98.0%, the plain rpworld.h form 89.0%.

Libid route: no RenderWare library object or SDK source is vendored (searched `re/prior_art`, `tools`, TD5RE / SimGolf /
Simcity for rpmorph*: none), so libid is not available; the match route is used.

C++ check: both sources compile as C++ under VS2022 (`cl /TP /O2 /W3`, MATCH_PREAMBLE C++ branch), no diagnostics, so the
binder can include them. Type names carry a per-file suffix (`MorphInterp544`, `MorphInterpD0`, ...) to stay clear of RW
header types in a port TU.

Promotion: `re/promotions/RACE-TICK-SRC-544A70-544AD0-420290.tsv` (2 rows, route match). Dry run
`py -3.12 re/tools/c4_reclass.py batch --tsv re/promotions/RACE-TICK-SRC-544A70-544AD0-420290.tsv`:
`[1/2] 0x00544a70 match PASS byte-identical 96 B, relocheck OK (2/0)`, `[2/2] 0x00544ad0 match PASS byte-identical 281 B,
relocheck OK (9/0)`, `batch: 2 pass, 0 refused, 0 skipped`. No `--apply` (the merge train applies it).

Counts this part: byte-matched (`c4=match`) 2, libid 0, replay-C4 0.

Other checks: `prov_drop.py` dry run lists no row for either RVA (neither was in PROVISIONAL.tsv or ADMITTED.tsv).
UNCERTAIN_REGISTER.md grep for 544a70 / 544ad0: no hit; 0x0048ae00 hit at line 94 (BIND-GATES-ALLKNOBS boot crash
cause, settled by BIND-0048AE00-CALLEES), not about these two bodies.
No build, no ddkobj check, no game arm in this part (match-only work; the stack worker binds and builds). Frida: not run.

Rule 20 note for L0: this TSV makes 0x00544a70 / 0x00544ad0 bindable, so it should merge under the stack's binder row
(it replaces `PortTop_BulkStop_00544a70` / `_00544ad0`, `mashedmod/src/mashed_re/Match/PortTop_BulkStops.cpp:705-712`,
named in `PortTop_00420420.cpp:37-38`), not alone.

## Part 2: 0x00420290

Open (next).
