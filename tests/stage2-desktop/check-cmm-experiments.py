#!/usr/bin/env python3
"""Run the stand-alone C-- examples from the installed PROGRAMS directory."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
tools = runpy.run_path(str(HERE/'check-cmm-tools.py'))
setup = tools['setup']
ROOT = tools['ROOT']


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    # Skip nested zero loops, run a multiplication loop, and exercise wrapping.
    programs = {
        'nested': b'[+[+]-]++++++++[>++++++++<-]>+.',
        'bad': b'[]]',
        'left': b'<'*15001,
        'right': b'>'*15000,
        'spin': b'+[]',
        'sum': b'(print "total=" (+ 7 (+ 3 2)))',
        'broken': b'(print "incomplete"',
        'deep': b'('*65 + b'test' + b')'*65,
    }
    for name, data in programs.items():
        (work/name).write_bytes(data)
        manifest['/'+name] = work/name
    disk = work/'examples.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    with setup['machine'](work/'vm', bin_dir, disk) as ui:
        def start(command):
            tools['launch'](ui, command)

        def line(row, value):
            tools['label'](ui, value, 200, 74+16*row, 'c0c0c0', '000000')

        def keys(*sequence):
            for key in sequence:
                ui.key(key)

        start('armdemo')
        line(0, 'LDRB R1, [PC, #-4]   R1 = 123')
        line(1, 'MOV R2, R0, LSL R5   R2 = 4')
        ui.key('esc')
        for name, expected in [('nested','A'), ('bad','Unmatched ]'),
                               ('left','Start of tape'), ('right','End of tape')]:
            start('brainfuck /'+name)
            line(0, expected)
            ui.key('esc')
        start('brainfuck /spin')
        ui.wait('running loop', lambda f: setup['DESKTOP']['pixels'](
            f, [(203,76),(720,300)]) == ((0,0,0),(0,0,0)))
        ui.key('esc')
        line(0, 'Stopped')
        ui.key('ret')
        start('brainfuck')
        line(2, 'Enter code: ')
        keys('comma', 'dot', 'ret', 'z')
        line(3, 'Output: z')
        keys('minus', 'shift-equal', 'comma', 'dot', 'ret', 'y')
        line(6, 'Output: y')
        ui.key('ret')
        start('allocdemo')
        line(0, 'malloc / realloc / free')
        # Skip the cursor in column zero after carriage return.
        tools['label'](ui, 'locks: 4   Rounds:', 208, 90, 'c0c0c0', '000000')
        ui.key('esc')
        for name, expected in [('sum','total=12'), ('broken','Missing )'),
                               ('deep','Nesting too deep')]:
            start('lisp /'+name)
            line(0, expected)
            ui.key('esc')
        start('lisp')
        line(0, 'Lisp v2.0')
        keys(*'setq', 'spc', 'x', 'spc', '7', 'ret')
        line(3, 'NIL')
        keys('shift-equal', 'spc', 'x', 'spc', '5', 'ret')
        line(5, '12')
        ui.key('ret')
        # Shell waits for the child and reports its exit status.
        contains = runpy.run_path(str(HERE/'check-console-foreground.py'))['contains']
        ui.click(854, 160)
        ui.click(854, 160)
        ui.wait('Shell prompt', contains('0:/> '))
        keymap = {' ': 'spc', '/': 'slash', '.': 'dot'}
        for ch in 'run /programs/kernprobe.bin':
            ui.key(keymap.get(ch, ch))
        ui.key('ret')
        ui.wait('kernprobe exit status', contains('Exit status: 0'))
        print('PASS kernprobe received -6 for undefined syscall 81')
        print('PASS allocation reuse, Lisp file execution, parse errors and REPL variables')
        print('PASS ARM literal and shift, BrainF*ck loops, bounds and interactive input')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        check(Path(tmp), args.bin_dir.resolve())
