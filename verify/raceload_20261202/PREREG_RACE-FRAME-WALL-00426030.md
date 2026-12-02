# PREREG RACE-FRAME-WALL-00426030: MASHED_RWC_STOPS=count (mapping knob, default off)

Written before the knob and its arms (WORKER_RULES "What a change may do").

**What.** `RwCore_Stop` (mashedmod/src/mashed_re/RwCore/RwCore_Knob.cpp) ends the process on the first call of an RW-core
missing body (`RwCoreMissing_<rva>`, RwCore_Missing.cpp). With `MASHED_RWC_STOPS=count` it logs the first call of each rva
(`[RWC_CORE] STOP (count): rva ..., call 1, returns 0`) and returns, so the caller's `return 0` runs. Same shape as
`MASHED_OT_RL_STOPS=count` / `MASHED_OT_RR_STOPS=count` for the named stops. Unset (the default), or any value not starting
with `c`: unchanged, the process exits with the stop code.

**Why.** Rule 26 count-mode map of the window anchor -> first race tick -> first render frame. With the matched render frame
on (MASHED_OT_RENDERFRAME=1, RR stops in count mode) the count arm RO_RFWRC-m2 ends at the RW-core missing body 0x004721e0
(no hooks.csv row, no source, 335 calls in the window on ref1), so the map cannot see the stops after it.

**Scope.** Mapping arms only (stack files RFWRCC / RFWCCC). Reached only under MASHED_ORIG_TOP + MASHED_RWC_CORE. Not in any
committed decision-B stack. Returns 0 from a body that has none, so values after the first counted stop are not a
measurement: the arm's purpose is the list of stops in call order, not numbers.

**Expected.** Default build and default gates: no change (the knob is read only inside RwCore_Stop, which the default path
never calls). Mapping arm: the stop list continues past 0x004721e0 until the next exit (a named stop in exit mode, a fault, or
the frame cap). A fault after a counted stop is reported as "mapping ended at <rva> (fault)", not as a finding about that rva.
