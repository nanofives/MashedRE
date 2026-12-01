import sys, os, itertools, tempfile, pathlib, io, contextlib, multiprocessing as mp
sys.path.insert(0, r"C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\RACE-LOAD-SRC-00567350\re\tools\match")
S = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, S)
import gen7350 as G

def score(args):
    import match
    src = G.build(*args)
    fd, p = tempfile.mkstemp(suffix=".c", dir=os.path.join(S, "tmp")); os.close(fd)
    pathlib.Path(p).write_text(src)
    try:
        with contextlib.redirect_stdout(io.StringIO()):
            r = match.compare(pathlib.Path(p), "", False, None, quiet=True)[0]
        return (r["acc"], r["regs"], r["ops"], args)
    except SystemExit as e:
        return (-1, 0, 0, args)
    finally:
        os.unlink(p)

if __name__ == "__main__":
    os.makedirs(os.path.join(S, "tmp"), exist_ok=True)
    cands = G.candidates(sys.argv[1:])
    print(len(cands), "candidates", flush=True)
    with mp.Pool(12) as pool:
        res = []
        for i, r in enumerate(pool.imap_unordered(score, cands, chunksize=4)):
            res.append(r)
            if (i + 1) % 500 == 0: print(i + 1, max(res)[:3], flush=True)
    res.sort(key=lambda r: (r[0], r[1], r[2]), reverse=True)
    for r in res[:10]:
        print(f"{100*r[0]:.1f} {100*r[1]:.1f} {100*r[2]:.1f} {r[3]}")
