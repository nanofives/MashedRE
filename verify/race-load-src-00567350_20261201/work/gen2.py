import itertools
T = {'a': 'ALIGN16(q * 8)', 'b': 'ALIGN16(k * 4)', 'c': 'ALIGN16(q * 16)', 'd': 'ALIGN16(n / 3 * 64)',
     'e': 'ALIGN16(m * 4)', 'f': 'ALIGN16(q2 * 4)', 'g': 'ALIGN16(q2 * 96)'}
DEST = ['p3[0]', 'p3[7]', 'p3[10]', 'p3[13]', 'p3[4]', 'p3[16]', 'p3[1]', 'p3[19]', 'p3[28]', 'p3[25]', 'p3[34]',
        'p3[37]', 'p2[0]', 'p2[3]']
GRP = 'gffeeeebaacccc'
TAIL = """  p3[9] = ALIGN16(q * 2);
  p3[12] = ALIGN16(q * 2);
  p3[15] = ALIGN16(m);
  p3[6] = ALIGN16(m);
  p3[18] = ALIGN16(m);
  p3[3] = ALIGN16(m);
  p3[21] = ALIGN16(k);
  p3[30] = ALIGN16(q);
  p3[27] = ALIGN16(q);
  p3[36] = ALIGN16(n);
  p3[39] = ALIGN16(n);
  p2[2] = ALIGN16(n);
  p2[5] = ALIGN16(n);"""


def build(vars_, assign_order, sum_terms, alloc_ops, pre_sum=None, uns=''):
    """vars_: dict name -> group letter. assign_order: names in assignment order.
    sum_terms: list of names (a name may repeat, 'X*2' allowed). alloc_ops: list of 14 (cmpvar, addvar)."""
    decls = ["  int q;", "  int q2;"] + [(f"  unsigned {v};" if vars_[v] in uns else f"  int {v};") for v in assign_order] + ["  int total;", "  int off;"]
    st = ["  q = n / 4;", "  q2 = q * 2;"]
    for v in assign_order:
        st.append(f"  {v} = {T[vars_[v]]};")
    st.append("  total = " + " + ".join(sum_terms) + ";")
    st.append("  ar->cur = ALIGN16(ar->cur);\n  *base = ar->cur;\n  ar->cur = ALIGN16(ar->cur + total);\n  off = 0;")
    for i, ((cv, av), d) in enumerate(zip(alloc_ops, DEST)):
        st.append(f"  {{ int ptr{i} = 0; if ({"(int)(off + "+cv+")" if vars_[cv] in uns else "off + "+cv} <= total) {{ ptr{i} = *base + off; off += {av}; }} {d} = ptr{i}; }}")
    st.append(TAIL)
    return ("// TOOLCHAIN rw9044\n// FLAGS: /O2 /Ob1 /G5\n"
            "typedef struct Arena7350 { int f0; int f4; int cur; } Arena7350;\n"
            "#define ALIGN16(x) (((x) + 0xf) & ~0xf)\n// MATCH: 0x00567350 FUN_00567350\n"
            "void FUN_00567350(Arena7350 *ar, int *p2, int *p3, int *base, int n, int m, int k)\n{\n"
            + "\n".join(decls) + "\n\n" + "\n".join(st) + "\n}\n")


BASEV = {'g0': 'g', 'f0': 'f', 'f1': 'f', 'c0': 'c', 'c1': 'c', 'c2': 'c', 'c3': 'c', 'c4': 'c', 'b0': 'b',
         'd0': 'd', 'd1': 'd', 'a0': 'a', 'a1': 'a', 'e0': 'e', 'e1': 'e', 'e2': 'e', 'e3': 'e'}
BASEA = ['g0', 'f0', 'f1', 'c0', 'c1', 'c2', 'c3', 'c4', 'b0', 'd0', 'd1', 'a0', 'a1', 'e0', 'e1', 'e2', 'e3']
BASES = ['c4', 'd0', 'd1', 'g0', 'f1', 'f0', 'e3', 'e2', 'e1', 'e0', 'b0', 'a1', 'a0', 'c3', 'c2', 'c1', 'c0']
OWN = ['g0', 'f0', 'f1', 'e0', 'e1', 'e2', 'e3', 'b0', 'a0', 'a1', 'c0', 'c1', 'c2', 'c3']


def candidates(argv):
    out = []
    mode = argv[0] if argv else 'c'
    if mode == 'grp':
        return candidates_grp(argv)
    if mode == 'uns':
        import itertools as it
        out = []
        for r in range(8):
            for comb in it.combinations('abcdefg', r):
                out.append(('oo', 'oo', 'oo', 'oo', None, ''.join(comb)))
        return out
    if mode == 'sumu':
        import itertools as it
        out = []
        for perm in it.permutations('abcdefg'):
            so = []
            for g in perm:
                so += list(reversed(GRPV[g]))
            out.append(('oo', 'oo', 'oo', 'oo', tuple(so), argv[1] if len(argv) > 1 else 'c'))
        return out
    if mode == 'ord':
        return candidates_ord(argv)
    if mode == 'c':
        # C allocs 10..13: cmp/add var each own or c0
        for bits in range(256):
            ops = [(f"s_{o}", f"s_{o}") for o in OWN]
            for j in range(4):
                i = 10 + j
                own = f"s_{OWN[i]}"
                cv = "s_c0" if bits >> (2 * j) & 1 else own
                av = "s_c0" if bits >> (2 * j + 1) & 1 else own
                ops[i] = (cv, av)
            out.append((tuple(ops),))
    return out


SHARED = {'g': 's_g0', 'f': 's_f0', 'e': 's_e0', 'b': 's_b0', 'a': 's_a0', 'c': 's_c0'}
PAT = ['oo', 'os', 'so', 'ss']


def grp_ops(pats):
    """pats: dict group -> pattern among oo/os/so/ss (cmp, add: own or shared)."""
    ops = []
    for o in OWN:
        g = o[0]
        own = f"s_{o}"
        p = pats.get(g, 'oo')
        ops.append((SHARED[g] if p[0] == 's' else own, SHARED[g] if p[1] == 's' else own))
    return ops


def candidates_grp(argv):
    out = []
    for pc in PAT:
        for pe in PAT:
            for pa in PAT:
                for pf in PAT:
                    out.append((pc, pe, pa, pf))
    return out


def build_grp(pc, pe, pa, pf, sumorder=None, uns='abcdefg'):
    vars_ = {f"s_{k}": v for k, v in BASEV.items()}
    ops = grp_ops({'c': pc, 'e': pe, 'a': pa, 'f': pf})
    return build(vars_, [f"s_{v}" for v in BASEA], [f"s_{v}" for v in (sumorder or BASES)], ops, uns=uns)


GRPV = {'a': ['a0', 'a1'], 'b': ['b0'], 'c': ['c0', 'c1', 'c2', 'c3', 'c4'], 'd': ['d0', 'd1'],
        'e': ['e0', 'e1', 'e2', 'e3'], 'f': ['f0', 'f1'], 'g': ['g0']}


def build_ord(gorder, pc='os', pe='oo'):
    vars_ = {f"s_{k}": v for k, v in BASEV.items()}
    ops = grp_ops({'c': pc, 'e': pe})
    assign = [f"s_{v}" for g in gorder for v in GRPV[g]]
    return build(vars_, assign, [f"s_{v}" for v in BASES], ops)


def candidates_ord(argv):
    return [(''.join(p), argv[1] if len(argv) > 1 else 'os') for p in itertools.permutations('abcdefg')]


def build_c(ops):
    vars_ = {f"s_{k}": v for k, v in BASEV.items()}
    return build(vars_, [f"s_{v}" for v in BASEA], [f"s_{v}" for v in BASES], list(ops))
