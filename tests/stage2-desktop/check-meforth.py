#!/usr/bin/env python3
"""Run the original meForth startup and locals library plus interactive definitions."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
SETUP = runpy.run_path(str(HERE / 'check-setup.py'))
ROOT = SETUP['ROOT']

DEMO = b'''S" /SYS/LOCALS.F" INCLUDED
: local-sum 2 LOC 32 !1 10 !2 @1 @2 + UNLOC ;
: fact DUP 2 < IF DROP 1 ELSE DUP 1- RECURSE * THEN ;
: sum 0 SWAP 0 ?DO I + LOOP ;
: reverse 0 4 DO I . -1 +LOOP ;
." Wide " 4294967296 3 + . CR
." Factorial " 10 fact . CR
." Sum " 10 sum . CR
." Reverse " reverse CR
." Locals " local-sum . CR
." Counted " t CR
cd work pwd CR
INCLUDE more.f
INCLUDE macros.f
." Ready"'''
MORE = b'''\\ A nested file in the working directory set by the stock autoload.
VARIABLE counter
: countdown BEGIN counter @ WHILE -1 counter +! REPEAT ;
7 counter ! countdown
." Variable " counter @ . CR
'''

# The counted string alias comes from SPForth/src/MEFORTH.F. ENDOF and
# ENDCASE are the active instructions from meforth_samples/picture.f.
MACROS = b''': $" POSTPONE C" ; IMMEDIATE
: CASE 0 ; IMMEDIATE
: OF 1+ >R POSTPONE OVER POSTPONE = POSTPONE IF POSTPONE DROP R> ; IMMEDIATE
: ENDOF >R POSTPONE ELSE R> ; IMMEDIATE
: ENDCASE POSTPONE DROP 0 ?DO POSTPONE THEN LOOP ; IMMEDIATE
: weekday CASE
    1 OF ." one" ENDOF
    6 OF ." six" ENDOF
    ." other"
  ENDCASE ;
." Cases " 1 weekday SPACE 6 weekday SPACE 7 weekday CR
: twice ['] DUP COMPILE, ['] + COMPILE, ; IMMEDIATE
: unless POSTPONE 0= [COMPILE] IF ; IMMEDIATE
: ifzero unless 21 twice ELSE 17 THEN ;
: example [COMPILE] DUP + ;
: state-literal ?COMP STATE @ POSTPONE LITERAL ; IMMEDIATE
: flags state-literal STATE @ ;
: pair [ 6 7 ] 2LITERAL * ;
: raw [ 6 7 DLIT, 1 LIT, ] + * ;
." Code " 0 ifzero . 1 ifzero . 12 example . pair . raw . flags SWAP . . CR
: copied [ S" hello" PAD SWAP MOVE PAD 5 ] SLITERAL TYPE
         [ BL WORD there ] CLITERAL COUNT TYPE ;
: inline [ S" 1" SLIT, $" 2" CLIT, ] COUNT TYPE TYPE ;
PAD 5 ERASE BL WORD replace DROP
." Strings " copied SPACE inline SPACE $" text" COUNT TYPE CR
." Find " $" eXaMpLe" FIND . 15 SWAP EXECUTE .
S" if" SFIND . DROP S" enDof" SFIND . DROP
S" missing" SFIND . TYPE SPACE $" absent" FIND . COUNT TYPE CR
CREATE callback ' ifzero ,
." Called " 0 callback @EXECUTE . DEPTH . CR
'''


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    for name, source in [('/DEMO.F', DEMO), ('/SYS/WORK/MORE.F', MORE),
                         ('/SYS/WORK/MACROS.F', MACROS)]:
        path = work / Path(name).name
        path.write_bytes(source.replace(b'\n', b'\r\n'))
        manifest[name] = path
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    ink = bytes.fromhex('c0c0c0')
    bg = bytes(3)

    def visible(frame, label):
        return any(SETUP['MATCH'](frame, 200, 74 + 16*i, label, ink, bg) for i in range(24))

    def enter(line):
        keys = {' ': 'spc', ':': 'shift-semicolon', ';': 'semicolon',
                '.': 'dot', '/': 'slash', '*': 'shift-8', '@': 'shift-2',
                '_': 'shift-minus', '-': 'minus', ',': 'comma',
                '[': 'bracket_left', ']': 'bracket_right'}
        for c in line:
            ui.key(keys.get(c, c))
        ui.key('ret')

    audio = work / 'speaker.wav'
    with SETUP['machine'](work / 'vm', bin_dir, disk, audio) as ui:
        SETUP['AC97SND']['run_command'](ui, '/programs/meforth.bin /demo.f')
        ui.move(985, 650)
        expected = ['Kolibri meForth x64', 'Wide 4294967299', 'Factorial 3628800',
                    'Sum 45', 'Reverse 4 3 2 1 0', 'Locals 42', 'Counted catdog',
                    '/sys/work/', 'Variable 0', 'Cases one six other',
                    'Code 42 17 24 42 48 -1 0', 'Strings hellothere 21 text',
                    'Find -1 30 1 1 0 missing 0 absent', 'Called 42 0', 'Ready ok']
        ui.wait('meForth startup, INCLUDED and INCLUDE',
                lambda f: all(visible(f, s) for s in expected))
        enter(': sq dup')
        ui.wait('definition continuation', lambda f: visible(f, '... '))
        enter('* ;')
        enter('12 sq .')
        ui.wait('interactive square', lambda f: visible(f, '144  ok'))
        enter('1 0 /')
        ui.wait('arithmetic guard', lambda f: visible(f, 'Error: division by zero'))
        enter(': broken if ;')
        ui.wait('invalid definition', lambda f: visible(f, 'Error: unbalanced control flow'))
        enter(': sq postpone missing ;')
        ui.wait('unknown macro target', lambda f: visible(f, 'Error: unknown word  missing'))
        enter(': sq [ 0 compile, ] ;')
        ui.wait('reject invalid execution token', lambda f: visible(f, 'Error: invalid token'))
        enter('0 @')
        ui.wait('data-space guard', lambda f: visible(f, 'Error: invalid address'))
        enter('7 sq .')
        ui.wait('dictionary survived errors', lambda f: visible(f, '49  ok'))
        enter('include /sys/example.f')
        enter('new_me')

        def demo(frame):
            def pixel(x, y):
                pos = 3 * (1024 * y + x)
                return frame[pos:pos+3]
            return (pixel(202, 76) == bytes.fromhex('aabbcc') and
                    pixel(387, 85) == bytes.fromhex('6688dd') and
                    any(pixel(x, y) == bytes.fromhex('ddeeff')
                        for x in range(208, 336) for y in range(82, 98)))

        def played(frame):
            return SETUP['MATCH'](frame, 208, 104, 'Key: a', bytes(3), bytes.fromhex('aabbcc'))

        ui.wait('native example.f window, Russian title and button', demo)
        ui.key('a')
        ui.wait('my_key handler', played)
        ui.key('grave_accent')
        ui.wait('switch to console', lambda f: visible(f, 'Console: backtick resumes'))
        ui.key('grave_accent')
        ui.wait('restore graphics', played)
        ui.key('grave_accent')
        ui.wait('return to console', lambda f: visible(f, 'Console: backtick resumes'))
        ui.key('x')
        enter('depth .')
        ui.wait('event loop preserved the stack', lambda f: visible(f, '0  ok'))
        enter('new_me')
        ui.wait('second event loop', demo)
        ui.click(387, 85)
        ui.move(985, 650)
        ui.wait('my_btn exits', lambda f: not demo(f))
        SETUP['AC97SND']['run_command'](ui, '/programs/meforth.bin')
        ui.wait('fresh console', lambda f: visible(f, 'Kolibri meForth x64'))
        enter('bye')
        ui.wait('closed meForth', lambda f: not visible(f, 'Kolibri meForth x64'))
    # 'a' mod 12 gives semitone 1 (C sharp), shifted to octave 4 by my_key.
    tones = SETUP['PIANO']['measure_tones'](audio, .04)
    expected_hz = 1193182 / (0x4342 >> 4)
    assert any(abs(t / expected_hz - 1) < .025 for t in tones), 'missing meForth key note'
    print('PASS meForth x64, original libraries, macros, lookup, literal compilation, '
          'nested input, recursion, loops, REPL recovery and graphical example with PC speaker')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-meforth.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
