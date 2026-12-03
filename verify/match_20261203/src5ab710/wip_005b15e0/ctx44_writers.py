import pefile, capstone, bisect
pe=pefile.PE(r"C:/Users/maria/Desktop/Proyectos/Mashed/original/MASHED.exe.unpatched",fast_load=True)
rows=[l.split(',') for l in open(r"D:/MashedWT/RACE-TICK-SRC-005AB710/re/console/pc_funcs.csv").read().splitlines()[1:]]
ents=sorted((int(r[0],16),int(r[1],16),r[3]) for r in rows)
starts=[e[0] for e in ents]
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
# callee -> (arg index (1-based) that lands in +0x44, nargs)
spec={0x5ab090:(6,'FUN_005ab090'),0x5ab2f0:(5,'FUN_005ab2f0'),0x5ab190:(4,'FUN_005ab190'),0x5ab1c0:(3,'FUN_005ab1c0'),0x5ab340:(3,'FUN_005ab340')}
sites=[0x5b14e5,0x5b17ab,0x5b1824,0x5b184d,0x5b1929,0x5b1a7c,0x5b1ad0,0x5b1bae,0x5b1c0d,0x5b21db,0x5b2212,0x5b2e5d,0x5b2ee3,0x5b2f68,0x5b2fb5]
for s in sites:
    i=bisect.bisect_right(starts,s)-1; ent,end,name=ents[i]
    data=pe.get_data(ent-0x400000,end-ent+1)
    ins=list(md.disasm(data,ent))
    idx=[k for k,x in enumerate(ins) if x.address==s]
    if not idx: print(hex(s),'not on an insn boundary from',name); continue
    k=idx[0]; call=ins[k]; tgt=int(call.op_str,16)
    argi,cn=spec[tgt]
    pushes=[]; j=k-1; skip=0
    while j>=0 and len(pushes)<argi:
        x=ins[j]
        if x.mnemonic=='add' and x.op_str.startswith('esp, '): skip+=int(x.op_str.split(', ')[1],16)//4
        elif x.mnemonic=='push':
            if skip>0: skip-=1
            else: pushes.append((hex(x.address),x.op_str))
        elif x.mnemonic in ('ret','jmp'): break
        j-=1
    a=pushes[argi-1] if len(pushes)>=argi else None
    print(f"{hex(s)} in {name} -> {cn} arg{argi} (+0x44) = {a}")
