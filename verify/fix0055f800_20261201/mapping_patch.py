# FIX-0055F800-CRASH-2 mapping build only (never committed to the generated file): a raceload stop the generator makes exit
# even in count mode because its callers read a float / double (x87 st0) return gets a count-mode form that logs, loads
# 0.0 with fldz and returns, so the count-mode arm can list the stops after it. Restore with
# `git checkout -- mashedmod/src/mashed_re/Match/PortTop_RaceLoadStops.cpp`.
#   py -3.12 verify/fix0055f800_20261201/mapping_patch.py [rva ...]   (default: every always-exit float/double stop)
import re, sys

F = 'mashedmod/src/mashed_re/Match/PortTop_RaceLoadStops.cpp'
t = open(F, encoding='utf-8', newline='').read()
pat = re.compile(r'(// stop rva ([0-9a-f]{8}): declared (?:float|double|float10|long double)[^\n]*\r?\n)'
                 r'int PortTop_RLStop_\2\(void\) \{ RlStopLog\(0x\2u, ("[^"]*"), 1u, _ReturnAddress\(\), 1\); '
                 r'PortTop_AudioCalleeStop\(0x\2u, 0u, _ReturnAddress\(\)\); return 0; \}')
want = set(a.lower().replace('0x', '').zfill(8) for a in sys.argv[1:])
n = 0


def sub(m):
    global n
    rva, callers = m.group(2), m.group(3)
    if want and rva not in want:
        return m.group(0)
    n += 1
    return (m.group(1) +
            'int PortTop_RLStop_%s(void) { static unsigned n = 0; ++n; ++g_rlStopHits; const int ex = !RlStopCount(); '
            'if (n == 1 || ex) RlStopLog(0x%su, %s, n, _ReturnAddress(), ex); '
            'if (ex) PortTop_AudioCalleeStop(0x%su, 0u, _ReturnAddress()); __asm { fldz } return 0; }   '
            '// MAPPING BUILD ONLY (verify/fix0055f800_20261201/mapping_patch.py): count mode returns 0.0 in st0'
            % (rva, rva, callers, rva))


t = pat.sub(sub, t)
open(F, 'w', encoding='utf-8', newline='').write(t)
print('patched', n)
