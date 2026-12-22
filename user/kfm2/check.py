"""Compile KFM2 against a local mock filesystem. No VM, mounts or disk writes."""
import os
from pathlib import Path
import subprocess
import tempfile
from generate import manager_source, variant, HERE, KFM

with tempfile.TemporaryDirectory() as directory:
    tmp = Path(directory)
    (tmp / "backend.h").write_text(manager_source(HERE, variant()))
    subprocess.run([os.getenv("CLANG", "clang"), "-I"+directory, "-I"+str(KFM),
                    "-I"+str(HERE), "-O2", "-fsanitize=address,undefined",
                    "-fno-sanitize-recover=all", HERE / "check.c", "-o", tmp/"check"], check=True)
    subprocess.run([tmp/"check"], cwd=HERE, check=True)
