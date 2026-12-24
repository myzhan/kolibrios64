#!/usr/bin/env python3
"""Exercise ELIZA through the native terminal and QEMU keyboard."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

here = Path(__file__).resolve().parent
setup = runpy.run_path(str(here/'check-setup.py'))
root = setup['ROOT']
terminal_text = runpy.run_path(str(here/'check-whois.py'))['terminal_text']


def check(work, bin_dir):
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, root/'user/desktop-manifest.json')
    names = ['/PROGRAMS/RUN.BIN', '/PROGRAMS/ELIZA.BIN', '/PROGRAMS/TERM.BIN']
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest={n:files[n] for n in names}, include_roms=False)[0])
    with setup['machine'](work/'guest', bin_dir, disk) as ui:
        def chat(line, reply):
            for ch in line:
                ui.key({' ':'spc', '\b':'backspace'}.get(ch, ch))
            ui.key('ret')
            ui.wait(reply, terminal_text(reply))

        setup['AC97SND']['run_command'](ui, 'eliza')
        ui.move(940,700)
        ui.wait('ELIZA greeting', terminal_text("HI!  I'M ELIZA.  WHAT'S YOUR PROBLEM?"))
        chat('can you help your dog', "DON'T YOU BELIEVE THAT I CAN  HELP MY DOG")
        chat('hellp\bo', 'HOW DO YOU DO--PLEASE STATE YOUR PROBLEM.')
        chat('why', 'DOES THAT QUESTION INTEREST YOU?')
        chat('bye', 'Thanks for talking things over with Eliza, bye')
        exited = terminal_text('[Program exited] Status 0')
        ui.wait('ELIZA exited successfully', exited)
        ui.key('esc')
        ui.wait('Terminal closed', lambda frame: not exited(frame))
        setup['AC97SND']['run_command'](ui, 'eliza hello')
        ui.wait('Single reply', terminal_text('HOW DO YOU DO--PLEASE STATE YOUR PROBLEM.'))
        ui.wait('Single reply exited', exited)
        ui.key('esc')
    print('PASS ELIZA conversation, reflection, Backspace, reply paging and exit')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=root/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-eliza.') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
