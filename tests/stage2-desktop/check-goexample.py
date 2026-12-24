"""Check Go button events, redraw and clipping through the K64 window ABI."""
import argparse
from pathlib import Path
import runpy
import tempfile
from fixture_manifest import fixture_manifest

here = Path(__file__).resolve().parent
setup = runpy.run_path(str(here/'check-setup.py'))
root = setup['ROOT']


def check(work,bin_dir):
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder,root/'user/desktop-manifest.json')
    names = ('/PROGRAMS/RUN.BIN','/PROGRAMS/GOEXAMPLE.BIN')
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest={n:files[n] for n in names},include_roms=False)[0])
    with setup['machine'](work/'guest',bin_dir,disk) as ui:
        setup['AC97SND']['run_command'](ui,'goexample')
        ui.move(955,655)

        def row(f,y):
            start=3*((274+y)*1024+500)
            return f[start:start+3*420]

        white,red,green,blue=(bytes.fromhex(c) for c in ('ffffff','ff0000','008000','0000ff'))
        def controls(f):
            return (row(f,80)==white*32+green*119+white*269 and
                    row(f,155)==white*32+blue*60+white*218+blue*60+white*50)

        def bar(pos):
            expected=b''.join(red if pos<=x<pos+100 else white for x in range(420))
            return lambda f: controls(f) and row(f,90)==row(f,119)==expected and row(f,120)==white*420

        pos=160
        ui.wait('Go window and centered bar',bar(pos))
        for direction in [-1]*6+[1]*14+[-1]:
            ui.click(550 if direction<0 else 830,415)
            ui.move(955,655)
            pos+=32*direction
            ui.wait('Go bar at '+str(pos),bar(pos))
        ui.key('esc')
        ui.wait('closed',lambda f:not controls(f))
    print('PASS Go native events, bar movement, clipping at both edges and exit')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-goexample.') as tmp:
        check(Path(tmp),parser.parse_args().bin_dir.resolve())
