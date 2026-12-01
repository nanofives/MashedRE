# PREREG FIX-0055F800-CRASH (run 58, race-path row, L-187 (a))

Committed alone, before any knob-path arm of this row.

Change: the race-load stop 0x0055F800 (caller 0x0055f450) gets a body on the knob path only (MASHED_ORIG_TOP +
MASHED_OT_RACELOAD, raceload profile, no new knob, no default change):
- re/match/rwl05/0055f800.c: the raw g2s source stored the first code byte of each callback (MGLOBAL(undefined1, FUN_...))
  into +0x404 / +0xf4 / +0xf8, which is the PROV-INSITU-REF1 fault (read 0x55 at eip 0x55, 2 of 2,
  verify/provinsitu_ref1_20261121/VERDICTS.tsv). Fixed to store the addresses (the original: `mov dword ptr [esi+0x404],
  0x56b310` and the four 0xf4 / 0xf8 stores), _DAT_005cc56c typed float, FUN_00567c40 returning a dword. Listed in
  re/match/PROVISIONAL.tsv (L-126, class P3, never C4), `prov_bind 0055f800` + root in re/tools/bind/state/raceload/ after
  the rebase on RACE-LOAD-BIND-C4-WALLS (RULE 12).
- Crash arm (prep, original MASHED.exe, PROV-INSITU ref1 recipe, verify/fix0055f800_20261201/run_arm.py, private root
  D:\MashedWT\FIX-0055F800-CRASH_root): the fixed body alone, scored with re/frida/prov_compare.py against ref1 / ref2 and,
  on a boot-class mismatch, against this root's no-body pair c0 / c1.
- Later stops on the same path that no other row owns: same method (source from the disassembly, match / equiv /
  PROVISIONAL), each gate class P4 (RULE 16). A stop another row owns (the brief's RW / PHYS-CRT / c4_unbound walls) is
  reported, not taken.

Arms (object build, private root D:\MashedWT\FIX-0055F800-CRASH_root with original\mashed_image.bin): RO_ROLOADRWC-<tag>
(stack verify/savelink_20261023/stacks/ROLOADRWC.txt); optional count-mode arms (MASHED_OT_RL_STOPS=c) reported apart,
never as the stop of record. Knob boot on the VS2022 exe: MASHED_ORIG_TOP=1 MASHED_DETERMINISTIC=1 MASHED_DET_FRAMES=600,
re-run once on a short exit.

Measured, decision B: G1 met only if the exe load length under MASHED_ORIG_TOP on the object build is above 3 (ref1 108)
and race.n is reported. Otherwise the RESULT's first line is "not met, stop moved from 0x0055F800 to X".

Expected direction (not a done-means): the stop leaves 0x0055F800. No G-CTRL / B / 12x4 in the worker (row kind).
Stop and report at once if a race frame body executes on a knob-on arm (decision C).
