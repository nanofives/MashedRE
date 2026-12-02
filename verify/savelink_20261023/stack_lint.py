"""Stack lint for MASHED_CODE_TRAP=2 (RACE-FRAME-WALL-00426030, L0 guards, run 60).

Trap mode 2 (Compat/CodeTrap.cpp) logs a call into the original's code range and returns 0, so an arm runs past an unsourced
body. That is a mapping measurement only. Rules (decided (Claude), L0):
  * mode 2 lives only in a stack whose tag contains "MAP" (e.g. ROLOADMAP); a stack whose resolved knobs end with
    MASHED_CODE_TRAP=2 and whose tag has no "MAP" is a violation, which also catches a non-MAP stack that includes a MAP stack;
  * run_arms.py calls trap2_violations() when it loads the stacks and refuses to run on any violation, and marks every arm run
    with MASHED_CODE_TRAP=2 "MAPPING ARM: unsourced calls returned 0" (stdout, RUNLOG.txt, meta.json).

  py -3.12 verify/savelink_20261023/stack_lint.py [stacks_dir]     # exit 1 and one line per violation, else PASS
"""
import os
import re
import sys

MAPPING_NOTE = 'MAPPING ARM: unsourced calls returned 0'


def resolve_dir(d, extra=None):
    """tag -> resolved knob list for the stack files in d (includes of tags not in d resolve through extra, else empty)."""
    raw = {}
    for fn in sorted(os.listdir(d)):
        if fn.endswith('.txt') and re.fullmatch(r'[A-Za-z0-9_]+', fn[:-4]):
            with open(os.path.join(d, fn), encoding='utf-8') as f:
                raw[fn[:-4]] = [l.strip() for l in f if l.strip() and not l.strip().startswith('#')]
    done = {}

    def res(tag, path):
        if tag in done:
            return done[tag]
        if tag in path:
            return []
        out = []
        for item in raw[tag]:
            if item.startswith('@'):
                ref = item[1:]
                out += res(ref, path + [tag]) if ref in raw else list((extra or {}).get(ref, []))
            else:
                out.append(item)
        done[tag] = out
        return out
    return {t: res(t, []) for t in raw}


def trap_mode(knobs):
    v = None
    for k in knobs:
        if k.startswith('-MASHED_CODE_TRAP'):
            v = None
        elif k.startswith('MASHED_CODE_TRAP='):
            v = k.split('=', 1)[1]
    return v


def trap2_violations(stacks):
    return sorted(t for t, ks in stacks.items() if trap_mode(ks) == '2' and 'MAP' not in t.upper())


if __name__ == '__main__':
    d = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), 'stacks')
    st = resolve_dir(d)
    bad = trap2_violations(st)
    maps = sorted(t for t, ks in st.items() if trap_mode(ks) == '2')
    for t in bad:
        print(f'FAIL {t}: resolves to MASHED_CODE_TRAP=2 but its tag has no "MAP" (mapping only, L0 guard)')
    print(f'{"FAIL" if bad else "PASS"}: {len(st)} stacks, {len(maps)} with MASHED_CODE_TRAP=2 {maps}, {len(bad)} violations')
    sys.exit(1 if bad else 0)
