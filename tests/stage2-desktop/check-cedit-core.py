#!/usr/bin/env python3
"""Check the assembled CEdit document and block procedures without a desktop."""
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
EDITOR = ROOT / 'user/cedit'


def check(work):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    source = work / 'core.asm'
    binary = work / 'core.bin'
    source.write_text('use64\norg 0\ndd cedit_document,cedit_navigate,cedit_codec,cedit_edit_block,cedit_context,cedit_search\n'
                      + (EDITOR / 'document-core.inc').read_text() + '\n'
                      + (EDITOR / 'blocks.inc').read_text())
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", source, binary],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    # Link only the two relocatable OB07 components as read-only text,
    # with the same AMD64 System V calling convention as the desktop.
    apple = sys.platform == 'darwin'
    arch = ['-arch', 'x86_64'] if apple else ['-m64']
    symbol = '_cedit_core' if apple else 'cedit_core'
    bridge = work / 'core.s'
    bridge.write_text(f'.text\n.p2align 4\n.globl {symbol}\n{symbol}:\n.incbin "core.bin"\n'
                      + ('' if apple else '.section .note.GNU-stack,"",@progbits\n'))
    unit = work / 'cedit-core'
    subprocess.run([os.environ.get('CC', 'cc'), *arch, '-O2', '-std=c11', '-Wall', '-Wextra', '-Werror',
                    HERE / 'cedit-core.c', bridge, '-o', unit], cwd=work, check=True)
    # Exercise the actual files used by check-open-paths.py and
    # check-doc-tools-paths.py, including the original FASM manual.
    # Compute expectations without interpreting legacy encodings.
    fixtures = []
    for source in ('bcc_lib/binclock.c', 'loggroups/loggroups.asm',
                   'docpack/sysfuncs.txt', 'webview/guide/fasm.txt'):
        path = ROOT/'user'/source
        data = path.read_bytes()
        expected = re.sub(rb'[ \t]+(?=[\r\n]|\Z)', b'', data)
        reference = work/(path.name + '.trimmed')
        reference.write_bytes(expected)
        fixtures.extend((path, reference))
    subprocess.run([unit, *fixtures], check=True)


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(prefix='cedit-core-') as d:
        check(Path(d).resolve())
