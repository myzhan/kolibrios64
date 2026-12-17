#!/usr/bin/env python3
"""Native CMD scripts, line syntax, foreground clients and FAT32 effects."""
from pathlib import Path
import argparse
import runpy
import tempfile
from fixture_manifest import fixture_manifest

here = Path(__file__).resolve().parent
root = here.parents[1]
setup = runpy.run_path(str(here/'check-setup.py'))
run = runpy.run_path(str(here/'check-ac97snd.py'))['run_command']
fat = runpy.run_path(str(root/'tests/stage2-fs/fat32_model.py'))['Fat32']


def check(work, binary):
    work.mkdir(parents=True,exist_ok=True)
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, root/'user/desktop-manifest.json')
    manifest = {key:files[key] for key in ('/PROGRAMS/RUN.BIN','/PROGRAMS/TERM.BIN',
                '/PROGRAMS/CMD.BIN','/PROGRAMS/PARAM.BIN','/PROGRAMS/HELLO.BIN','/AUTOEXEC.CMD','/EXAMPLE.CMD')}
    batch = work/'batch.cmd'
    batch.write_bytes(b'cls\r\ncp example.cmd+copied.txt\r\nrn copied.txt+saved.txt\n'
                      b'param&raw Case & spaces\n/autoexec\necho script complete\nends\ndel saved.txt\n')
    manifest['/BATCH.CMD'] = batch
    manifest['/RENAMED'] = files['/PROGRAMS/PARAM.BIN']
    cancel = work/'cancel.cmd'
    cancel.write_bytes(b'cls\npause\ndel saved.txt\nends\n')
    manifest['/CANCEL.CMD'] = cancel
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    with setup['machine'](work/'guest', binary, disk) as ui:
        def text(label):
            ui.wait(label, lambda f:any(setup['MATCH'](f,x,y+16*i,label,
                    bytes.fromhex('e9edf2'),bytes.fromhex('10171f'))
                    for x,y in ((204,234),(332,354)) for i in range(17)),timeout=12)
        def line(cmd):
            for c in cmd:
                ui.key({'/':'slash','.':'dot','&':'shift-7',' ':'spc'}.get(c,c))
            ui.key('ret')
        run(ui,'cmd')
        ui.move(850,400)
        text('Command Line Interpreter version 0.26')
        text('CMD>>')
        line('/batch')
        text('script complete')
        text('raw Case & spaces')
        text('Cannot start another CMD script')
        line('param')
        text('This program was started without params!')
        line('.hello')
        text('Is it after 12 noon?')
        ui.key('x')
        ui.key('y')
        text('Good day, World!')
        line('hello')
        ui.key('n')
        text('Good morning, World!')
        line('renamed&ok')
        text('ok')
        line('/cancel')
        text('Press any key to continue')
        ui.key('esc')
        text('CMD>>')
        line('ver')
        text('Command Line Interpreter version 0.26')
        line('exit')
    volume = fat(disk.read_bytes(),long_names=True)
    assert volume.read('/SAVED.TXT')==Path(files['/EXAMPLE.CMD']).read_bytes()
    assert 'COPIED.TXT' not in {entry.name.upper() for entry in volume.root()}
    print('PASS CMD startup, script execution, copy/rename, ENDS, PARAM and HELLO input')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    parser.add_argument('--art-dir',type=Path)
    args=parser.parse_args()
    if args.art_dir:
        check(args.art_dir.resolve(),args.bin_dir.resolve())
    else:
        with tempfile.TemporaryDirectory(prefix='k64-cmd-',dir='/tmp') as tmp:
            check(Path(tmp),args.bin_dir.resolve())
