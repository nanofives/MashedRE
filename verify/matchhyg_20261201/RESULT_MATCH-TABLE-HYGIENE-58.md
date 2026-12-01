not met: item 2 (99 PROVISIONAL_RWC drops) left, needs prov_drop.py from a .worktrees checkout

# RESULT MATCH-TABLE-HYGIENE-58 (head 3451ff0e8, worktree D:\MashedWT\MATCH-TABLE-HYGIENE-58_wt)

1. ADMITTED.tsv 0x0055ded0: DONE. Rows 64 -> 63 (wc -l, line 64 removed, nothing else changed). hooks.csv row 0055ded0 is C4, note carries "c4=match; match.py re/match/rwl05/0055ded0.c --bytes BYTE-IDENTICAL 183 B, insn 100.0%". Its ADMITTED line named the same source re/match/rwl05/0055ded0.c.
2. 99 stale PROVISIONAL_RWC.tsv rows (verify/rwccorerun_20261111/PROVISIONAL_RWC.tsv, 987 lines): NOT DONE. verify/raceload_rebind_20261201/prov_drop_rwc_99.tsv holds only rva + source (2 columns, no DROP verdict, no byte/relocheck result), so it is a list, not proof. All 99 RVAs are present in the table (99/99) and none is duplicated. Dropping needs the dry run: `py -3.12 re/tools/match/prov_drop.py --only <rvas>` from a .worktrees\ checkout, then `--apply`.
3. NOTHING TO DROP for 0x004bb7a0 / 0x00559c40 / 0x00568d20. Tables checked: re/match/PROVISIONAL.tsv, re/match/ADMITTED.tsv, verify/rwccorerun_20261111/PROVISIONAL_RWC.tsv: no row in PROVISIONAL.tsv, ADMITTED.tsv or PROVISIONAL_RWC.tsv (grep, with and without 0x). Nothing to drop. hooks.csv has all three as C4. Whether an earlier row already dropped them was not traced.

Duplicate keys: `git show HEAD:re/match/PROVISIONAL.tsv | cut -f1 | sort | uniq -d` prints nothing; PROVISIONAL_RWC.tsv also none. PROVISIONAL.tsv unchanged at 1020 lines.
ddkobj check: skipped. Dropping ADMITTED 0x0055ded0 does not touch PROVISIONAL, which is what ddkobj.py load_provisional reads. No build, no gates (text/table row).
Frida folders: none used. Binder selftest / promotions: none shipped.

Dup-key check (cut -f1 | sort | uniq -d, run at HEAD after the edit): PROVISIONAL.tsv prints nothing; ADMITTED.tsv prints nothing; PROVISIONAL_RWC.tsv prints nothing.
Left undone: item 2 (99 drops). L0 decided (run 59): no C: worktree, partial accepted.
