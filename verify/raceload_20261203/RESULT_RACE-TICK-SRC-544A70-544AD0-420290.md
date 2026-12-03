not met (byte match): 0x00544a70 and 0x00544ad0 are byte-identical with relocheck OK (C4 by match, promotion TSV shipped); 0x00420290 is not byte-identical (88.9%) and is admitted on a static equiv.py EQUIV proof (L-126), not C4.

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

## Part 2: 0x00420290 (stop of the D110 arm RO_RFWAD-g1, callers 0x00420870 and 0x00420420)

Verdict: **no byte match in the time box; admitted by static equiv.py proof** (rule 40: a static equiv.py proof ranks
above a ref1 replay, so admission, not PROVISIONAL). Not C4.

Toolchain: game code, DDK (`/O2 /GS /Ob1`). rw9044 scores the source 50.0%, so it is not the object's compiler.

| check | result |
|---|---|
| source | re/match/s05/00420290.c @ 57b151626 |
| match.py --bytes | 88.9% (regs 88.9%, ops 93.3%), 45/45 ins, 168 B whole symbol (0x00420290..0x00420337, `pc_funcs.csv:530`), 39 differing unmasked bytes (first at +0x5e) |
| relocheck.py | BAD checked=10: the three `__real@` constants at +0x7a / +0x80 / +0x90 are compared at the original's shifted offsets (the block layout moves them). This is the layout residual, not a wrong constant |
| equiv.py (default, tool commit d1a827e7d) | `0x00420290 EQUIV [LAYOUT,VALUE-FLOW]`, mode strict, rules jmp-threading, steps=130 terms=184 |
| equiv_dyn.py --runs 32 | SAME same=32 inc=0 diff=0 (cross-check only, rule 35) |
| equiv_dyn.py --runs 32 --seeded | SAME same=32 inc=0 diff=0 (cross-check only) |
| C++ compile (VS2022 `cl /TP /O2 /W3`) | clean |

What moved: 86.7% -> 88.9%. The fmul [param_2] now comes before `push 0`, as in the original, through the comma rvalue
`((0, FUN_00426df0()) - f)` (lever from memory `ddk-match-levers`). The old source was NOT-PROVEN in equiv.py (x87
instruction 4 differs, `fmul m4[esp+0x18] | fmul m4[esp+0x14]`). The new source is EQUIV.

What is left (the only residual): block layout. The original puts the `f = 100` arm after the `ret` (`jnp 0x0042032e`,
then `fstp st(0)`, `fld [0x005cc568]`, `jmp 0x00420304`), with the `f = 0` arm falling into the shared tail at
0x00420304. Ours puts the `f = 100` arm in front of the tail and has the `f = 0` arm jump. About 90 clamp spellings
tried in this row (the RW-2 / RW-3 rows tried 13 more): nested if/else, else-if in both orders, two separate ifs, all
compare spellings (`100 <= f`, `f >= 100`, `!(f < 100)`, `f > 100`, ...), ternary chains, `__inline` /
`__forceinline` helpers, goto, per-branch tails. One shape reproduces the original layout: a join variable,
`g = !(100 <= f) ? f : 100; if (!(g >= 0)) g = 0;`. cl then threads the 100 arm past the 0 test and moves it after
the `ret`, the way 0x004233e0 and 0x004260e0 got their layout. But cl then compares f from memory (`fcomp [f]`) where
the original keeps f on the x87 stack (`fld f; fld 100; fcomp st(1)`), 82.2%. The same residual is open in
0x0041f770 and 0x0041dca0 (same clamp idiom).

Admission: one line in `re/match/ADMITTED.tsv` (plain EQUIV, caller scan n/a, `port_binding` = binds through
orch/RACE-BIND-62). No PROVISIONAL.tsv row: none existed for 0x00420290, and admission replaces the need for one.
`git show HEAD:re/match/ADMITTED.tsv | cut -f1 | sort | uniq -d` prints nothing. PROVISIONAL.tsv is not touched.

Replay evidence already on file, for the earlier 86.7% source, which computes the same values (the change only
reorders an fmul against a push): `verify/provinsitu_ref1_20261121/VERDICTS.tsv:51`, 0x00420290 calls_run 10880 =
census 10880, `IDENTICAL-FOR-2724` (insitu_1111) and verdict `IDENTICAL-FOR-600`. No new replay was run in this row.

Grep for the three RVAs: `re/orchestrator/UNCERTAIN_REGISTER.md` has no hit for 0x00420290, 0x00544a70 or 0x00544ad0.
The VERDICTS tables have one hit, the line above. `verify/provinsitu_20261111/PROV_VERDICTS.tsv` has no hit.

Not run in Part 2: build, ddkobj check, game arm, Frida. This is match / admission work. The stack worker binds and
builds. Frida folders: none made by this row (no harness run).

## Counts (whole row)

Byte-matched (`c4=match`): 2 (0x00544a70, 0x00544ad0). libid: 0. Replay-C4: 0. Admitted (not C4): 1 (0x00420290).

## Hand-over to the stack worker (orch/RACE-BIND-62)

- 0x00544a70 / 0x00544ad0: sources `re/match/rwl04/00544a70.c` / `00544ad0.c`, `// TOOLCHAIN rw9044`, flags
  `/O2 /Ob1 /G5`. They replace `PortTop_BulkStop_00544a70` / `_00544ad0`
  (`mashedmod/src/mashed_re/Match/PortTop_BulkStops.cpp:705-712`; named in `PortTop_00420420.cpp:37-38`) under boot
  init 0x0048ae00. Promotion TSV `re/promotions/RACE-TICK-SRC-544A70-544AD0-420290.tsv`: under rule 20, merge it under
  the stack's binder row.
- 0x00420290: admitted body `re/match/s05/00420290.c`, DDK `/O2 /GS /Ob1`. It replaces `PortTop_RFStop_00420290`
  (`PortTop_00420420.cpp:9`, `PortTop_00420870.cpp:10`). The object build keeps the ddk unit not byte-identical:
  the stack worker classifies it in its ddkobj check as admitted.
