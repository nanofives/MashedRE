# RESULT RACE-TICK-SRC-00544BF0 (run 62, claude3, Opus 5.5 medium, 2026-12-03)

**0x00544bf0: BYTE-IDENTICAL under rw9044 /O2 /Ob1 /G5 (291 B), relocheck OK (9 checked, 0 unchecked). Promotion
re/promotions/RACE-TICK-SRC-00544BF0.tsv (route match), c4_reclass.py batch dry run: PASS, C2 -> C4.**

Branch orch/RACE-TICK-SRC-00544BF0 from orch/integration 0e97bd3dd, worktree D:\MashedWT\RACE-TICK-SRC-00544BF0; match.py /
relocheck with MASHED_MATCH_MAIN = the main checkout (read-only). Git Bash needs MSYS_NO_PATHCONV=1 for `--flags`.

## Extent

pc_funcs.csv 0x00544bf0..0x00544d12, 291 B; the listing ends with `ret` at 0x00544d12 followed by nop padding (0x00544d13..),
and the matched symbol is 291 B: no short-body issue.

## Source

re/match/rwl04/00544bf0.c, rebuilt from 0x00544ad0's matched source (orch/RACE-TICK-SRC-544A70-544AD0-420290 @ e091a5b90, not in
this base: the header, the RpMorph structs and the INTERP_DIRTY macro are copied into this file). The atomic plugin data's +4 word
is the morph time (float). Shape that matches:
- the geometry test first, the error block (pluginID 0x105, FUN_004d7ff0(1), FUN_004d8480) after the main block;
- `if (data->geometry != geometry || !data->currentInterpolator)` -> currentInterpolator = the geometry plugin's interpolators
  (one expression, no geomData local), then data->geometry = geometry (that store order);
- the set blocks inside `if (data->currentInterpolator) { ... }` with a single `return atomic` (an early `return atomic` in the reset
  path gave 81.1%: it duplicated the epilogue and moved `push edi`);
- position = data->time (not the parameter), the time / recipTime block through a local (as in 0x00544ad0).

Steps: 0x00544ad0 shape 68.8% -> no geomData local 69.4% -> store order 81.1% -> guard + single return 100.0%.

## Checks

| check | result |
|---|---|
| match.py --bytes | 100.0%, 291 B, 0 differing unmasked bytes, BYTE-IDENTICAL |
| relocheck.py | OK (9 / 0) |
| c4_reclass.py batch --tsv (dry run) | 1 pass, 0 refused |
| PROVISIONAL / ADMITTED rows for 0x00544bf0 | none |
| exe TUs including the source | none (the binding for 0x0048ae00 is the stack's step) |
| frida | not used |

The RW API name (RpMorphAtomicSetTime) is [UNCERTAIN]: no symbol in the image; the C4 claim rests on the bytes.
