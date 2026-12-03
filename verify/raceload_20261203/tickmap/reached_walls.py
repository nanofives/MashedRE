# RACE-FRAME-WALL-00426030: reached-wall list of one arm log, in call order, joined with the ref1 census classes
# (classes_w2_w1.tsv, trackslot_classes.tsv) and the head states (states_w2_w1.tsv). Kinds: named race-load / race-frame /
# frame-render stops, RW-core missing (count), .text trap (image code pointer), OT_TIMER / audio-callee stops.
#   py -3.12 reached_walls.py <arm log> <out tsv> <header note>
import os, re, sys

H = os.path.dirname(os.path.abspath(__file__))
logp, outp, note = sys.argv[1], sys.argv[2], sys.argv[3]
cls = {}
for l in open(os.path.join(H, 'classes_w2_w1.tsv')).read().splitlines()[1:]:
    p = l.split('\t'); cls[int(p[0], 16)] = (p[-1], p[-2])
for l in open(os.path.join(H, '..', '..', 'raceload_20261202', 'framewall', 'trackslot_classes.tsv')).read().splitlines()[2:]:
    p = l.split('\t'); cls[int(p[0], 16)] = (p[-1], p[-2])
st = {}
for l in open(os.path.join(H, 'states_w2_w1.tsv')).read().splitlines()[1:]:
    p = l.split('\t'); st[int(p[0], 16)] = p[11] if len(p) > 11 else ''
out = ['# ' + note, 'order\trva\tkind\tcaller_or_slot\tlog_action\tref1_class\tref1_window_calls\thead_state']
n = 0
for l in open(logp, errors='replace').read().splitlines():
    k = None
    m = re.search(r'rva 0x([0-9A-Fa-f]{8}): (race-load|race-frame|frame-render) stop .*?callers ([0-9a-fx ]+), return \S+, (returns 0|exits)', l)
    if m:
        r = int(m.group(1), 16); k = (m.group(2) + ' stop', m.group(3).strip(), m.group(4))
    m = re.search(r'STOP \(count\): rva 0x([0-9A-Fa-f]{8})', l)
    if m:
        r = int(m.group(1), 16); k = ('rw-core missing', '-', 'returns 0 (count)')
    m = re.search(r'\[RWC_CORE\] STOP: rva 0x([0-9A-Fa-f]{8})', l)
    if m:
        r = int(m.group(1), 16); k = ('rw-core missing', '-', 'exits')
    m = re.search(r'code-trap\] execute original 0x([0-9A-Fa-f]{8}) slot (\S+) via "([^"]+)".*?; (.*)$', l)
    if m:
        r = int(m.group(1), 16); k = ('image code pointer (.text trap)', 'slot ' + m.group(2), m.group(4))
    m = re.search(r'\[OT_TIMER\] STOP: the matched 0x[0-9A-Fa-f]+ called original 0x([0-9A-Fa-f]{8}).*?Return address (\S+)', l)
    if m:
        r = int(m.group(1), 16); k = ('audio-tick callee stop (OT_TIMER)', 'ret ' + m.group(2), 'exits')
    if k:
        n += 1
        c = cls.get(r, ('-', '-'))
        out.append('\t'.join([str(n), '0x%08x' % r, k[0], k[1], k[2], c[0], c[1], st.get(r, '-')]))
open(outp, 'w', newline='\n').write('\n'.join(out) + '\n')
print('\n'.join(out[2:]))
