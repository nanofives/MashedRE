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

# RW core missing bodies (RwCore/RwCore_Missing.cpp -> RwCore_Stop) always end the process. Mapping build only: under
# MASHED_OT_RL_STOPS=count, RwCore_Stop logs each rva once and returns (the RwCoreMissing_<rva> stub then returns 0).
# Restore with `git checkout -- mashedmod/src/mashed_re/RwCore/RwCore_Knob.cpp`.
K = 'mashedmod/src/mashed_re/RwCore/RwCore_Knob.cpp'
k = open(K, encoding='utf-8', newline='').read()
old = '               "verify/rwccorerun_20261111/RwCore_Bodies.tsv); exit 0x%08X", rva, code);\n'
nl = '\r\n' if '\r\n' in k else '\n'
old = old.replace('\n', nl)
if 'MAPPING BUILD ONLY' not in k:
    assert k.count(old) == 1, 'RwCore_Stop text not found'
    new = (old.replace('); exit 0x%08X", rva, code);', '); exit 0x%08X%s", rva, code, '
                       '(GetEnvironmentVariableA("MASHED_OT_RL_STOPS", 0, 0) > 0) ? " (MAPPING: count mode, returns 0)" : "");')
           + '    { char c[32] = {}; if (GetEnvironmentVariableA("MASHED_OT_RL_STOPS", c, sizeof(c)) > 0 && c[0] == \'c\') return; }'
           '   // MAPPING BUILD ONLY (verify/fix0055f800_20261201/mapping_patch.py)' + nl)
    k = k.replace(old, new)
    open(K, 'w', encoding='utf-8', newline='').write(k)
    print('patched RwCore_Stop')

# Original .text entries reached through a pointer (a table slot with no exe body) hit the .text code trap. Mapping build
# only: under MASHED_OT_RL_STOPS=count an execute fault at ip == fault address inside 0x00401000..0x005cbfff logs the
# entry once (with its caller [esp]) and returns 0 to the caller (cdecl: eip = [esp], esp += 4, eax = 0); a caller that
# reads st0 reads an empty x87 slot (masked invalid). Cap 100000 such returns, then the handler runs as before.
k = open(K, encoding='utf-8', newline='').read()
veh = ('static LONG CALLBACK RwCore_Veh(EXCEPTION_POINTERS* ep) {' + nl +
       '    static LONG once = 0;' + nl)
if 'MAPPING TEXT TRAP' not in k:
    assert k.count(veh) == 1, 'RwCore_Veh head not found'
    ins = (veh +
           '    {   // MAPPING TEXT TRAP: MAPPING BUILD ONLY (verify/fix0055f800_20261201/mapping_patch.py)' + nl +
           '        static unsigned seen[1024]; static unsigned nseen = 0; static LONG nret = 0; char c[32] = {};' + nl +
           '        const std::uintptr_t fip = reinterpret_cast<std::uintptr_t>(ep->ExceptionRecord->ExceptionAddress);' + nl +
           '        if (ep->ExceptionRecord->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && ep->ExceptionRecord->ExceptionInformation[1] == fip' + nl +
           '            && fip >= 0x00401000u && fip < 0x005cc000u && InterlockedIncrement(&nret) < 100000' + nl +
           '            && GetEnvironmentVariableA("MASHED_OT_RL_STOPS", c, sizeof(c)) > 0 && c[0] == \'c\') {' + nl +
           '            const unsigned ret = *reinterpret_cast<const unsigned*>(static_cast<std::uintptr_t>(ep->ContextRecord->Esp));' + nl +
           '            unsigned i = 0; for (; i < nseen && seen[i] != fip; ++i) {}' + nl +
           '            if (i == nseen && nseen < 1024) { seen[nseen++] = static_cast<unsigned>(fip);' + nl +
           '                RwCore_Log("MAPPING: .text entry 0x%08X called, return %08X (exe+0x%X), returns 0 (count mode)", static_cast<unsigned>(fip), ret,' + nl +
           '                           ret - static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(GetModuleHandleA(nullptr)))); }' + nl +
           '            ep->ContextRecord->Eip = ret; ep->ContextRecord->Esp += 4; ep->ContextRecord->Eax = 0;' + nl +
           '            return EXCEPTION_CONTINUE_EXECUTION;' + nl +
           '        }' + nl +
           '    }' + nl)
    k = k.replace(veh, ins)
    open(K, 'w', encoding='utf-8', newline='').write(k)
    print('patched RwCore_Veh')

# RW core missing bodies that are 5-byte jmp thunks in the original (0x0057c590: e9 8b fe ff ff = jmp 0x0057c420) take
# the thunk target's exe body in the mapping build, as the original does (naked jmp, arguments untouched).
# Restore with `git checkout -- mashedmod/src/mashed_re/RwCore/RwCore_Missing.cpp`.
THUNKS = {'0057c590': '_PortTop_Bound_0057c420'}
M = 'mashedmod/src/mashed_re/RwCore/RwCore_Missing.cpp'
m = open(M, encoding='utf-8', newline='').read()
mnl = '\r\n' if '\r\n' in m else '\n'
for rva, sym in THUNKS.items():
    old = 'int RwCoreMissing_%s() { RwCore_Stop(0x%su, ' % (rva, rva)
    if old in m and 'MAPPING THUNK %s' % rva not in m:
        line = [l for l in m.split(mnl) if l.startswith(old)][0]
        new = ('extern "C" int %s();   // MAPPING THUNK %s: MAPPING BUILD ONLY (mapping_patch.py)%s'
               '__declspec(naked) int RwCoreMissing_%s() { __asm jmp %s }' % (sym.lstrip('_'), rva, mnl, rva, sym.lstrip('_')))
        m = m.replace(line, new)
        print('patched thunk', rva)
open(M, 'w', encoding='utf-8', newline='').write(m)
