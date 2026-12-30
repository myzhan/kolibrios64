#!/usr/bin/env python3
"""Run the file-based Tiny BASIC 1.0.4 interpreter and all three output modes."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
Fat32 = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))['Fat32']


SAMPLES = {'l': 'lander', 'h': 'hammurabi', 'u': 'hurkle', 'm': 'mugwump',
           't': 'tictactoe', 'w': 'wumpus'}
PROGRAMS = ('a', 'b', 'n', 'e', *SAMPLES)


ORIGINAL = '/KOLIBRIOS/DEVELOP/TINYBASIC/TINYBASIC'
BRANCHES = b"""10 INPUT X,Y
20 PRINT "SECOND ",Y
30 IF X=1 THEN LET X=32767+1-1
40 IF X=2 THEN GOSUB 40
50 IF X=3 THEN GOTO 999
60 IF X=4 THEN RETURN
70 IF X=5 THEN PRINT 12/(Y+2)
80 IF X=6 THEN PRINT -Y
90 IF X=7 THEN PRINT Y/(-1)
100 IF X=8 THEN GOSUB 118+1
110 END
120 PRINT "OK ",Y*3-(-1)
130 RETURN
"""


def check_translations(work, bin_dir, files):
    """Compare the interpreter to the C backend in fresh console processes."""
    suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
    work.mkdir()
    extra = {ORIGINAL: files[ORIGINAL]}
    commands, streams, expected = [], [], []

    def add(cmd, status, text, stream=b''):
        commands.append(cmd)
        streams.append(stream)
        expected.append((status, text.encode()))

    def program(stem, source, options, cases):
        path = '/'+stem+'.bas'
        host = work/(stem+'.bas')
        host.write_bytes(source)
        extra[path.upper()] = host
        base = '!'+ORIGINAL+' '+options
        add(base+' -Oc '+path, 0, 'Saved '+path+'.c')
        add('-Werror '+path+'.c -o /'+stem+'.bin', 0, 'TCC: /'+stem+'.bin')
        for stream, status, output in cases:
            add(base+' '+path, status, output, stream)
            add('!/'+stem+'.bin', status, output, stream)

    branches = [(b'8-2\n', 0, 'SECOND -2\nOK -5\n')]
    for stream, status, message, label in (
            (b'1,-2\n', 15, 'Overflow', 30),
            (b'2,-2\n', 17, 'Too many gosubs', 40),
            (b'3,-2\n', 1, 'Invalid line number', 50),
            (b'4,-2\n', 13, 'RETURN without GOSUB', 60),
            (b'5,-2\n', 14, 'Divide by zero', 70),
            (b'6,-32768\n', 15, 'Overflow', 80),
            (b'7,-32768\n', 15, 'Overflow', 90),
            (b'8,32768\n', 15, 'Overflow', 10)):
        branches.append((stream, status, f'Runtime error: {message}, line label {label}\n'))
    program('branch', BRANCHES, '-n m -g 2', branches)
    # Label zero denotes the first unnumbered line. A repeated optional
    # label resolves to its first occurrence. Reaching EOF is successful.
    program('zero', b'10 GOTO 0\n20 END\nGOTO 30\n30 PRINT "FIRST"\n40 GOTO 50\n'
            b'30 PRINT "WRONG"\n50 PRINT "LAST"\n', '--line-numbers=optional',
            [(b'', 0, 'FIRST\nLAST\n')])
    program('exact', b'10 GOTO 11\n20 END\n', '-no',
            [(b'', 1, 'Runtime error: Invalid line number, line label 10\n')])
    program('implied', b'10 GOTO 12\nPRINT "BAD"\nPRINT "NEXT"\nEND\n', '-ni',
            [(b'', 0, 'NEXT\n')])
    program('source', b'REM sample\nPRINT 1/0\n', '-no',
            [(b'', 14, 'Runtime error: Divide by zero\n')])
    # Include a bundled upstream sample as an unmodified C translation.
    sample = '/KOLIBRIOS/DEVELOP/TINYBASIC/BAS/LANDER.BAS'
    extra[sample] = files[sample]
    add('!'+ORIGINAL+' --output=c '+sample, 0, 'Saved '+sample+'.c')
    add('-Werror '+sample+'.c -o /lander.bin', 0, 'TCC: /lander.bin')
    add('!/lander.bin', 1, 'Time:1 Alt:950 Velocity:50 Fuel:145 Thrust:5', b'5\n\x04')

    add('!/lander.bin', 0, 'You crashed!\nTime:20 Alt:0 Velocity:50 Fuel:50', b'5\n'*20)
    actual = suite['run_batch'](work, bin_dir, extra, commands, stdin=streams, memory=256)
    for cmd, (code, text), (status, output) in zip(commands, expected, actual, strict=True):
        output = output.replace(b'\r', b'')
        assert code == status and text in output, (cmd, code, text, status, output[:512])
        if cmd == '!/zero.bin':
            assert output == text, output
    print('PASS Tiny BASIC original path, C translations, computed labels, INPUT, GOSUB depth and runtime failures')


def answer(ui, value):
    for ch in value:
        ui.key({',': 'comma', '-': 'minus'}.get(ch, ch))
    ui.key('ret')


def run(ui, args, program='tinybas '):
    ui.click(32, 754)
    ui.click(100, 699)
    for ch in program + args:
        ui.key({' ': 'spc', '/': 'slash', '.': 'dot', '-': 'minus', 'O': 'shift-o'}.get(ch, ch))
    ui.key('ret')

def line(ui, text):
    glyphs = HW['runtime']['glyph_line'](text, bytes.fromhex('e9edf2'), bytes.fromhex('10171f'))
    width = len(text)*24

    def visible(frame):
        for x, y in ((204, 234), (332, 354), (332, 350)):
            for i in range(17):
                at = ((y+16*i)*1024+x)*3
                if all(frame[at+3072*r:at+3072*r+width] == glyphs[r*width:(r+1)*width]
                       for r in range(16)):
                    return True
        return False
    ui.wait(text, visible)


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk, serial = work / 'desktop.img', work / 'serial.log'
    files = {p.upper(): v for p, v in fixture_manifest(builder, ROOT/'user/desktop-manifest.json').items()}
    check_translations(work/'translations', bin_dir, files)
    manifest = {p: files[p] for p in (ORIGINAL, '/PROGRAMS/RUN.BIN', '/PROGRAMS/TINYBAS.BIN', '/PROGRAMS/TERM.BIN')}
    manifest.update({p: v for p, v in files.items()
                     if p == '/PROGRAMS/TCC.BIN' or '/TCC/INCLUDE/' in p})
    source = (b'10 PRINT "NUMBER?"\r\n20 INPUT A\r\n30 LET A=A*6\r\n40 GOSUB 100\r\n'
              b'50 END\r\n100 IF A>0 THEN PRINT "100% RESULT ",A\r\n110 RETURN')
    for name, data in (('A.BAS', source), ('B.BAS', b'10 PRINT 1/0\n20 END\n')):
        path = work / name
        path.write_bytes(data)
        manifest['/' + name] = path
    native = work / 'native.bas'
    native.write_bytes(b'10 LET A=5\n20 LET B=3\n30 IF A<>B THEN IF A>=5 THEN GOSUB 80+20\n'
                       b'40 GOTO 60\n50 PRINT "BAD"\n60 END\n100 PRINT "SIGNED ",(B-A)*9/2\n110 RETURN\n')
    manifest['/N.BAS'] = native
    samples = {k.lower(): v for k, v in files.items() if '/tinybasic/bas/' in k.lower()}
    assert len(samples) == len(SAMPLES)
    for stem, name in SAMPLES.items():
        manifest[f'/{stem.upper()}.BAS'] = samples[f'/kolibrios/develop/tinybasic/bas/{name}.bas']
    errors = work / 'errors.bas'
    errors.write_bytes(b'10 PRINT "PAIR?"\n20 INPUT X,Y\n30 PRINT "SECOND ",Y\n'
                       b'40 IF X=1 THEN LET X=32767+1\n50 IF X=2 THEN GOSUB 50\n'
                       b'60 IF X=3 THEN GOTO 999\n70 RETURN\n')
    manifest['/E.BAS'] = errors
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    with HW['machine'](work, bin_dir, serial=f'file:{serial}', memory=256,
                       devices=('virtio-blk-pci,drive=desktop',), drives=(drive,)):
        ui = Desktop(work)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())

        run(ui, '/a.bas', ORIGINAL.lower()+' ')
        line(ui, 'NUMBER?')
        ui.key('7')
        ui.key('ret')
        line(ui, '100% RESULT 42')
        line(ui, '[Program exited] Status 0')
        ui.key('esc')
        for option, suffix in (('--output', 'lst'), ('-O c', 'c')):
            run(ui, option + ' /a.bas')
            line(ui, 'Saved /a.bas.' + suffix)
            line(ui, '[Program exited] Status 0')
            ui.key('esc')
        # Verify the C output using the guest compiler and its own stdio,
        # independently of both host clang and Tiny BASIC's native emitter.
        run(ui, '-o /fromc.bin /a.bas.c', program='tcc ')
        line(ui, 'TCC: /fromc.bin')
        line(ui, '[Program exited] Status 0')
        ui.key('esc')
        run(ui, '/fromc.bin', program='term --exec ')
        line(ui, 'NUMBER?')
        answer(ui, '7')
        line(ui, '100% RESULT 42')
        line(ui, '[Program exited] Status 0')
        ui.key('esc')
        run(ui, '/b.bas')
        line(ui, 'Runtime error: Divide by zero, line label 10')
        line(ui, '[Program exited] Status 14')
        ui.key('esc')
        for stem in PROGRAMS:
            options = '-g 2 -n m -o e -O exe' if stem == 'e' else '-Oexe'
            run(ui, options + ' /' + stem + '.bas')
            line(ui, 'Saved /' + stem)
            line(ui, '[Program exited] Status 0')
            ui.key('esc')
        run(ui, '-Oexe /a.bas')
        line(ui, 'Cannot create executable.')
        ui.key('esc')
    fs = Fat32(disk.read_bytes(), long_names=True)
    listing, c = fs.read('/A.BAS.LST'), fs.read('/A.BAS.C')
    assert b'   30 LET A=A*6\n' in listing and b'GOSUB 100' in listing, listing
    assert b'100%% RESULT %d' in c and b'bas_exec(100)' in c, c
    # Check the translation outside the guest with the same console input.
    translated = work / 'sample'
    subprocess.run([os.environ.get('CLANG', 'clang'), '-x', 'c', '-std=c11', '-O2',
                    '-Werror', '-o', translated, '-'], input=c, check=True)
    result = subprocess.run([translated], input=b'7\n', capture_output=True, timeout=5, check=True)
    assert result.stdout == b'NUMBER?\n100% RESULT 42\n', result.stdout
    # Boot a separate volume without compiler or source files.
    programs = {p: files[p] for p in ('/PROGRAMS/RUN.BIN','/PROGRAMS/TERM.BIN')}
    for name in PROGRAMS:
        stem = name.upper()
        exe = work / stem
        payload = fs.read('/' + stem)
        assert payload[:8] == b'K64APP01' and source not in payload
        if stem == 'E':
            # bas_limit and bas_optional must reflect -g 2 and -n m.
            assert payload[28:36] == (2).to_bytes(4, 'little') + bytes(4)
        exe.write_bytes(payload)
        programs['/' + stem] = exe
    clean = work / 'exe'
    clean.mkdir()
    disk = clean / 'compiled.img'
    disk.write_bytes(builder['build_image'](manifest=programs, include_roms=False)[0])
    check_executables(clean, bin_dir, disk)
    print('PASS Tiny BASIC 1.0.4 INPUT, GOSUB, IF, errors, formatted listing, C translation and standalone native programs')


def check_executables(clean, bin_dir, disk):
    serial = clean / 'serial.log'
    with HW['machine'](clean, bin_dir, disk, serial=f'file:{serial}', memory=256):
        ui = Desktop(clean)
        ui.wait('standalone boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        run(ui, '/a', '')
        line(ui, 'NUMBER?')
        ui.key('7')
        ui.key('ret')
        line(ui, '100% RESULT 42')
        line(ui, '[Program exited] Status 0')
        ui.key('esc')
        run(ui, '/n', '')
        line(ui, 'SIGNED -9')
        line(ui, '[Program exited] Status 0')
        ui.key('esc')
        run(ui, '/l', '')
        line(ui, 'Thrust (0-30)?')
        ui.key('5')
        ui.key('ret')
        line(ui, 'Time:1 Alt:950 Velocity:50 Fuel:145 Thrust:5')
        ui.key('esc')
        run(ui, '/b', '')
        line(ui, 'Runtime error: Divide by zero, line label 10')
        line(ui, '[Program exited] Status 14')
        ui.key('esc')
        for value, message, label, status in (
                ('1-2', 'Overflow', 40, 15),
                ('2,-2', 'Too many gosubs', 50, 17),
                ('3,--2', 'Invalid line number', 60, 1),
                ('4,-2', 'RETURN without GOSUB', 70, 13)):
            run(ui, '/e', '')
            line(ui, 'PAIR?')
            answer(ui, value)
            line(ui, 'SECOND -2')
            line(ui, f'Runtime error: {message}, line label {label}')
            line(ui, f'[Program exited] Status {status}')
            ui.key('esc')

        # Seed and first turns from the original 1.0.4 interpreter.
        for stem, prompt, value, expected in (
                ('h', 'How many acres do you wish to buy (0-164)?', '2',
                 'How many bushels to feed the people (0-2766)?'),
                ('u', 'Where is the hurkle? Enter column then row.', '2,3', '...to the southwest.'),
                ('m', 'Where is the mugwump? Enter column then row.', '2,3', '...4 cells away.'),
                ('t', 'Move?', '2', 'Computer move 5'),
                ('w', '1:Move or 2:Shoot?', '2', 'Shoot how far (1-5)?')):
            run(ui, '/' + stem, '')
            line(ui, 'Play first or second (1/2)?' if stem == 't' else 'Think of a number')
            answer(ui, '1')
            line(ui, prompt)
            answer(ui, value)
            line(ui, expected)
            ui.key('esc')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-tinybas-test-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
