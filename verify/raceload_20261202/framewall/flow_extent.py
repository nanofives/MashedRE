# RACE-FRAME-WALL-00426030: flow-walk extent of a code address in MASHED.exe.unpatched (capstone), for the pc_funcs.csv
# row a CODEPTR_EXTRA.tsv target needs. Walks every reachable instruction from the entry: conditional and unconditional
# branches inside [entry, entry + 0x4000) are followed, calls fall through, ret ends a path, a jmp out of that window or an
# indirect jmp ends a path (tail call / table). Prints entry, body_end (last byte + 1), size, and whether the extent overlaps
# an existing re/console/pc_funcs.csv function.
#   py -3.12 flow_extent.py 0x00451280 [0x...]
import bisect, csv, os, sys
import capstone, pefile

W = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..'))
pe = pefile.PE(r'C:\Users\maria\Desktop\Proyectos\Mashed\original\MASHED.exe.unpatched', fast_load=True)
base = pe.OPTIONAL_HEADER.ImageBase
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
md.detail = True
funcs = sorted((int(r['entry'], 16), int(r['body_end'], 16)) for r in csv.DictReader(open(os.path.join(W, 're/console/pc_funcs.csv'))))
starts = [f[0] for f in funcs]
for a in sys.argv[1:]:
    e = int(a, 16)
    seen, todo, end = set(), [e], e
    while todo:
        pc = todo.pop()
        while pc not in seen:
            seen.add(pc)
            ins = next(md.disasm(pe.get_data(pc - base, 16), pc), None)
            if ins is None:
                break
            end = max(end, pc + ins.size)
            m = ins.mnemonic
            tgt = None
            if ins.operands and ins.operands[0].type == capstone.x86.X86_OP_IMM:
                tgt = ins.operands[0].imm
            if m in ('ret', 'retn', 'int3', 'hlt'):
                break
            if m == 'jmp':
                if tgt is not None and e <= tgt < e + 0x4000:
                    pc = tgt
                    continue
                break
            if m.startswith('j') and tgt is not None:
                if e <= tgt < e + 0x4000:
                    todo.append(tgt)
            pc = pc + ins.size
    i = bisect.bisect_right(starts, e) - 1
    ov = [hex(s) for s, t in funcs if s < end and t > e and s != e]
    print('0x%08x,0x%08x,%d,FUN_%08x\toverlaps %s' % (e, end, end - e, e, ov or 'none'))
