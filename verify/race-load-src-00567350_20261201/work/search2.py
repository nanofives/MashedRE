import sys, os, tempfile, pathlib, io, contextlib, importlib, multiprocessing as mp
sys.path.insert(0, r"C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\RACE-LOAD-SRC-00567350\re\tools\match")
S = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, S)
MOD, FN = sys.argv[1], sys.argv[2]


def score(args):
    import match
    G = importlib.import_module(MOD)
    src = getattr(G, FN)(*args)
    fd, p = tempfile.mkstemp(suffix=".c", dir=os.path.join(S, "tmp")); os.close(fd)
    pathlib.Path(p).write_text(src)
    try:
        with contextlib.redirect_stdout(io.StringIO()):
            r = match.compare(pathlib.Path(p), "", False, None, quiet=True)[0]
        return (r["acc"], r["regs"], r["ops"], args)
    except SystemExit:
        return (-1, 0, 0, args)
    finally:
        os.unlink(p)


if __name__ == "__main__":
    os.makedirs(os.path.join(S, "tmp"), exist_ok=True)
    G = importlib.import_module(MOD)
    cands = G.candidates(sys.argv[3:])
    print(len(cands), "candidates", flush=True)
    with mp.Pool(12) as pool:
        res = list(pool.imap_unordered(score, cands, chunksize=2))
    res.sort(key=lambda r: (r[0], r[1], r[2]), reverse=True)
    for r in res[:8]:
        print(f"{100*r[0]:.1f} {100*r[1]:.1f} {100*r[2]:.1f} {r[3]}", flush=True)
