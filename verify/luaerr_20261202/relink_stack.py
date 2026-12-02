"""LUA-ERR-STDERR-IOB: relink an existing object build (another worktree's build/ddkobj objects and link_ddk.rsp, read
only) with this branch's ddkobj.do_link (the Lua stdio route), into a scratch out dir. No compile of the other tree.
    py -3.12 relink_stack.py <other worktree> <out dir>"""
import pathlib, shutil, sys
HERE = pathlib.Path(__file__).resolve()
sys.path.insert(0, str(HERE.parents[2] / "re" / "tools" / "ddkobj"))
import ddkobj as D  # noqa: E402
other, out = pathlib.Path(sys.argv[1]), pathlib.Path(sys.argv[2])
D.MOD = other / "mashedmod"
D.SRC = D.MOD / "src" / "mashed_re"
D.BUILD = D.MOD / "build"
out.mkdir(parents=True, exist_ok=True)
shutil.copy2(D.BUILD / "ddkobj" / "link_ddk.rsp", out / "link_ddk.rsp")
print("LUA_STDIO_SRC", D.LUA_STDIO_SRC)
sys.exit(D.do_link(out))
