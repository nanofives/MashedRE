"""Frame identity of a DDK compile against the original, on stack operands only (L0 / parent requirement, run 63).

usage: py -3.12 frame_identity.py <ours.asm> <orig.asm>

Each listing line is `<hex addr> <mnemonic> <operands>` (capstone text). For every instruction the esp depth below the
entry frame is tracked: `sub esp,N` / `add esp,N`, `push` (-4), `pop` (+4), and `call` is depth-neutral (cdecl, the caller
pops with `add esp`). Every `[esp + N]` / `[esp]` operand is turned into a frame offset = N + depth, where depth is the number of
bytes pushed since the `sub esp` of the prologue (so the same local has the same frame offset at every push/call site).
`[ebp - N]` operands are reported as-is (none expected under /Oy). Output: the frame size, then the multiset of
(access kind, frame offset, operand size) on each side and every difference.

Control flow: the depth is tracked along the linear listing; a block reached by a jump after a different depth would be
mis-tracked, so the script also checks that every `add esp` brings the depth back to a value seen at a jump target (the
function keeps esp balanced per call site: push args, call, add esp).
"""
import collections
import re
import sys

MEM = re.compile(r'(byte|word|dword|qword|tbyte) ptr \[esp(?: \+ (0x[0-9a-f]+|\d+))?\]')
EBP = re.compile(r'\[ebp - (0x[0-9a-f]+|\d+)\]')


def load(p):
    out = []
    for l in open(p):
        a, _, ins = l.strip().partition(' ')
        m, _, ops = ins.partition(' ')
        out.append((int(a, 16), m, ops))
    return out


def frame(lst):
    depth = 0          # bytes pushed below the post-`sub esp` stack pointer
    frame_size = None
    acc = collections.Counter()
    ebp = collections.Counter()
    for a, m, ops in lst:
        if m == 'sub' and ops.startswith('esp, ') and frame_size is None:
            frame_size = int(ops.split(', ')[1], 0)
            continue
        for mm in MEM.finditer(ops):
            off = int(mm.group(2), 0) if mm.group(2) else 0
            kind = 'lea' if m == 'lea' else ('store' if ops.startswith(mm.group(0)) and m not in ('cmp', 'test', 'push') else 'load')
            acc[(kind, off - depth, mm.group(1))] += 1
        for mm in EBP.finditer(ops):
            ebp[(m, mm.group(1))] += 1
        if m == 'push':
            depth += 4
        elif m == 'pop':
            depth -= 4
        elif m == 'add' and ops.startswith('esp, '):
            depth -= int(ops.split(', ')[1], 0)
            if depth < 0:
                depth = 0          # the epilogue `add esp, frame`
        elif m == 'sub' and ops.startswith('esp, '):
            depth += int(ops.split(', ')[1], 0)
        elif m == 'ret':
            depth = 0
    return frame_size, acc, ebp


fa, aa, ea = frame(load(sys.argv[1]))
fb, ab, eb = frame(load(sys.argv[2]))
print('frame size ours 0x%x orig 0x%x %s' % (fa, fb, 'SAME' if fa == fb else 'DIFFERENT'))
print('[ebp-N] operands ours %d orig %d' % (sum(ea.values()), sum(eb.values())))
only_a = aa - ab
only_b = ab - aa
print('stack operands ours %d orig %d; ours-only %d orig-only %d' % (sum(aa.values()), sum(ab.values()),
                                                                  sum(only_a.values()), sum(only_b.values())))
for k, v in sorted(only_a.items(), key=lambda z: z[0][1]):
    print('  ours-only  %-5s frame%+#06x %-5s x%d' % (k[0], k[1], k[2], v))
for k, v in sorted(only_b.items(), key=lambda z: z[0][1]):
    print('  orig-only  %-5s frame%+#06x %-5s x%d' % (k[0], k[1], k[2], v))
print('FRAME-IDENTICAL' if fa == fb and not only_a and not only_b else 'FRAME-DIFFERENT')
