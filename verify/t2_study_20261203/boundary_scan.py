# T2-CONTROLLED-ORIGINAL-STUDY: static boundary scan of the functions a controlled original-execution allowlist would hold.
# Allowlist candidate set = reach.tsv race functions (race_run) with no exe body on this tree (race_states_head.tsv state
# != bound), game / rw / rwphys / other-lib classes (CRT listed apart: it reads CRT-init state). Linear disassembly
# (capstone 5, x86-32) of each function's extent [entry, body_end) from re/console/pc_funcs.csv, bytes from
# MASHED.exe.unpatched (SHA-256 anchor checked). Counts, per instruction:
#   rel_below  : call/jmp rel32 whose target is in 0x00401000..PAD-1 (the exe's own image on the object build) and outside
#                the function's own extent
#   rel_bound  : call/jmp rel32 to a function that has an exe body (needs a B16 entry thunk at that VA)
#   rel_unbound: call rel32 to another function with no exe body (allowlisted too, or trapped)
#   imm_code   : push imm32 / mov r/m32, imm32 whose immediate is a .text function entry (a code pointer built in code)
#   iat        : call/jmp [abs] through the IAT 0x005cc000..0x005cc2e8 (zeroed by PortStateImage)
#   ind        : other indirect call/jmp (register or memory operand)
# Linear sweep can mis-decode in-.text data (switch tables); counts are a static estimate, not a runtime fact.
#   py -3.12 verify/t2_study_20261203/boundary_scan.py <MASHED.exe.unpatched> <race_states_head.tsv> <pc_funcs.csv> <pad hex> <out tsv>
import csv, hashlib, sys
import capstone, pefile

exe, states_tsv, funcs_csv, pad, out_tsv = sys.argv[1], sys.argv[2], sys.argv[3], int(sys.argv[4], 16), sys.argv[5]
ANCHOR = 'BDCAE093A30FBF226BDD852B9C36798A987AEE33B3AE82BF7404B0336EFD3C0E'
raw = open(exe, 'rb').read()
assert hashlib.sha256(raw).hexdigest().upper() == ANCHOR, 'not the anchored MASHED.exe'
pe = pefile.PE(data=raw)
base = pe.OPTIONAL_HEADER.ImageBase
secs = [(base + s.VirtualAddress, s.Misc_VirtualSize, s) for s in pe.sections]


def read(va, n):
    for lo, sz, s in secs:
        if lo <= va < lo + sz:
            off = s.PointerToRawData + (va - lo)
            return raw[off:off + n]
    return b''


ext = {}
for l in open(funcs_csv):
    if l.startswith('0x'):
        e, be, sz = l.split(',')[:3]
        ext[int(e, 16)] = int(be, 16)
entries = sorted(ext)
st = {int(r['rva'], 16): r for r in csv.DictReader(open(states_tsv), delimiter='\t')}
bound = {v for v, r in st.items() if r['state'] == 'bound'}
TXT_LO, TXT_HI = 0x00401000, 0x005cc000
IAT_LO, IAT_HI = 0x005cc000, 0x005cc2e8
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
md.detail = True
cands = sorted(v for v, r in st.items() if r['phase'] == 'run' and r['state'] != 'bound')
rows, tot = [], {}
below_targets, bound_targets = set(), set()
for v in cands:
    end = ext.get(v)
    cls = st[v]['class']
    c = dict(rel_below=0, rel_bound=0, rel_unbound=0, imm_code=0, iat=0, ind=0, insns=0, self_below=int(v < pad))
    if end is None or end <= v:
        rows.append([hex(v), cls, st[v]['state'], 'no-extent'] + [''] * 8)
        continue
    for ins in md.disasm(read(v, end - v), v):
        c['insns'] += 1
        g = ins.mnemonic
        if g in ('call', 'jmp') or (g.startswith('j') and len(ins.operands) == 1):
            op = ins.operands[0]
            if op.type == capstone.x86.X86_OP_IMM:
                t = op.imm
                if v <= t < end:
                    continue
                if TXT_LO <= t < pad:
                    c['rel_below'] += 1
                    below_targets.add(t)
                if t in bound:
                    c['rel_bound'] += 1
                    bound_targets.add(t)
                elif g == 'call' and TXT_LO <= t < TXT_HI:
                    c['rel_unbound'] += 1
            elif op.type == capstone.x86.X86_OP_MEM and op.mem.base == 0 and op.mem.index == 0 and IAT_LO <= (op.mem.disp & 0xffffffff) < IAT_HI:
                c['iat'] += 1
            elif g in ('call', 'jmp'):
                c['ind'] += 1
        elif g in ('push', 'mov'):
            for op in ins.operands:
                if op.type == capstone.x86.X86_OP_IMM and (op.imm & 0xffffffff) in ext:
                    c['imm_code'] += 1
    rows.append([hex(v), cls, st[v]['state'], str(end - v)] + [str(c[k]) for k in
                ('insns', 'self_below', 'rel_below', 'rel_bound', 'rel_unbound', 'imm_code', 'iat', 'ind')])
with open(out_tsv, 'w') as f:
    f.write('rva\tclass\tstate\tbytes\tinsns\tself_below_pad\trel_below_pad\trel_to_bound\trel_to_unbound\timm_code_ptr\tiat_calls\tindirect\n')
    for r in rows:
        f.write('\t'.join(r) + '\n')
agg = {}
for r in rows:
    if r[3] == 'no-extent':
        agg.setdefault(r[1], {}).setdefault('no_extent', 0)
        agg[r[1]]['no_extent'] += 1
        continue
    a = agg.setdefault(r[1], {})
    a['n'] = a.get('n', 0) + 1
    for i, k in enumerate(('insns', 'self_below', 'rel_below', 'rel_bound', 'rel_unbound', 'imm_code', 'iat', 'ind')):
        a[k] = a.get(k, 0) + int(r[4 + i])
        fk = 'fn_' + k
        a[fk] = a.get(fk, 0) + (1 if int(r[4 + i]) else 0)
print('pad start 0x%08x, candidates (race_run, no exe body) %d' % (pad, len(cands)))
for k, a in sorted(agg.items()):
    print(k, a)
print('distinct rel32 targets below the pad', len(below_targets), '; distinct bound targets needing an entry thunk', len(bound_targets),
      '; of those below the pad', len([t for t in bound_targets if t < pad]))
