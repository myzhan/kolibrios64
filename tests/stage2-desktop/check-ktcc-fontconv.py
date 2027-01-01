#!/usr/bin/env python3
"""Build the original font converter twice and compare real Menuet font sheets."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']
SOURCE = SDK+'FONTCONV/'
RECIPE = SDK+'BUILD/FONTCONV.RSP'
BOOTSTRAP = SDK+'BUILD/TINYCC.RSP'
NATIVE = '/PROGRAMS/FONTCONV.BIN'


def encode(data, width):
    # The first line of each glyph holds metadata. Bits run from the
    # leftmost pixel in bit 0 to the rightmost at bit 4 or bit 6.
    lines = data.splitlines()
    assert len(lines) == 2560
    assert all(len(line) == width+1 and line.endswith(b'I') for line in lines)
    output = bytearray()
    for start in range(0, len(lines), 10):
        if width == 7:
            advance = lines[start][6:7]
            output.append(8 if advance == b' ' else 1+int(advance))
        for line in lines[start+1:start+10]:
            output.append(int(''.join('0' if pixel == 32 else '1' for pixel in line[-2::-1]), 2))
    return bytes(output)


def check(work, bin_dir, installed_only=False):
    manifest = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    files = {p.upper(): f for p, f in manifest.items()}
    extra = {p: f for p, f in files.items() if p.startswith(SDK+'TINYCC/') or
             p in (NATIVE, RECIPE, BOOTSTRAP, SDK+'LIB/LIBC.A')}
    for name in ('convert.c', 'char.txt', 'char2.txt', 'k64.h'):
        path = SOURCE+name.upper()
        extra[path] = files[path]
        folder = 'k64' if name == 'k64.h' else 'upstream'
        assert Path(files[path]).read_bytes() == (ROOT/'user/font_conv'/folder/name).read_bytes()

    mono, variable = SOURCE+'CHAR.TXT', SOURCE+'CHAR2.TXT'
    sheets = {p: Path(extra[p]).read_bytes() for p in (mono, variable)}
    assert sheets[mono].count(b'\r\n') == 2560
    assert sheets[variable].count(b'\r\n') == 2559 and sheets[variable].endswith(b'I')
    examples = {mono: 5, variable: 7}
    # LF-only variants exercise the opposite final-newline cases and all
    # eight advances. Keep the original sheets immutable on the volume.
    lines = sheets[variable].splitlines()
    for glyph in range(256):
        lines[glyph*10] = lines[glyph*10][:6]+str(glyph%8).encode()+b'I'
    examples['/new width.txt'] = 7
    examples['/mono.txt'] = 5
    examples['/mixed.txt'] = 7
    inputs = {
        '/new width.txt': b'\n'.join(lines)+b'\n',
        '/mono.txt': b'\n'.join(sheets[mono].splitlines()),
        '/mixed.txt': sheets[variable].replace(b'\r\n', b'\n', 1)+b'\r\n',
        '/short.txt': sheets[mono][:66*80],
        '/bad.txt': b'000  I\n   I\n',
        '/control.txt': b'000  I\n   \t I\n',
        '/long.txt': b'000  I\n'+b'*'*14+b'I\n',
        '/advance.txt': sheets[variable][:6]+b'8'+sheets[variable][7:],
        '/first.txt': b'\x01'+sheets[mono][1:],
        '/mark.txt': sheets[mono][:-3]+b'X\r\n',
        '/barecr.txt': sheets[variable]+b'\r',
        '/extra.txt': sheets[mono]+b'\n',
        '/huge.txt': sheets[variable]+b'\r\nI',
    }
    # Split a CRLF pair across two 4 KiB input buffers.
    assert inputs['/mixed.txt'][12287:12289] == b'\r\n'
    for i, (path, data) in enumerate(inputs.items()):
        f = work/f'input{i}'
        f.write_bytes(data)
        extra[path] = f
    sheets.update(inputs)
    # Direct launches convert both sheets relative to the executable.
    # A malformed second sheet must leave both output names untouched.
    for folder, second in (('/Fonts', variable), ('/Broken', '/barecr.txt')):
        extra[folder+'/fontconv.bin'] = extra[NATIVE]
        extra[folder+'/char.txt'] = extra[mono]
        extra[folder+'/char2.txt'] = extra[second]
    expected = {p: encode(sheets[p], width) for p, width in examples.items()}
    assert len(expected[mono]) == 2304 and len(expected[variable]) == 2560
    assert expected[mono][65*9:66*9] == bytes.fromhex('040a11111f11110000')
    assert expected[variable][65*10:66*10] == bytes.fromhex('080814227f4141410000')

    # Only KTCC builds /seed. The original TinyCC driver then builds its
    # next generation, which compiles the very same FontConv response file.
    cases = [] if installed_only else [
        ('@'+RECIPE.lower()+' -MD -o /font', 0, b'TCC: /font'),
        ('@'+BOOTSTRAP.lower()+' -o /seed', 0, b'TCC: /seed'),
        ('!/seed @'+BOOTSTRAP.lower()+' -o /cc', 0, b''),
        ('!/cc -v', 0, b'0.9.26 (x86-64'),
        ('!/cc @'+RECIPE.lower()+' -MD -o /tiny', 0, b''),
        # Independently exercise default freopen("rt") without even the
        # private buffering header. The original variable sheet ends at EOF.
        ('-Werror -run '+SOURCE.lower()+'convert.c '+variable+' /raw.mt -1', 0, b''),
    ]
    outputs = {} if installed_only else {'/raw.mt': expected[variable]}
    cases.extend([('!/Fonts/fontconv.bin', 0, b''), ('!/Broken/fontconv.bin', 1, b'')])
    outputs.update({'/Fonts/char.mt': expected[mono], '/Fonts/char2.mt': expected[variable]})
    compiled = () if installed_only else ('/font', '/tiny')
    for i, exe in enumerate((*compiled, NATIVE)):
        for index, (path, width) in enumerate(examples.items()):
            dest = f'/font {i} {index}.mt'
            outputs[dest] = expected[path]
            cases.append((f'!{exe} "{path}" "{dest}" -{int(width == 7)}', 0, b''))
        if exe == NATIVE:
            cases.extend([
                (f'!{exe} /mono.txt /unused.mt -2', 1, b'Usage: fontconv'),
                (f'!{exe} "/mono.txt /unused.mt -0', 1, b'Usage: fontconv'),
                (f'!{exe} /mono.txt /unused.mt -0 extra', 1, b'Usage: fontconv'),
                (f'!{exe} /missing /unused.mt -0', 2, b''),
                (f'!{exe} /mono.txt /absent/dest.mt -0', 2, b''),
                (f'!{exe} {variable} /unused.mt -0', 3, b''),
            ])
            for stem in ('short', 'bad', 'control', 'long', 'first', 'mark', 'extra',
                         'advance', 'barecr', 'huge'):
                flag = int(stem in ('advance', 'barecr', 'huge'))
                cases.append((f'!{exe} /{stem}.txt /Fonts/char.mt -{flag}', 3, b''))
            continue
        # The C original reports errors via vfprintf(stderr,...) after
        # redirecting the input and output streams. The first 66 complete
        # glyphs (including 'A') must be flushed even on exit(3).
        cases.extend([
            (f'!{exe}', 1, b'Converts font bitmaps'),
            (f'!{exe} /mono.txt /unused.mt -2', 1, b'Usage:'),
            (f'!{exe} /missing /unused.mt -0', 2, b'unable to open /missing for reading'),
            (f'!{exe} /mono.txt /absent/dest.mt -0', 2, b'for writing'),
            (f'!{exe} {variable} /bad.mt -0', 3, b'mono font width'),
            (f'!{exe} /bad.txt /bad.mt -0', 3, b'line 2: length of line'),
            (f'!{exe} /control.txt /bad.mt -0', 3, b'line 2: non printable'),
            (f'!{exe} /long.txt /bad.mt -0', 3, b'no newline character'),
            (f'!{exe} /short.txt /partial{i}.mt -0', 3, b'could not read line'),
        ])
        outputs[f'/partial{i}.mt'] = expected[mono][:66*9]
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _, _ in cases], memory=384)
    for (cmd, code, marker), (status, log) in zip(cases, results, strict=True):
        assert code == status and marker in log, (cmd, status, log[-700:])
        if not code and cmd.endswith(('-0', '-1')):
            assert log == b'', (cmd, log[:100])
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    for stem in compiled:
        binary = fs.read(stem)
        assert binary.startswith(b'K64APP01') and binary != fs.read(NATIVE)
        deps = fs.read(stem+'.d').upper()
        for name in ('CONVERT.C', 'K64.H'):
            assert (SOURCE+name).encode() in deps, (name, deps)
        if stem == '/font':
            assert RECIPE.encode() in deps
        print('PASS', stem, '@fontconv.rsp', len(binary), 'bytes')
    for path, data in outputs.items():
        assert fs.read(path) == data, path
    for path, data in sheets.items():
        assert fs.read(path) == data, path
    assert 'UNUSED.MT' not in {f.name.upper() for f in fs.root()}
    assert not any(f.name.upper().endswith('.MT') for f in fs.readdir('/Broken'))
    print('PASS installed FontConv dual sheets, strict widths and delimiters, atomic validation')
    if installed_only:
        return
    print('PASS KTCC, self-hosted TinyCC and installed FontConv, 256 glyphs, 2304/2560 bytes each')
    print('PASS direct -run, all advances, split CRLF, LF, no final newline, quoted paths and errors 1/2/3')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--installed-only', action='store_true', help='only exercise the installed converter')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-fontconv.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.installed_only)
