"""RO-SIMRET-NAME16-RESIDUE: static frame reach of the callees that run before 0x00462950 in 0x00426e10.

usage: py -3.12 verify/racetick_20261203/name16/frame_reach.py <MASHED.exe.unpatched> <pc_funcs.csv>

E = esp right after `push ebx` at 0x00426fe1 (the argument push of `call 0x462950` at 0x00426fe2). In 0x00462950
(`sub esp,0x98` + 4 pushes, name at esp+0x14) name[9..15] = E-0x8f..E-0x89. For each call made by 0x00426e10 before
0x00426fe2 at the same caller depth, and recursively for their direct calls (linear disassembly of each body, depth
limit 6), this prints the lowest stack address the callee's own frame reaches (entry esp - sub - pushes, relative to E)
and whether that covers the target slot. Static only: `and esp,-8` re-alignment, alloca and calls through registers are
reported, not followed. A frame that reaches the slot may write it; one that does not cannot (except by pointer).
"""
import csv
import sys

import capstone
import pefile

EXE, FUNCS = sys.argv[1], sys.argv[2]
pe = pefile.PE(EXE, fast_load=True)
img = pe.get_memory_mapped_image()
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
SIZE = {int(r['entry'], 16): int(r['body_size']) for r in csv.DictReader(open(FUNCS))}
LO, HI = -0x8f, -0x89          # target bytes relative to E


def body(a):
    n = SIZE.get(a, 0x200)
    return list(md.disasm(bytes(img[a - 0x400000:a - 0x400000 + n]), a))


def frame(a):
    """(lowest offset below entry esp reached by pushes / sub before the first call, notes, [(call target, depth at call)])"""
    depth, low, notes, calls = 0, 0, [], []
    for i in body(a):
        m, o = i.mnemonic, i.op_str
        if m == 'push':
            depth -= 4
        elif m == 'pop':
            depth += 4
        elif m == 'sub' and o.startswith('esp, '):
            try:
                depth -= int(o.split(', ')[1], 0)
            except ValueError:
                notes.append('sub esp,%s' % o.split(', ')[1])
        elif m == 'add' and o.startswith('esp, '):
            try:
                depth += int(o.split(', ')[1], 0)
            except ValueError:
                pass
        elif m == 'and' and o.startswith('esp,'):
            notes.append('and esp at %x' % i.address)
        elif m == 'call':
            if o.startswith('0x'):
                calls.append((int(o, 16), depth))
            else:
                notes.append('call %s at %x' % (o, i.address))
            if o == '0x4a3440':
                notes.append('__chkstk (alloca/large frame) at %x' % i.address)
        elif m == 'ret':
            break
        low = min(low, depth)
    return low, notes, calls


def walk(a, entry_rel, lvl, seen, out):
    """entry_rel = entry esp relative to E (the return address sits at entry_rel)."""
    if lvl > 6 or (a, entry_rel) in seen:
        return
    seen.add((a, entry_rel))
    low, notes, calls = frame(a)
    reach = entry_rel + low
    covers = reach <= HI and entry_rel > LO
    out.append((lvl, a, entry_rel, reach, covers, notes))
    for t, d in calls:
        walk(t, entry_rel + d - 4, lvl + 1, seen, out)


# the calls of 0x00426e10 between its entry and 0x00426fe2, at their esp relative to E
top = []
depth = 0                     # relative to 0x00426e10's esp after its prologue; fixed up below
ins = body(0x426e10)
d = 0
marks = []
for i in ins:
    if i.address >= 0x426fe2:
        break
    m, o = i.mnemonic, i.op_str
    if m == 'push':
        d -= 4
    elif m == 'pop':
        d += 4
    elif m == 'sub' and o.startswith('esp, '):
        d -= int(o.split(', ')[1], 0)
    elif m == 'add' and o.startswith('esp, '):
        d += int(o.split(', ')[1], 0)
    elif m == 'call' and o.startswith('0x'):
        marks.append((i.address, int(o, 16), d))
# depth at 0x00426fe2 after `push ebx` = E
dE = None
dd = 0
for i in ins:
    m, o = i.mnemonic, i.op_str
    if i.address == 0x426fe2:
        dE = dd
        break
    if m == 'push':
        dd -= 4
    elif m == 'pop':
        dd += 4
    elif m == 'sub' and o.startswith('esp, '):
        dd -= int(o.split(', ')[1], 0)
    elif m == 'add' and o.startswith('esp, '):
        dd += int(o.split(', ')[1], 0)
print('target name[9..15] = E%+#x..E%+#x; 0x00426e10 calls before 0x00426fe2: %d (linear, and-esp alignment ignored)'
      % (LO, HI, len(marks)))
out = []
for site, tgt, dpt in marks:
    walk(tgt, dpt - dE - 4, 0, set(), out)
hits = [r for r in out if r[4]]
for lvl, a, er, reach, cov, notes in out:
    if cov:
        print('%s0x%08x entry E%+#x reaches E%+#x COVERS %s' % ('  ' * lvl, a, er, reach, '; '.join(notes)))
print('frames walked %d, covering the slot %d' % (len(out), len(hits)))
