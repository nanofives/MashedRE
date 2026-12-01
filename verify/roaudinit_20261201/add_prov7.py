# RO-AUDIOINIT-45D460-REACH-7: PROVISIONAL.tsv rows (class P3) for 0x005c70d0 and 0x005c6b60, on equiv.py tool commit 1ed7ceb1a.
from pathlib import Path
CRLF = chr(13) + chr(10)
T = chr(9)
RES = "verify/roaudinit_20261201/RESULT_RO-AUDIOINIT-45D460-REACH-7.md"
V = Path("verify/roaudinit_20261201")
def eqline(f):
    p = (V / f).read_text().strip().split(T)
    return p[1], " ".join(p[2:])[:300] + " (equiv.py tool commit 1ed7ceb1a)"
rows = [
    ("0x005c70d0", "FUN_005c70d0", "re/match/s28/005c70d0.c", "/O2 /Ob1 /G5", "85.4", "equiv_005c70d0.txt",
     "new source by RO-AUDIOINIT-45D460-REACH-7 from the listing 0x005c70d0..0x005c732b (the knob-on audio-tick stop; 0x005c6cc0 stores "
     "it at +0x2c). The equiv first difference is the block 0x005c715e..0x005c717b, unreachable in the original (SETZ AL; TEST AL,4 at "
     "0x005c7154 / 0x005c7157) and in ours: the original re-reads +0xcc there, ours reuses the register. equiv_dyn 32 uniform + 32 "
     "seeded runs SAME. Class P3 (reading, no replay)"),
    ("0x005c6b60", "FUN_005c6b60", "re/match/s28/005c6b60.c", "/O2", "54.8", "equiv_005c6b60.txt",
     "existing source (MATCH-S28 h1, hooks.csv C3) bound by RO-AUDIOINIT-45D460-REACH-7 as a callee of 0x005c70d0 (0x005c72ca / "
     "0x005c72d5). Verdict conditional on ECX: caller scan 2 ignore, 2 unknown (0x005c72d5, 0x005c74e4); equiv_dyn 32 + 32 runs differ "
     "only in ECX. Class P3 (conditional verdict with unknown callers, no replay)"),
]
p = Path("re/match/PROVISIONAL.tsv")
s = p.read_bytes().decode("utf-8")
assert s.endswith(CRLF)
add = ""
for rva, name, src, fl, pct, ef, diag in rows:
    assert (CRLF + rva + T) not in s, rva
    v, first = eqline(ef)
    add += T.join([rva, name, src, fl, pct, v, first, "not run", diag, "not run", "provisional", RES]) + CRLF
p.write_bytes((s + add).encode("utf-8"))
