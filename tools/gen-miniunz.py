#!/usr/bin/env python3
"""Build the original MiniUnz listing and dispatch loops with the K64 Unz backend."""
import argparse
from pathlib import Path
import shutil
import tempfile

from native_fasm import compile_c, fasm_source

ROOT = Path(__file__).resolve().parents[1]
APP = ROOT/'user/miniunz'
ZIP = ROOT/'user/minizip'


def once(text, old, new):
    if text.count(old) != 1:
        raise ValueError('Unexpected MiniUnz source near '+old)
    return text.replace(old, new)


def compile_driver(clang):
    # Retain the original structs instead of re-declaring the fields in
    # driver.c. The native archive handle indexes the shared Unz table.
    header = (ZIP/'upstream/unzip.h').read_text()
    types = header[:header.index('#ifndef _unz_H')]
    types += header[header.index('#define UNZ_OK'):header.index('extern int ZEXPORT')]
    source = (ZIP/'upstream/miniunz.c').read_text()
    # Replace host filesystem I/O at the single-member boundary. The
    # original outer loops still own iteration, selection and status.
    flows = source[:source.index('#include <stdio.h>')]
    flows += source[source.index('#define CASESENSITIVITY'):source.index('#define WRITEBUFFERSIZE')]
    flows += source[source.index('int do_list('):source.index('int do_extract_currentfile(')]
    flows += source[source.index('int do_extract('):source.index('int main(')]
    flows = once(flows, 'char filename_inzip[256]', 'char filename_inzip[PATH_BYTES]')
    flows = once(flows, 'printf("%7lu', 'list_row("%7lu')
    with tempfile.TemporaryDirectory() as folder:
        work = Path(folder)
        (work/'archive-info.h').write_text('#define Z_ERRNO (-1)\n'+types)
        (work/'upstream-flows.inc').write_text(flows)
        shutil.copyfile(ZIP/'zip-cli.h', work/'zip-cli.h')
        src = Path(shutil.copyfile(APP/'driver.c', work/'driver.c'))
        asm = compile_c(src, clang, extra_flags=('-std=c11', '-Werror', '-Wno-deprecated-non-prototype'))
    generated = fasm_source(asm, 'mini_driver', 'ZIP_CLI_BSS')
    # Both the existing options code and the driver must remain free of
    # private BSS. Unz provides the per-process state to both units.
    for text in (generated, (APP/'core.inc').read_text()):
        if 'rb ' in text.split('virtual at ZIP_CLI_BSS\n', 1)[1]:
            raise ValueError('Allocate separate storage for MiniUnz C globals')
    return '; MiniUnz 1.01e by Gilles Vollant, adapted by tools/gen-miniunz.py\n'+generated


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    generated = compile_driver(args.clang)
    target = APP/'driver.inc'
    if args.check:
        if target.read_text() != generated:
            raise SystemExit('Regenerate user/miniunz/driver.inc with tools/gen-miniunz.py')
    else:
        target.write_text(generated)
