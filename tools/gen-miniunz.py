#!/usr/bin/env python3
"""Compile MiniUnz dispatch, member paths and ZIP header readers for K64."""
import argparse
from pathlib import Path
import shutil
import subprocess
import tempfile

from native_fasm import compile_c, fasm_source

ROOT = Path(__file__).resolve().parents[1]
APP = ROOT/'user/miniunz'
ZIP = ROOT/'user/minizip'


def once(text, old, new):
    if text.count(old) != 1:
        raise ValueError('Unexpected MiniUnz source near '+old)
    return text.replace(old, new)


def directory_reader(source):
    def routines(first, following):
        start = source.index(first)
        stop = source.index(following, start)
        return source[start:source.rindex('}', start, stop)+1]

    # Feed the original byte readers from a bounded fixed-size record. The
    # upstream 1.01e open code is classic ZIP only. K64 resolves ZIP64 and
    # validates every variable-length span before it is read.
    parts = [
        source[:source.index('/* Decryption')],
        source[source.index('#define SIZECENTRALDIRITEM'):source.index('const char unz_copyright')],
        routines('local int unzlocal_getByte OF', '#ifdef  CASESENSITIVITYDEFAULT_NO'),
        routines('local void unzlocal_DosDateToTmuDate', 'extern int ZEXPORT unzGetCurrentFileInfo'),
        routines('extern int ZEXPORT unzGoToFirstFile', '  Try locate the file'),
        routines('local int unzlocal_CheckCurrentFileCoherencyHeader',
                 'extern int ZEXPORT unzOpenCurrentFile3'),
    ]
    reader = '\n'.join(parts)
    for name in ('First', 'Next'):
        reader = once(reader, 'extern int ZEXPORT unzGoTo'+name+'File', 'static int central_'+name.lower())
    # The classic check still compares all ordinary sizes. K64 resolves
    # each ZIP64 sentinel and checks its full value in check_local().
    for size in ('compressed_size', 'uncompressed_size'):
        test = '(uData!=s->cur_file_info.'+size+')'
        reader = once(reader, test, '(uData!=UINT32_MAX && '+test+')')
    reader = once(reader, 'local int unzlocal_CheckCurrentFileCoherencyHeader',
                  'local __attribute__((noinline)) int unzlocal_CheckCurrentFileCoherencyHeader')
    # In the upstream short/long readers a failed getByte still contributes
    # its temporary byte to an unused partial result. Define it on failure.
    return once(reader, 'unsigned char c;\n    int err = (int)ZREAD',
                'unsigned char c;\n    *pi = 0;\n    int err = (int)ZREAD')


def compile_driver(clang):
    # Retain the original structs instead of re-declaring the fields in
    # driver.c. The native archive handle indexes the shared Unz table.
    header = (ZIP/'upstream/unzip.h').read_text()
    types = header[:header.index('#ifndef _unz_H')]
    types += header[header.index('#define UNZ_OK'):header.index('extern int ZEXPORT')]
    backend = (ZIP/'upstream/unzip.c').read_text()
    types += backend[backend.index('typedef struct unz_file_info_internal_s'):
                     backend.index('/* file_in_zip_read_info_s')]
    source = (ZIP/'upstream/miniunz.c').read_text()
    # Patch only the member routine and its directory helper. The original
    # loops still own iteration, selection, basename handling and status.
    members = source[source.index('int makedir ('):source.index('void do_banner()')]
    members += source[source.index('int do_extract_currentfile('):source.index('int do_extract(')]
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
        (work/'upstream-members.inc').write_text(members)
        subprocess.run(['patch', '-s', '-f', '-F', '0', 'upstream-members.inc'], cwd=work,
                       input=(APP/'member.patch').read_bytes(), check=True)
        table = ','.join(str(ord(c)) for c in bytes(range(128, 256)).decode('cp437'))
        (work/'cp437.inc').write_text('static const uint16_t cp437[128]={'+table+'};\n')
        shutil.copyfile(APP/'extract.h', work/'extract.h')
        (work/'upstream-directory.inc').write_text(directory_reader(backend))
        shutil.copyfile(APP/'directory.h', work/'directory.h')
        shutil.copyfile(ZIP/'zip-cli.h', work/'zip-cli.h')
        src = Path(shutil.copyfile(APP/'driver.c', work/'driver.c'))
        asm = compile_c(src, clang, extra_flags=(
            '-std=c11', '-Werror', '-Wno-deprecated-non-prototype', '-Wno-dangling-else'))
    generated = fasm_source(asm, 'mini_driver', 'ZIP_CLI_BSS')
    # Both the existing options code and the driver must remain free of
    # private BSS. miniunz.asm provides per-process state to both units.
    for text in (generated, (APP/'core.inc').read_text()):
        if 'rb ' in text.split('virtual at ZIP_CLI_BSS\n', 1)[1]:
            raise ValueError('Allocate separate storage for MiniUnz C globals')
    # Keep the exact inflate_source_byte ABI and the same refill routine
    # as Unz, without linking the GUI extractor or its second parser.
    stream = (ROOT/'user/unz/extract.inc').read_text()
    stream = stream[stream.index('inflate_source_byte:'):]
    return ('; MiniUnz 1.01e by Gilles Vollant, adapted by tools/gen-miniunz.py\n'
            + generated + '\n; Shared input adapter from user/unz/extract.inc.\n' + stream)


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
