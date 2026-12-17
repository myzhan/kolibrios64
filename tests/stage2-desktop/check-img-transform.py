"""Verify the original Image Transform workflow and every exported PNG pixel."""
from io import BytesIO
from pathlib import Path
import runpy
import sys
import tempfile
from PIL import Image
from fixture_manifest import fixture_manifest

here = Path(__file__).resolve().parent
h = runpy.run_path(str(here/'demo-session.py'))
root = h['ROOT']


def rgb(x, y):
    return (x, y, x ^ y)


if sys.argv[2] == '--prepare':
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, root/'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as tmp:
        source = Path(tmp)/'CARD.PNG'
        img = Image.new('RGB', (256, 128))
        img.putdata([rgb(x, y) for y in range(128) for x in range(256)])
        img.save(source)
        manifest['/CARD.PNG'] = source
        Path(sys.argv[1]).write_bytes(builder['build_image'](manifest=manifest)[0])
    sys.exit()

d = h['Desktop'](Path(sys.argv[1]))
disk = Path(sys.argv[2])
fat = runpy.run_path(str(root/'tests/stage2-fs/fat32_model.py'))['Fat32']
h['open_additional_panel'](d)
h['launch_additional_app'](d, 'ImgTrans')
d.move(970, 675)


def check(label, x, y, color):
    d.wait(label, lambda f: h['pixels'](f, [(92+x, 242+y)]) == (color,))


def dialog(title):
    d.wait(title, lambda f: any(h['runtime']['caption_at'](f, title, x, y)
                                for x, y in ((200, 204), (328, 324), (328, 320))))


check('empty canvas', 100, 50, (128, 128, 128))
d.click(35, 59)
dialog('Open file')
index = next(i for i, e in enumerate(fat(disk.read_bytes()).root()) if e.name == 'CARD.PNG')
for _ in range(index//11):
    d.key('right')
for _ in range(index%11):
    d.key('down')
d.key('ret')
check('original image', 100, 50, rgb(100, 50))
d.drag((92, 242), (123, 258))
d.move(970, 675)
check('dragged corner', 31, 16, (255, 0, 0))
d.key('right')
check('nudged corner', 34, 16, (255, 0, 0))
for i, (x, y) in enumerate(((224, 16), (224, 112), (32, 112)), 2):
    d.move(92+x, 242+y)
    d.key(str(i))
d.click(90, 59)
check('natural bounds', 8, 8, (0, 0, 0))
check('natural size', 100, 50, rgb(100, 50))
d.click(115, 59)
check('full size', 80, 8, rgb(92, 22))
d.move(192, 292)
d.key('v')
d.key('h')
d.move(970, 675)
check('vertical guide', 100, 30, (255, 255, 255))
check('horizontal guide', 130, 50, (255, 255, 255))
d.key('ctrl-s')
dialog('Save file')
d.key('f4')
for c in 'flat.png':
    d.key('dot' if c == '.' else c)
d.key('ret')
d.wait('saved PNG', lambda f: any(e.name.lower() == 'flat.png' for e in fat(disk.read_bytes()).root()))
raw = fat(disk.read_bytes()).read('/FLAT.PNG')
with Image.open(BytesIO(raw)) as out:
    assert out.size == (256, 128)
    expected = b''.join(bytes(rgb(32+(6*x+3)//8, 16+(6*y+3)//8)) for y in range(128) for x in range(256))
    assert out.convert('RGB').tobytes() == expected
d.key('ctrl-o')
dialog('Open file')
d.key('esc')
d.move(970, 675)
check('cancel retains image', 80, 8, rgb(92, 22))
d.drag((428, 537), (528, 637))
check('resized image', 130, 58, rgb(92, 22))
print('PASS Image Transform drag, arrow, numbered corners, both views, guides and full PNG')
