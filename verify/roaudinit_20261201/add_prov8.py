# RO-AUDIOINIT-45D460-REACH-8: PROVISIONAL.tsv rows (class P3) for 0x0045d7a0 and 0x0045dd60, on equiv.py tool commit 1ed7ceb1a.
# Replaces a line for an rva already listed (one row per rva), else appends.
from pathlib import Path
CRLF = chr(13) + chr(10)
T = chr(9)
RES = "verify/roaudinit_20261201/RESULT_RO-AUDIOINIT-45D460-REACH-8.md"
V = Path("verify/roaudinit_20261201")
def eqline(f):
    p = (V / f).read_text().strip().split(T)
    return p[1], " ".join(p[2:])[:300] + " (equiv.py tool commit 1ed7ceb1a)"
rows = [
    ("0x0045d7a0", "FUN_0045d7a0", "re/match/s10/0045d7a0.c", "/O2 /GS /Ob1", "52.6", "equiv_0045d7a0.txt",
     "existing source (MATCH-S10 h3, hooks.csv C2) bound by RO-AUDIOINIT-45D460-REACH-8: the knob-on audio-tick stop of REACH-7, called "
     "from 0x00466b50 at 0x00466b98. Checked against the listing 0x0045d7a0..0x0045da5d: constants 10.0f @0x005cc55c, 0.5f @0x005cc32c; "
     "the length compare is fcomp / test ah,0x41 / jnz (0x0045d8b5..0x0045d8c3), so an unordered length snaps, as the source's > does. "
     "equiv_dyn 32 uniform + 32 seeded runs differ only in ECX on return (void function; the caller's next instruction at 0x00466b9d is "
     "CALL 0x00492d10). Class P3 (reading, no replay)"),
    ("0x0045dd60", "FUN_0045dd60", "re/match/s10/0045dd60.c", "/O2 /GS /Ob1", "78.7", "equiv_0045dd60.txt",
     "existing source (MATCH-S10 h3, hooks.csv C2) bound by RO-AUDIOINIT-45D460-REACH-8: the unconditional tail call of 0x00466b50, a "
     "named stop of the audio profile. Checked against the listing 0x0045dd60..0x0045de7a: clamp constants 1.0f @0x005cc320 and 0.0f "
     "@0x005d757c, > 1.0 is test ah,0x41 / jnz and < 0.0 is test ah,5 / jp (0x0045dde3 / 0x0045ddfe), so NaN passes through unclamped, "
     "as in the source. The equiv first difference is the x87 operand order of the gain product only. equiv_dyn 32 uniform + 32 seeded "
     "runs SAME. Class P3 (reading, no replay)"),
    ("0x005ba7f0", "FUN_005ba7f0", "re/match/s27/005ba7f0.c", "/O2 /Ob1 /G5", "62.2", "equiv_005ba7f0.txt",
     "source rewritten by RO-AUDIOINIT-45D460-REACH-8 from the listing 0x005ba7f0..0x005baa3e (verify/roaudinit_20261201/mk_005ba7f0.py): "
     "the MATCH-S27 raw g2s body (18.9%) converted float values for the +0x48 flag tests and the loop copies, and called the stdcall "
     "COM methods through an unprototyped cdecl type. Reached on the knob-on audio tick through the +0x30 code pointer that "
     "0x005b9f30 stores (0x005ba176) and 0x005aab70 calls. equiv_dyn 32 uniform (19 same, 13 inconclusive) + 32 seeded (3 same, 29 "
     "inconclusive), 0 differ. Class P3 (reading, no replay)"),
]
p = Path("re/match/PROVISIONAL.tsv")
s = p.read_bytes().decode("utf-8")
assert s.endswith(CRLF)
lines = s.split(CRLF)
for rva, name, src, fl, pct, ef, diag in rows:
    v, first = eqline(ef)
    new = T.join([rva, name, src, fl, pct, v, first, "not run", diag, "not run", "provisional", RES])
    hit = [i for i, l in enumerate(lines) if l.startswith(rva + T)]
    assert len(hit) <= 1, rva
    if hit:
        lines[hit[0]] = new
    else:
        lines.insert(len(lines) - 1, new)
p.write_bytes(CRLF.join(lines).encode("utf-8"))
print("ok")
