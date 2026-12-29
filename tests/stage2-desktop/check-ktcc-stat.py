#!/usr/bin/env python3
"""Use TinyCC's own file metadata helpers under both KTCC link modes."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE / 'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']


def check(work, bin_dir, require_upstream):
    files = suite['fixture_manifest'](suite['builder'], ROOT / 'user/desktop-manifest.json')
    source = suite['REFERENCE'] / 'source/libtcc.c'
    original = source.is_file()
    if not original and not require_upstream:
        source = ROOT / 'user/ktcc/source/libtcc.c'
    text = source.read_text()
    start = text.index('#ifndef _WIN32\ntypedef struct stat')
    stop = text.index('static void\ntcc_normalize_inc_dirs_aux', start)
    # The standalone SDK copy marks the same helpers ST_FUNC.
    (work / 'info.h').write_text('#define ST_FUNC static\n' + text[start:stop])
    data = work / 'data.bin'
    data.write_bytes(b'123456789')
    extra = {SDK + 'LIB/LIBC.A': files[SDK + 'LIB/LIBC.A'], '/CRT.O': files[SDK + 'LIB/CRT0.O'],
             '/S.C': HERE / 'ktcc-stat.c', '/INFO.H': work / 'info.h',
             '/Tree/stamp.bin': data, '/Tree/Long Ж name.txt': data, '/Tree/sub/A': data}
    commands = ['-Werror -c /s.c -o /s.o', '-o /i.bin /s.o', '!/i.bin',
                '-nostdlib /crt.o /s.o -lc -o /a.bin', '!/a.bin']
    results = suite['run_batch'](work, bin_dir, extra, commands)
    for cmd, (status, output) in zip(commands, results, strict=True):
        assert status == 0, (cmd, status, output[:600])
        if cmd.startswith('!'):
            assert b'stat OK' in output, output
    fs = suite['fat']['Fat32']((work / 'disk.img').read_bytes(), long_names=True)
    assert fs.read('/TREE/STAMP.BIN') == data.read_bytes()
    print('PASS KTCC', 'original' if original else 'SDK', 'libtcc file helpers, UTF-8 enumeration,',
          'attributes, post-2038 dates, errors and -nostdlib -lc')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--require-upstream', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='ktcc-stat-') as folder:
        check(Path(folder), args.bin_dir.resolve(), args.require_upstream)
