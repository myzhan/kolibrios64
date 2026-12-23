"""Exercise libGUI static imports, rendering and click dispatch on the desktop."""
import argparse
from pathlib import Path
import runpy
import tempfile
from fixture_manifest import fixture_manifest

setup = runpy.run_path(str(Path(__file__).with_name('check-setup.py')))
root = setup['ROOT']


def check(work, bin_dir):
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, root/'user/desktop-manifest.json')
    names = ['/PROGRAMS/RUN.BIN', '/PROGRAMS/LIBGUI_DEMO.BIN', '/LIB/LIBGUI.K64']
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest={n:files[n] for n in names}, include_roms=False)[0])
    with setup['machine'](work/'guest', bin_dir, disk) as ui:
        setup['AC97SND']['run_command'](ui, 'libgui_demo')
        ui.move(940,700)
        color = bytes.fromhex('46acc9')
        def locate(frame):
            pos = frame.find(color*68 + bytes.fromhex('c9d4db')*204)
            if pos>=0:
                y,x = divmod(pos//3,1024)
                origin[:] = [x-24,y-118]
                return True
        origin = []
        ui.wait('libGUI progress',locate)
        x,y = origin
        ui.click(x+46,y+75)
        ui.move(940,700)
        start = ((y+118)*1024+x+24)*3
        ui.wait('button starts progress pulse',lambda f:f[start:start+240]==color*80)
        ui.key('esc')
    print('PASS libGUI window, button callback and progress pulse')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=root/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-libgui.') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
