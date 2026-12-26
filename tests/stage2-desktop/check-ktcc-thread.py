#!/usr/bin/env python3
"""Compile and exercise C worker stacks and independent windows on two CPUs."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE/'check-setup.py'))
ktcc = runpy.run_path(str(HERE/'check-ktcc.py'))
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
caption = ktcc['session']['runtime']['caption_at']


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p
                or p in ('/PROGRAMS/RUN.BIN','/PROGRAMS/TERM.BIN','/PROGRAMS/TCC.BIN')}
    manifest['/P.C'] = files['/KOLIBRIOS/DEVELOP/TCC/SAMPLES/PIPE.C']
    manifest['/C.C'] = files['/KOLIBRIOS/DEVELOP/TCC/SAMPLES/CONSOLEIO.C']
    manifest['/D.C'] = HERE/'ktcc-pipe.c'
    manifest['/W.C'] = files['/KOLIBRIOS/DEVELOP/TCC/THREAD_WORK.C']
    manifest['/F.C'] = files['/KOLIBRIOS/DEVELOP/TCC/FUTEX.C']
    manifest['/M.C'] = files['/KOLIBRIOS/DEVELOP/TCC/MULTITHREAD_IO.C']
    manifest['/S.C'] = HERE/'ktcc-thread-stack.c'
    manifest['/A.C'] = files['/KOLIBRIOS/DEVELOP/TCC/ATEXIT_TEST.C']
    manifest['/B.C'] = files['/KOLIBRIOS/DEVELOP/TCC/ASSERT_TEST.C']
    manifest['/E.C'] = HERE/'ktcc-exit.c'
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest,include_roms=False)[0])
    art = work/'vm'
    with setup['machine'](art,bin_dir,disk,pcie=True):
        ui,run,line,_ = ktcc['compiler_session'](art,disk)
        for app in ('p','d','c'):
            run(f'tcc -o /{app}.bin /{app}.c')
            line(f'TCC: /{app}.bin')
            line('[Program exited] Status 0')
            ui.key('esc')
            run(f'term --exec /{app}.bin')
            line('[Program exited] Status 0')
            if app=='p':
                line('RECV: HELLO PIPE!')
                line('Successful pipe test')
            elif app=='d':
                line('pipe limits OK')
            else:
                line('Color 0x24: Text sample.',fg='00aaaa')
                line('Color 0x29: Text sample.',bg='aa0000')
            ui.key('esc')
            print('PASS',app,'pipe and console samples')
        for app in ('f','m','s','w','a','b','e'):
            run(f'tcc -o /{app}.bin /{app}.c')
            line(f'TCC: /{app}.bin')
            line('[Program exited] Status 0')
            ui.key('esc')
        for app,expected,status in [('a','exit #3',0),('b','assertion failed: a == b',1),
                                    ('e','exit order OK',7)]:
            run(f'term --exec /{app}.bin')
            line(expected)
            line(f'[Program exited] Status {status}')
            ui.key('esc')
            print('PASS',expected,status)
        for app,expected in [('f','Futex test OK'),('m','=== Done === 15')]:
            run(f'term --exec /{app}.bin')
            line(expected)
            line('[Program exited] Status 0')
            ui.key('esc')
            print('PASS',expected)
        run('term --exec /s.bin')
        line('thread stack OK')
        line('[Program exited] Status 0')
        ui.key('esc')
        print('PASS custom stack bounds, lifetime, reuse, worker identity and normal return')

        def visible(f,i,active=True):
            return caption(f,'Threads',258+65*i,204+64*i,active)

        def front(i):
            ui.wait(f'worker {i}',lambda f:visible(f,i))

        def ready(i):
            # The sample places a new frame at the current pointer. Wait for
            # its unobscured title suffix before moving away from the corner.
            ui.wait(f'created {i}',lambda f:caption(f,'reads',274+65*i,204+64*i))
            ui.move(900,550)
            front(i)

        def create(i):
            ui.click(315+65*i,264+64*i)
            ready(i+1)

        def close(i):
            ui.click(376+65*i,212+64*i)
            ui.wait(f'closed {i}',lambda f:not visible(f,i) and not visible(f,i,False))

        ui.click(32,754)
        ui.click(100,699)
        for key in ('slash','w','dot','b','i','n'):
            ui.key(key)
        ui.move(250,200)
        ui.key('ret')
        ready(0)
        create(0)
        create(1)
        close(2)
        front(1)
        create(1)
        close(0)
        front(2)
        create(2)
        close(3)
        close(2)
        front(1)
        close(1)
        print('PASS C thread windows, slot reuse, primary withdrawal and nested workers')


if __name__ == '__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktthread.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
