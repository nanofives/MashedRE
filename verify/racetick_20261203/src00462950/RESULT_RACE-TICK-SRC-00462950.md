MATCHED: 0x00462950 is BYTE-IDENTICAL under the DDK (/O2 /GS /Ob1) with relocheck OK (checked 91, unchecked 2: the CRT GS cookie
symbols @__security_check_cookie@4 / ___security_cookie). Its PROVISIONAL.tsv row is dropped (prov_drop.py), so the object build
will link its DDK object (ddkobj.py keeps only PROVISIONAL bodies on their VS2022 copy, ddkobj.py:616 / :894). No arm ran in this
row: whether 0x0060cce8 now reads 0 is the STACK worker's arm (L0, 2026-12-03).

state: (2026-12-03) done; committed on orch/RACE-TICK-SRC-00462950 (D:\MashedWT\RO-SIMRET-NAME16-RESIDUE, locked, from
orch/RO-SIMRET-NAME16-RESIDUE @ 08d1f43a2, itself from ad5dff2b7).

# RESULT RACE-TICK-SRC-00462950 (run 63, worker)

Worker claude-opus-5-5 medium on claude3. Claimed 20:26 local, byte match 20:31. Follows RO-SIMRET-NAME16-RESIDUE fix (3)
(verify/racetick_20261203/name16/RESULT_RO-SIMRET-NAME16-RESIDUE.md).

## 1. The change

re/match/s10/00462950.c: `DAT_00690478` becomes a file-static on the C side (`#ifndef __cplusplus`), like `DAT_0068fc80` /
`DAT_0068fc84` already were; the C++ (MATCH_PORT) side keeps the MGLOBAL reference to 0x00690478, so the exe body is unchanged in
meaning. That makes c2 reload DAT_00690478 into esi before the count-down sum loop (original 0x00462b7c onward: `mov esi,[0x690478];
mov eax,[0x88e670]`) and keep DAT_0088e670 in eax into the third loop, which was the whole 163-byte residue (from +0x251).

| check | result |
|---|---|
| match.py re/match/s10/00462950.c --bytes | 1137 B whole symbol, 0 differing unmasked bytes: BYTE-IDENTICAL (instruction score 98.2%, 340/334: the Ghidra body size window) |
| relocheck.py | OK checked=91 unchecked=2 (GS cookie CRT symbols) |
| before | 88.8%, 1138 B, 163 differing bytes from +0x251, relocheck BAD (shift) |

Other static sets tried (mk2950 sweep): DAT_0088e670 static 90.9% (185 B), DAT_00690478 + DAT_0088e670 88.5%, DAT_0088e674 or
DAT_0068f62c static 88.8% (no change).

## 2. Bookkeeping

- re/match/PROVISIONAL.tsv: row 0x00462950 removed by `py -3.12 re/tools/match/prov_drop.py --only 0x00462950 --apply` (DROP: ddk,
  0 differing bytes, relocheck OK, included by mashedmod/src/mashed_re/Match/PortTop_00462950.cpp:24). Evidence table
  verify/racetick_20261203/src00462950/prov_drop_00462950.tsv. Duplicate keys: `cut -f1 re/match/PROVISIONAL.tsv | sort | uniq -d`
  prints nothing.
- re/promotions/RACE-TICK-SRC-00462950.tsv: route match (hooks.csv row is C2; the train applies C2 -> C4).
- Checks after: section 3.

## 3. Checks after the bookkeeping

| check | result |
|---|---|
| c4_reclass.py batch --tsv re/promotions/RACE-TICK-SRC-00462950.tsv (dry run) | 1 pass, 0 refused (C2 -> C4 route match) |
| PROVISIONAL.tsv duplicate keys (`git show HEAD:re/match/PROVISIONAL.tsv \| cut -f1 \| sort \| uniq -d`) | none |
| scripts/lint_rva_bodies.py | NEW 0 (834 known, all allowlisted) |
| porttop_bind.py selftest --applied | before regen: FAIL 2 (raceload plan DIFFERENT, wrappers DIFFERENT 1); after `write --profile raceload`: PASS |
| VS2022 build (MASHED_NO_DEPLOY=1) | Build OK, 0 `error C` / `error LNK` (fresh worktree, not a scored-arm build) |
| object build (MASHED_DDKOBJ=1, MASHED_VC7DDK = the main checkout's tools\vc7ddk) | link rc 0; ddkobj IDENTICAL 2792/2971, DIFFERENT 127, not-in-map 52, refusals 20 (14 / 2 / 4); `_PortTop_Bound_00462950` 1152 B IDENTICAL with 46 exact absolute data refs (the C-side statics DAT_0068fc80 / fc84 / 00690478 go to their addresses, ddkobj.py:686 DDKOBJ-STATIC-GLOBALS); link_ddk.rsp:4739 links `ddk_s10_00462950_PortTop_00462950.obj` |

Binder regen: `porttop_bind.py write --profile raceload` changed 1 file, Match/PortTop_00462950.cpp (header comment: provisional ->
"match.py BYTE-IDENTICAL, hooks.csv C4 c4=match"), plus state/raceload/plan.json. `bindings --profile raceload` rewrote 120 rows and
added 27 owned by other profiles (BIND-BINDINGS-OTHER-DRIFT, rule 14): reverted. Its 0x00462950 row came out byte-identical to the
current one (still worded "L-126 provisional"), so BINDINGS.tsv is unchanged here; the STACK fold regenerates it.

The ddkobj numbers are for this branch (ad5dff2b7 + this row), not the stack b3c397cc6, and no ddkobj baseline of ad5dff2b7 was
built here. The one unit this row changes is IDENTICAL.

## 4. Not done

- No arm: the 0x0060cce8 check is the STACK worker's RFWAD arm; the original-side write watch is L0's (L0, 2026-12-03).
- No Frida, no frida folders.
