MATCHED: 0x0055B080 (1047 B) is BYTE-IDENTICAL under the DDK (/O2 /Ob1 /G5) with relocheck OK (checked 8, unchecked 0), and it is
bound in the bulk profile (PortTop_Bound_0055b080, replacing the named stop PortTop_BulkStop_0055b080 that 0x0055b030 called).
No arm ran in this row (source + binding inputs only), so it makes no load, tick or compare claim: the stack worker's next arm
measures where the stop moves.

state: (2026-12-03) done; sections 3-3a list what is committed on orch/RACE-TICK-SRC-0055B080 (D:\MashedWT\RACE-TICK-SRC-0055B080, locked,
branched from orch/RACE-TICK-SRC-0057C3A0 @ a7f632144).

# RESULT RACE-TICK-SRC-0055B080 (run 63, worker)

Worker claude-opus-5-5 medium on claude3 (CLAUDE_CONFIG_DIR C:\Users\maria\.claude-account3). Row kind: match + bulk binding inputs.
Claimed 19:45, source BYTE-IDENTICAL at 19:49 (local).

## 1. What 0x0055B080 is (disassembly of MASHED.exe.unpatched, 0x0055b080..0x0055b496, `ret` at 0x0055b496)

- cdecl, 4 args: body (arg1, ebx), world (arg2), descriptor (arg3, may be 0), 64-byte matrix (arg4, may be 0). Returns arg1 (0x0055b485).
- Stores arg2 at body+0 (0x0055b0a1). A 12-byte zero local (esp+0xc..0x17, stores at 0x0055b092 / 0x0055b0a3 / 0x0055b0ab) is the
  source of every zero-vector copy (edi / ebp / esi).
- With a descriptor (0x0055b0b9..0x0055b199): flags dword desc+0x48 -> world->arr(+0x10)->(+0x18)[idx]; desc+0x10 -> (+0x20)[idx*0x30+0xc]
  and 1.0f / sqrt of it -> (+0x28)[idx*0x30+0xc] (fsqrt 0x0055b0e0, fdivr [0x005cc320] 0x0055b0f3); if (desc+0x48 & 2) == 0 the same
  for desc+0x30 at +0x2c (0x0055b103..0x0055b134), else call 0x0055b4a0(body, desc+0x14) (0x0055b13f); desc+0x34 / +0x38 -> body+0x14 /
  +0x18 through fld/fstp (0x0055b147..0x0055b155); desc+0x3c..+0x44 -> (+0x50)[idx*0x10]; desc+4..+0xc -> body+8..+0x10.
- Without one (0x0055b19e..0x0055b248): sqrt of the double at 0x005cd0c8 (1.0), 1.0f / it (fdivr [0x005cc320] 0x0055b1e9) to both
  inverse slots, 0x3f800000 to both mass slots, flags 0, body+0x14 / +0x18 = 0x3c23d70a (0.01f), zero vector to (+0x50)[idx] and body+8.
- With a matrix: 16-dword copy (rep movsd 0x0055b269) into (+0x00)[idx*0x40], then call 0x00546b10(&(+0x10)[idx*0x10], that matrix)
  (0x0055b284). Without: identity entries 1.0 / 0.0 into (+0x00)[idx*0x40], `or [m+0xc], 0x20003` (0x0055b399), (+0x10)[idx] = {0,0,0,1}.
- Then call 0x004c51a0(matrix, body+8, 1) (0x0055b406); body+0x1c = 0.001f ([0x005cc558]) / (+0x20)[idx*0x30+0xc] (fdivr 0x0055b426);
  zero vectors into (+0x30)[idx*0x20] +0 / +0x10 and (+0x08)[idx*0x20] +0 / +0x10.
- Constants read as data: 0x005cc320 = 1.0f, 0x005cc558 = 0.001f (float32 0.0010000000474974513), 0x005cd0c8 = 1.0 (float64).

## 2. Source and checks

| check | result |
|---|---|
| match.py re/match/racetick/0055b080.c --bytes | 100.0% (regs 100.0%, ops 100.0%), 337/337 ins, 1047 B whole symbol, 0 differing unmasked bytes: BYTE-IDENTICAL |
| relocheck.py | OK checked=8 unchecked=0 |
| c4_reclass.py batch --tsv re/promotions/RACE-TICK-SRC-0055B080.tsv (dry run) | 1 pass, 0 refused (C3 -> C4 route match) |

Toolchain ddk (XP DDK cl 13.00.9176 / c2 13.00.9178), /O2 /Ob1 /G5 (the band's flags; rw9044 gave the same score on the first form).
From the raw g2s source re/match/rwl05/0055b080.c (14.5%, CXXFAIL) to 100%:

| step | score |
|---|---|
| typed structs (body, world arrays, descriptor), externs typed float / double | 72.7%, 337/337 ins |
| float local for the mass loaded once (fld/fst then fsqrt) | 86.9% |
| float literals 1.0f / 0.001f in place of the 0x005cc320 / 0x005cc558 externs, `1.0f / (float)sqrt(x)`, sqrt(1.0) | 87.2% |
| `__inline` float setter for the desc+0x34 / +0x38 copies (gives fld/fstp; float locals and `(float)(double)` did not) | 99.1%, 24 B |
| named local for the 0.001f / mass divisor (fdivr order; the comma rvalue `(0, x)` gave the same 100%) | 100% |

`/Op` lowered the score (36.1%), so it is not the unit's flag.

## 3. Bulk binding inputs

- re/promotions/RACE-TICK-SRC-0055B080.tsv (route match). The binder takes a pending match promotion's evidence path as the body source.
- re/tools/bind/state/bulk/roots.txt: one commented block with 0055b080 (the bulk profile binds only listed roots: before it the plan
  printed "0055b080 stop outside the bulk cp1 list (RVA ownership: bind only the listed rvas)").
- Regenerated with the binder: `write --profile bulk` (bind 254 -> 255, reuse 559 -> 560; new Match/PortTop_0055b080.cpp;
  PortTop_0055b030.cpp now calls PortTop_Bound_0055b080; PortTop_BulkStops.cpp swaps the 0055b080 stop for a 0055b4a0 stop),
  `sync --profile bulk` (rsp +1), `bindings --profile bulk` (BINDINGS.tsv updated 2 added 1), `refs --profile raceload`
  (PortTop_BulkRefs.cpp +1 anchor). Wrapper callees: 0x004c51a0 -> RwCore_004c51a0, 0x00546b10 -> PortTop_Bound_00546b10 (existing
  exe bodies), 0x0055b4a0 -> PortTop_BulkStop_0055b4a0 (named stop).
- rva-lint (scripts/lint_rva_bodies.py): 836 findings, all allowlisted, NEW 0.

- `bindings --profile bulk` also turned the 0x00546b10 row from `missing PortTop_RFStop_00546b10` (PORT-TOP-06) into
  `matched PortTop_Bound_00546b10` (existing exe body Match/PortTop_00546b10.cpp, now a reused callee of 0x0055b080). Kept: the
  selftest's "BINDINGS.tsv from the bulk plan" check requires it (IDENTICAL, updated 0 added 0).
- `moved --profile bulk` (BIND-MOVED-TSV-AUTO): 3 rows + totals in state/bulk/moved.tsv, all caused by this bind: 0055b080 - -> bind,
  00546b10 - -> reuse, 0055b4a0 - -> stop. Before it, selftest --applied failed 4 on "bulk listing ... FAIL 4 unnamed".

## 3a. Checks after the binding

| check | result |
|---|---|
| porttop_bind.py selftest --applied | PASS (raceload refs 283 caller-less, BulkRefs IDENTICAL; bulk listing 642 moved, all named; BINDINGS from audio and bulk plans IDENTICAL) |
| scripts/lint_rva_bodies.py | 836 findings, all allowlisted, NEW 0 |
| VS2022 build (mashedmod\build.bat, MASHED_NO_DEPLOY=1) | Build OK, 0 `error C` / `error LNK`, PortTop_0055b080.cpp compiled (incremental tree, not evidence) |
| object build (MASHED_DDKOBJ=1, MASHED_VC7DDK = main checkout's tools\vc7ddk) | link rc 0; ddkobj IDENTICAL 2795/2974, DIFFERENT 127 (same list as orch/RACE-TICK-SRC-0057C3A0 a7f632144: 2794/2973, 127), not-in-map 52, refusals 20 (14 / 2 / 4, unchanged); _PortTop_Bound_0055b080 (1056 B) IDENTICAL in BYTECHECK.tsv |

mashed_lock showed HELD by ORACLE-ALLOWED-SET-62 (not PRIORITY-HOLD / SOLO) when the build started; build.bat waits on those itself.
No game arm ran (rule 45: a scored arm or stop report needs a clean build of the merged stack). No Frida harness, no frida folders.

## 4. Next wall

- 0x0055b4a0: called at 0x0055b13f only when (desc+0x48 & 2) != 0, so the race path reaches it only for a descriptor with that bit.
  Exe symbol now the bulk named stop PortTop_BulkStop_0055b4a0 (BINDINGS.tsv: missing). Source re/match/rwl05/0055b4a0.c is 50.8%
  (match_ledger, 362 B, BAD); hooks.csv C3. Not worked in this row.
- The other callees already have exe bodies: 0x004c51a0 (RwCore_004c51a0), 0x00546b10 (PortTop_Bound_00546b10).
