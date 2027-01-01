#!/usr/bin/env python3
"""Exercise SPHINX and native K64 code generation at the original C-- path."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']
CMM = '/KOLIBRIOS/DEVELOP/C--/C--'
ANSWER = b'\x6a\x2a\x58\xc3'


def check_coff(data, variable):
    machine, nsec, _, table, count, optional, _ = struct.unpack_from('<HHIIIHH', data)
    assert machine == 0x14c and optional == 0 and nsec == (3 if variable else 2)
    sections = {}
    for i in range(nsec):
        name, size, offset, rel, nrel = struct.unpack_from('<8s8xIII4xH', data, 20+40*i)
        sections[name.rstrip(b'\0')] = i+1, data[offset:offset+size], rel, nrel
    text, code, rel, nrel = sections[b'.text']
    strings = data[table+count*18:]
    assert struct.unpack_from('<I', strings)[0] == len(strings)
    symbols = {}
    i = 0
    while i < count:
        name, value, section, kind, storage, aux = struct.unpack_from('<8sIhHBB', data, table+i*18)
        if name.startswith(bytes(4)):
            start = struct.unpack_from('<I', name, 4)[0]
            assert 4 <= start < len(strings)
            name = strings[start:strings.index(0, start)]
        symbols[name.rstrip(b'\0')] = (i, value, section, kind, storage)
        i += 1+aux
    assert i == count and symbols[b'main'][1:] == (0, text, 32, 2)
    if variable:
        bss = sections[b'.bss'][0]
        assert symbols[b'verylongvariable'][1:] == (0, bss, 0, 2)
        assert nrel == 2
        for j, location in enumerate((2, 11)):
            assert struct.unpack_from('<IIH', data, rel+j*10) == (location, symbols[b'.bss'][0], 6)
    else:
        assert strings == b'\x04\0\0\0' and code == ANSWER and nrel == 0


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p:files[p] for p in (CMM, CMM+'.INI', '/PROGRAMS/CMM.BIN')}
    inputs = {
        '/d.c': 'dword main() { return 42; }\n',
        '/f.c': 'dword verylongvariable;\ndword main() { verylongvariable=512; return verylongvariable; }\n',
        '/i.c': '#include "value.h"\ndword main() { return answer; }\n',
        '/inc/value.h': '#define answer 42\n',
        '/bad.c': 'dword main() { return ; @ @ }\n',
    }
    for path, source in inputs.items():
        dest = work/Path(path).name
        dest.write_text(source)
        extra[path] = dest
    cases = [
        ('/B32 /OPATH=/out.bin /d.c', 0, b'4 bytes'),
        ('-b32 /ip=/inc -opath=/out.inc /i.c', 0, b'/inc/value.h'),
        ('-MEOS /OPATH=/out.me /d.c', 0, b'40 bytes'),
        ('/f.c /mEoS /OPATH=/out.var', 0, b'52 bytes'),
        ('/COFF /OPATH=/d.obj /d.c', 0, b'280 bytes'),
        ('-COFF -OPATH=/f.obj /f.c', 0, b'423 bytes'),
        ('/B32 /OPATH=/D.c /d.c', 9, b'Output aliases input'),
        ('/B32 /IP=/inc /OPATH=/inc/VALUE.h /i.c', 9, b'Output aliases input'),
        ('/B32 /OPATH=/out.bin /bad.c', 13, b'Errors:'),
        ('/B32 /OPATH=/out.bin /missing.c', 14, b'Unable to open file'),
        ('/B32 /OPATH /d.c', 6, b'bad command line option'),
        ('-Werror -o /native.bin /d.c', 0, b'C--: /native.bin'),
    ]
    commands = ['!'+CMM.lower()+' '+args for args, _, _ in cases]
    commands.append('!/programs/cmm.bin /OPATH=/alias.bin /d.c')
    results = suite['run_batch'](work, bin_dir, extra, commands, memory=256)
    for (args, rc, marker), (status, log) in zip(cases, results[:-1], strict=True):
        assert status == rc and marker in log, (args, status, log[:500])
        assert (b'SPHINX C-- Compiler' in log) == ('-Werror' not in args)
    assert results[-1][0] == 0 and b'C--: /alias.bin' in results[-1][1]
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    for path, source in inputs.items():
        assert fs.read(path) == source.encode()
    assert fs.read('/out.bin') == fs.read('/out.inc') == ANSWER
    for path in ('/out.me', '/out.var'):
        raw = fs.read(path)
        magic, version, entry, end, mem, stack = struct.unpack_from('<8s5I', raw)
        assert (magic, version, entry, end) == (b'MENUET01', 1, 36, len(raw))
        assert mem % 16 == 0 and mem-4 == stack > end
    assert fs.read('/out.me')[36:] == ANSWER
    addresses = fs.read('/out.var')
    assert struct.unpack_from('<I', addresses, 38)[0] == struct.unpack_from('<I', addresses, 47)[0] == 52
    check_coff(fs.read('/d.obj'), False)
    check_coff(fs.read('/f.obj'), True)
    native = fs.read('/native.bin')
    assert native.startswith(b'K64APP01') and native == fs.read('/alias.bin')
    assert struct.unpack_from('<Q', native, 24)[0] > 0xffffffff
    print('PASS', len(results), 'C-- commands, native x64, B32, MEOS, COFF symbols, relocations and input protection')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-sphinx.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
