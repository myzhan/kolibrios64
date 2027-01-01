#!/usr/bin/env python3
"""Compile the native C interpreter shared by Shell and CMD for fasm2."""
import argparse
from pathlib import Path
import re
import shutil
import sys
import tempfile

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1]/'tools'))
from native_fasm import compile_c, fasm_source


def stock_sources(work):
    stock = HERE/'upstream'
    shell = (stock/'shell.c').read_text()
    (work/'stock-trim.h').write_text(shell[shell.index('int iswhite('):shell.index('// entry point')])

    # Convert the original kfetch printf format into read-only C strings.
    # Its six pairs of %s arguments are labels followed by live data. The
    # native formatting functions already include the K64 system name.
    fetch = (stock/'cmd/cmd_kfetch.c').read_text().split('    printf(', 1)[1]
    rows = re.findall(r'^\s*"([^"]+)\\n\\r",?$', fetch, re.M)
    labels = re.findall(r'"([^"]+)", str_(\w+)', fetch)
    if len(rows) != 21 or [var for _, var in labels] != [
            'os_version', 'krn_abi', 'uptime', 'resolution', 'cpu_info', 'meminfo']:
        raise ValueError('Review original kfetch layout')
    callbacks = iter(zip(labels, ('format_os', 'format_native_abi', 'format_fetch_uptime',
                                 'format_resolution', 'format_cpu_vendor', 'format_fetch_memory')))
    table = ['static const ShellFetchRow fetch_rows[] = {']
    for row in rows:
        row = row.replace('%%', '%')
        if row.endswith('%s%s'):
            (label, _), callback = next(callbacks)
            row = row[:-4] + label.removesuffix('KolibriOS ')
        else:
            callback = '0'
            row += r'\n'
        table.append(f'    {{"{row}", {callback}}},')
    if next(callbacks, None):
        raise ValueError('Missing original kfetch rows')
    (work/'stock-kfetch.h').write_text('\n'.join(table+['};', '']))

    # Keep each stock builtin represented even though K64 extends the
    # syntax and help, for example run -c and the echo redirections.
    original = (stock/'locale/eng/globals.h').read_text().split('};', 1)[0]
    names = set(re.findall(r'\{"(\w+)"', original))
    native = re.findall(r'\{"([@a-z]+)", shell_', (work/'commands.c').read_text())
    if len(names) != 31 or names - set(native) or len(set(native)) != len(native):
        raise ValueError('Review Shell command coverage against upstream')


def generate(clang):
    with tempfile.TemporaryDirectory(prefix='k64-shell.') as directory:
        work = Path(directory)
        for name in ('shell.c', 'path.c', 'echo.c', 'script.c', 'process.c', 'list.c',
                     'program.c', 'files.c', 'system.c', 'commands.c'):
            (work/name).write_bytes((HERE/name).read_bytes())
        stock_sources(work)
        asm = compile_c(work/'shell.c', clang, extra_flags=('-Wall', '-Wextra', '-Werror'))
    # The CMD child flag occupies the first byte after the common workspace.
    source = fasm_source(asm, 'shell', '(shell_common_end + 16) and -16', literal_chunk=64)
    return source.removesuffix('end virtual\n') + 'assert $ <= 0x1007ef000\nend virtual\n'


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    default = shutil.which('clang-18') or shutil.which('clang-18', path='/opt/homebrew/opt/llvm@18/bin')
    parser.add_argument('--clang', default=default or 'clang')
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    output = HERE/'native.inc'
    code = generate(args.clang)
    if args.check:
        if not output.is_file() or output.read_text() != code:
            raise SystemExit('Regenerate user/shell/native.inc using build-native.py')
    else:
        output.write_text(code)
