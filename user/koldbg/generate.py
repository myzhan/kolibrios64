"""Generate KolDbg, including the upstream command lexicon and captions."""
import json
import os
from pathlib import Path
import re
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

upstream = here.parents[2] / 'kolibrios/programs/develop/koldbg'
commands = (upstream / 'cmdhist.inc').read_text(encoding='latin1')
captions = (upstream / 'koldbg.asm').read_text(encoding='latin1')
with tempfile.TemporaryDirectory() as tmp:
    source = Path(shutil.copy(here / 'koldbg.c', tmp))
    header = source.with_name('original.h')
    with header.open('w') as stream:
        for name, value in re.findall(r"^(a\w+)\s+db\s+\d+,'([^']+)',0", commands, re.M):
            print(f'#define {name} {json.dumps(value)}', file=stream)
        for name in ('aAlreadyLoaded', 'NeedDebuggee', 'TerminatedMsg', 'aSuspended',
                     'LoadSuccMsg', 'aRunningErr', 'aDuplicateBreakpoint',
                     'aBreakpointLimitExceeded', 'aInvalidBreak'):
            value = re.search(r"^" + name + r"\s+db\s+'([^']+)'", captions, re.M)[1]
            print(f'#define {name} {json.dumps(value)}', file=stream)
    assembly = compile_c(source, os.getenv('CLANG', 'clang'),
                         extra_flags=('-I', str(here.parent / 'mtdbg'), '-Wall', '-Werror'))
    (here / 'native.inc').write_text(fasm_source(assembly, 'kdbg', 'koldbg_bss'))
