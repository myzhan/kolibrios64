"""Start and end a native Super Star Trek mission in TERM."""
import argparse
from pathlib import Path
import runpy
import tempfile
from fixture_manifest import fixture_manifest

here = Path(__file__).resolve().parent
setup = runpy.run_path(str(here/'check-setup.py'))
root = setup['ROOT']
terminal_text = runpy.run_path(str(here/'check-whois.py'))['terminal_text']


def check(work,bin_dir):
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder,root/'user/desktop-manifest.json')
    names = ('/PROGRAMS/RUN.BIN','/PROGRAMS/SSTARTREK.BIN','/PROGRAMS/TERM.BIN')
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest={n:files[n] for n in names},include_roms=False)[0])
    with setup['machine'](work/'guest',bin_dir,disk) as ui:
        setup['AC97SND']['run_command'](ui,'sstartrek')
        ui.move(940,700)
        def command(line):
            for c in line:
                ui.key('spc' if c==' ' else c)
            ui.key('ret')

        ui.wait('game selection',terminal_text('Would you like a regular'))
        command('regular short novice abc')
        ui.wait('mission',terminal_text('COMMAND>'))
        command('commands')
        ui.wait('command list',terminal_text('   SRSCAN    MOVE'))
        command('quit')
        replay = terminal_text('Do you want to play again?')
        ui.wait('replay question',replay)
        command('n')
        ui.wait('terminal closed',lambda f:not replay(f))
    print('PASS Super Star Trek game setup, command list, quit and exit')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-sstartrek.') as tmp:
        check(Path(tmp),parser.parse_args().bin_dir.resolve())
