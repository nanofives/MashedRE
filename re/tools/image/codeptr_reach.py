"""CODEPTR-FAIL-CLOSED (2): which unlisted / bind=trap code-pointer slots are read by a function the raceload or raceframe
profile binds (plan.json action 'bind' or 'reuse': an exe body runs for that RVA on the top-down path).

Method (static, no Ghidra): capstone disassembles each bound function of the original (MASHED.exe.unpatched, range from
re/console/pc_funcs.csv entry..body_end) and collects every memory displacement and immediate operand. A slot counts as
  exact    when a bound function encodes the slot address itself, and
  indexed  when a bound function encodes an address of the slot's pointer-table run at or below the slot (base + index
           access: the base is the run start or an earlier slot of the run). The run is the gap <= 0x10 run of image dwords
           into original .text (codeptr_unlisted.py's rule).
No racetick profile exists in re/tools/bind/state (2026-12-02); the race ticks run under raceframe.
Output: re/tools/image/CODEPTR_REACH.tsv {slot, target, class, profile, exact_by, indexed_by} and a summary on stdout.
usage: py -3.12 re/tools/image/codeptr_reach.py
"""
import bisect
import csv
import json
import os
import struct

import capstone
import pefile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
EXE = os.environ.get('MASHED_UNPATCHED', r'C:\Users\maria\Desktop\Proyectos\Mashed\original\MASHED.exe.unpatched')
PROFILES = ('raceload', 'raceframe')
TLO, THI = 0x00401000, 0x005CB452
OUT = os.path.join(HERE, 'CODEPTR_REACH.tsv')


def main():
    pe = pefile.PE(EXE, fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    img = pe.get_memory_mapped_image()
    funcs = {int(r['entry'], 16): int(r['body_end'], 16)
             for r in csv.DictReader(open(os.path.join(ROOT, 're', 'console', 'pc_funcs.csv'), encoding='utf-8'))}
    bound = {}
    for p in PROFILES:
        plan = json.load(open(os.path.join(ROOT, 're', 'tools', 'bind', 'state', p, 'plan.json'), encoding='utf-8'))
        for k, v in plan.items():
            if v and v[0] in ('bind', 'reuse'):
                bound.setdefault(int(k, 16), set()).add(p)
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    refs = {}   # address -> set of bound function rvas
    nodis = []
    for f, ps in sorted(bound.items()):
        end = funcs.get(f)
        if end is None:
            nodis.append(f)
            continue
        code = img[f - base:end - base + 1]
        for ins in md.disasm(code, f):
            for op in ins.operands:
                vals = []
                if op.type == capstone.x86.X86_OP_MEM:
                    vals.append(op.mem.disp & 0xffffffff)
                elif op.type == capstone.x86.X86_OP_IMM:
                    vals.append(op.imm & 0xffffffff)
                for v in vals:
                    if v >= 0x005cc000:
                        refs.setdefault(v, set()).add(f)
    # Image dwords into .text, runs (gap <= 0x10).
    allp = []
    for s in pe.sections:
        n = s.Name.rstrip(b'\x00').decode()
        if n not in ('.rdata', '.data', '_rwdseg'):
            continue
        d = s.get_data()[:s.SizeOfRawData]
        va = base + s.VirtualAddress
        for off in range(0, len(d) - 3, 4):
            v = struct.unpack_from('<I', d, off)[0]
            if TLO <= v < THI:
                allp.append((va + off, v))
    runstart = {}
    prev = None
    start = None
    for sl, v in allp:
        if prev is None or sl - prev > 0x10:
            start = sl
        runstart[sl] = start
        prev = sl
    unl = {int(r['slot'], 16): int(r['target'], 16) for r in
           csv.DictReader(open(os.path.join(HERE, 'CODEPTR_UNLISTED.tsv'), encoding='utf-8'), delimiter='\t')}
    trap = {int(r['slot'], 16): int(r['target'], 16) for r in
            csv.DictReader(open(os.path.join(HERE, 'CODEPTR_IMAGE.tsv'), encoding='utf-8'), delimiter='\t')
            if r['bind'] == 'trap'}
    refaddrs = sorted(refs)
    rows = []
    summary = {}
    for cls, table in (('unlisted', unl), ('bind=trap', trap)):
        ex = ix = 0
        for sl, tg in sorted(table.items()):
            exact = refs.get(sl, set())
            lo = runstart.get(sl, sl)
            idx = set()
            i = bisect.bisect_left(refaddrs, lo)
            while i < len(refaddrs) and refaddrs[i] <= sl:
                idx |= refs[refaddrs[i]]
                i += 1
            if exact:
                ex += 1
            if idx:
                ix += 1
            profs = sorted({p for f in idx for p in bound[f]})
            rows.append((sl, tg, cls, ','.join(profs) or '-', ' '.join('%08x' % f for f in sorted(exact)) or '-',
                         ' '.join('%08x' % f for f in sorted(idx)) or '-'))
        summary[cls] = (len(table), ex, ix)
    with open(OUT, 'w', encoding='utf-8', newline='\n') as fo:
        fo.write('slot\ttarget\tclass\tprofile\texact_by\tindexed_by\n')
        for r in rows:
            fo.write('0x%08x\t0x%08x\t%s\t%s\t%s\t%s\n' % r)
    print('bound functions (bind/reuse) raceload+raceframe: %d, not in pc_funcs (not disassembled): %d'
          % (len(bound), len(nodis)))
    for cls, (n, ex, ix) in summary.items():
        print('%-10s slots %4d: read by a bound function exact %d, exact or indexed (run base at or below the slot) %d'
              % (cls, n, ex, ix))
    print('wrote', OUT)


if __name__ == '__main__':
    main()
