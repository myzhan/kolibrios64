"""Launch CopyR through Run and check its status text and FAT32 output."""
from pathlib import Path
import runpy
import sys
import tempfile
from fixture_manifest import fixture_manifest

here = Path(__file__).resolve().parent
h = runpy.run_path(str(here/'demo-session.py'))
root = h['ROOT']
data = bytes(range(256))*40+b'end'
if sys.argv[2] == '--prepare':
    build = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files = fixture_manifest(build, root/'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as tmp:
        for name, raw in [('SRC.DAT', data), ('DST.DAT', b'old')]:
            path = Path(tmp)/name
            path.write_bytes(raw)
            files['/'+name] = path
        Path(sys.argv[1]).write_bytes(build['build_image'](manifest=files, writable_paths=('/DST.DAT',))[0])
    sys.exit()

d = h['Desktop'](Path(sys.argv[1]))
disk = Path(sys.argv[2])
fat = runpy.run_path(str(root/'tests/stage2-fs/fat32_model.py'))['Fat32']
run = runpy.run_path(str(here/'check-ac97snd.py'))['run_command']
font = (root/'user/charsets/fonts/cp866-6x9.raw').read_bytes()


def check(args, message):
    run(d, 'copyr'+args)
    d.move(970, 675)
    points = [(180+i*6+x, 230+y) for i in range(len(message)) for y in range(9) for x in range(6)]
    expected = tuple((255,0,0) if font[9*ord(c)+y] & (1<<x) else (221,)*3
                     for c in message for y in range(9) for x in range(6))
    d.wait(message, lambda f: h['pixels'](f, points) == expected)


check('', 'Path to source is not given!!!')
d.key('esc')
check(' /src.dat', 'Path to destination is not given!!!')
d.click(300, 200)
check(' /src.dat /dst.dat', 'Success!')
assert fat(disk.read_bytes()).read('/DST.DAT') == data
d.key('spc')
check(' /dst.dat /src.dat', '(write) access denied')
d.key('esc')
check(' /missing.dat /dst.dat', '(read) file not found')
fs = fat(disk.read_bytes())
assert fs.read('/SRC.DAT') == fs.read('/DST.DAT') == data
print('PASS CopyR paths, replacement, missing source and preserved destination')
