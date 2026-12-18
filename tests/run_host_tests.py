"""Requires a host C compiler, not ESP-IDF. Does not render LVGL."""
import os,pathlib,subprocess,tempfile
root=pathlib.Path(__file__).resolve().parents[1]
with tempfile.TemporaryDirectory() as work:
 exe=pathlib.Path(work)/"test_demo"
 subprocess.run([os.environ.get("CC","cc"),"-std=c11","-Wall","-Wextra","-Werror","-Wno-unused-parameter","-I",str(root/"tests/stubs"),str(root/"tests/test_demo.c"),"-lm","-o",str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
