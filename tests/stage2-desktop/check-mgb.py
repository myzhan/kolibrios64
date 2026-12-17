"""Compare a stock MGB record, edit comments, run every row and reload the result."""
from pathlib import Path
import runpy
import struct
import sys
import tempfile
from fixture_manifest import fixture_manifest

here = Path(__file__).resolve().parent
h = runpy.run_path(str(here/'demo-session.py'))
root = h['ROOT']
record = struct.Struct('<15I44s')
sample = record.pack(*range(1234,1249), b'reference')
if sys.argv[2] == '--prepare':
    build = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files = fixture_manifest(build, root/'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as tmp:
        for name, data in [('BASE.MGB', sample), ('BAD.MGB', sample[:-1])]:
            path = Path(tmp)/name
            path.write_bytes(data)
            files['/'+name] = path
        Path(sys.argv[1]).write_bytes(build['build_image'](manifest=files)[0])
    sys.exit()

d = h['Desktop'](Path(sys.argv[1]))
disk = Path(sys.argv[2])
fat = runpy.run_path(str(root/'tests/stage2-fs/fat32_model.py'))['Fat32']
run = runpy.run_path(str(here/'check-ac97snd.py'))['run_command']
text = runpy.run_path(str(here/'check-webview.py'))['ui']


def label(x, y, string, fg='ffff00', bg='000000', timeout=25):
    d.wait(string, lambda f: text(f,460+x,104+y,string,fg,bg), timeout=timeout)


run(d, 'open /base.mgb')
d.move(995,670)
label(85,314,'reference')
label(419,36,'1234','7fff7f')
label(419,274,'1248','7fff7f')
d.key('c')
label(63,111,'Edit comments','ffffff','007f7f')
d.key('x')
d.key('tab')
d.key('y')
d.key('ret')
label(85,297,'current testx')
label(85,314,'referencey')
d.click(900,119)
label(85,314,'current testx')
d.key('t')
label(24,8,'Running tests','ffffff','007f7f')
label(46,8,'Test','ddeeff','007f7f',timeout=90)
d.key('s')
d.wait('Save file', lambda f:any(h['runtime']['caption_at'](f,'Save file',x,y)
                                  for x,y in [(200,204),(328,324),(328,320)]))
d.key('f4')
for ch in 'native.mgb':
    d.key('dot' if ch=='.' else ch)
d.key('ret')
d.wait('saved benchmark', lambda f:any(e.name.lower()=='native.mgb' for e in fat(disk.read_bytes()).root()))
fs = fat(disk.read_bytes())
assert fs.read('/BASE.MGB') == sample
raw = fs.read('/NATIVE.MGB')
*scores, comment = record.unpack(raw)
assert min(scores)>0 and comment.rstrip(b'\0')==b'current testx', (scores, comment)
d.key('esc')
run(d,'mgb /native.mgb')
label(85,314,'current testx')
label(451-8*len(str(scores[-1])),274,str(scores[-1]),'7fff7f')
d.key('t')
label(24,8,'Running tests','ffffff','007f7f')
d.key('esc')
label(24,302,'Test stopped','ffffff','007f7f')
label(451-8*len(str(scores[-1])),274,str(scores[-1]),'7fff7f')
d.key('esc')
run(d,'mgb /bad.mgb')
label(24,302,'Cannot open MGB results','ffffff','007f7f')
print('PASS MGB results, comparison, comments and 15 native graphics tests',scores)
