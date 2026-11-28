# PREREG RACE-LOAD-005595D0 (run 57, race-path row, L-186)

Committed alone, before any arm of this row.

Change: the race-load stop 0x005595D0 (caller 0x00559b50) and the stops after it get bodies on the knob path only
(MASHED_ORIG_TOP + MASHED_OT_RACELOAD, raceload profile, no new knob, no default change):
- 0x005595d0: re/match/rwl05/005595d0.c rewritten from the disassembly 0x005595d0..0x00559b43 (the raw body converted the
  float param_4 to an integer on the dword store at obj+0x0c and on the 5th argument of 0x005645b0, and was not C++-clean).
  NOT-PROVEN under equiv.py, listed in re/match/PROVISIONAL.tsv (class P3), `prov_bind` + root in re/tools/bind/state/raceload/.
- 0x005645b0: re/match/rwl05/005645b0.c rewritten, BYTE-IDENTICAL (rw9044), relocheck OK, promotion TSV
  re/promotions/RACE-LOAD-005595D0.tsv (route match), bound as a root.
- Later stops on the same path: same method (source from the disassembly, match / equiv / PROVISIONAL), named in the RESULT.
- L-186: 0x0055f800 stays a named stop (count mode under MASHED_OT_RL_STOPS=c); its body is not bound. 0x00446520, 0x00418860,
  0x00487280 stay held.

Arms (object build, private root D:\MashedWT\RACE-LOAD-005595D0_root): RO_ROLOADRWC-<tag> (stack
verify/savelink_20261023/stacks/ROLOADRWC.txt), same knob set as RACE-LOAD-004E99B0's rlG; optional count-mode arms with
MASHED_OT_RL_STOPS=c to list the stops past a held gate (reported apart, never as the stop of record).
Knob boot on the VS2022 exe: MASHED_ORIG_TOP=1 MASHED_DETERMINISTIC=1 MASHED_DET_FRAMES=600, re-run once on a short exit.

Measured, decision B: G1 met only if the exe load length under MASHED_ORIG_TOP on the object build is above 3 (ref1 108) or
race.n above 0 on a ROLOADRWC arm. Otherwise the RESULT's first line is "not met, stop moved from 0x005595D0 to X".
Also reported: the CUT wall count re-cut with verify/racepiz_20261127/cut_join.py on RACE-PIZ-DEVICE's census
(prov_anchor.json sha256 4043240e...; 86 at the start), and the 0x00420420 execution count on a knob-on arm (read only).

Expected direction (not a done-means): the stop leaves 0x005595D0. No G-CTRL / B / 12x4 in the worker (row kind).
Stop and report at once if a race frame body executes on a knob-on arm (decision C).
