#!/usr/bin/env python3
"""Run TinyCC's open, load_data and close paths against a guest ELF object."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE / 'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']


def check(work, bin_dir, require_upstream):
    files = suite['fixture_manifest'](suite['builder'], ROOT / 'user/desktop-manifest.json')
    source = suite['REFERENCE'] / 'source'
    original = all((source / unit).is_file() for unit in ('libtcc.c', 'tccelf.c'))
    if not require_upstream and not original:
        source = ROOT / 'user/ktcc/source'
    code = (source / 'libtcc.c').read_text()
    begin = code.index('ST_FUNC void tcc_close(void)')
    end = code.index('/* compile the C file opened', begin)
    helpers = code[begin:end]
    if original:
        elf = (source / 'tccelf.c').read_text()
        begin = elf.index('static void *load_data(')
        helpers += elf[begin:elf.index('typedef struct SectionMergeInfo', begin)]
    else:
        # The SDK omits the original ELF reader. Keep its seek/read sequence.
        helpers += """
static void *load_data(int fd, unsigned long file_offset, unsigned long size) {
    void *data = tcc_malloc(size);
    lseek(fd, file_offset, SEEK_SET);
    read(fd, data, size);
    return data;
}
"""
    (work / 'original.h').write_text(helpers)
    extra = {p: files[p] for p in (SDK + 'LIB/LIBC.A', SDK + 'LIB/LIBNETWORK.A')}
    extra.update({'/CRT.O': files[SDK + 'LIB/CRT0.O'], '/D.C': HERE / 'ktcc-descriptors.c',
                  '/ORIGINAL.H': work / 'original.h', '/tree/keep': work / 'original.h'})
    commands = ['-Werror -c /d.c -o /d.o', '-o /d.bin /d.o', '!/d.bin',
                '-nostdlib /crt.o /d.o -lnetwork -lc -o /a.bin', '!/a.bin']
    results = suite['run_batch'](work, bin_dir, extra, commands)
    for cmd, (status, output) in zip(commands, results, strict=True):
        assert status == 0, (cmd, status, output[:600])
        if cmd.startswith('!'):
            assert b'descriptors OK' in output, output
    fs = suite['fat']['Fat32']((work / 'disk.img').read_bytes(), long_names=True)
    assert fs.read('/tree/Long Ж file.bin') == b'ABC\0!'
    assert fs.read('/D.O').startswith(b'\x7fELF')
    assert not {'SCRATCH', 'MISSING.TXT', 'GONE'} & {e.name.upper() for e in fs.readdir('/')}
    print('PASS KTCC', 'original' if original else 'SDK', 'object reader, seek, append, truncate,',
          'stdio ownership, independent sockets and pipes, implicit and static libc')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--require-upstream', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='ktcc-descriptors-') as folder:
        check(Path(folder), args.bin_dir.resolve(), args.require_upstream)
