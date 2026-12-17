"""Launch the native TinyGL VOX viewer and exercise its canvas and eight thumbnails."""
from pathlib import Path
from zlib import crc32
import runpy
import sys
import tempfile
from fixture_manifest import fixture_manifest

h=runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
root=h['ROOT']
original=bytes([2,0,0,0,*range(8)])+bytes.fromhex('00000001 0000ff03 0000ff00 ff000000')
if sys.argv[2]=='--prepare':
    build=runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files=fixture_manifest(build,root/'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as directory:
        source=Path(directory)/'PAIR.VOX'
        source.write_bytes(original)
        files['/PAIR.VOX']=source
        Path(sys.argv[1]).write_bytes(build['build_image'](manifest=files)[0])
    sys.exit()

d=h['Desktop'](Path(sys.argv[1]))
disk=Path(sys.argv[2])
fat=runpy.run_path(str(root/'tests/stage2-fs/fat32_model.py'))['Fat32']
run=runpy.run_path(str(Path(__file__).with_name('check-ac97snd.py')))['run_command']
font=(root/'user/charsets/fonts/cp866-6x9.raw').read_bytes()
h['open_additional_panel'](d)
h['launch_additional_app'](d,'VoxTGL')
d.move(970,675)


def crop(f,x,y,w,height):
    return b''.join(f[i:i+3*w] for j in range(height) for i in [3*((y+44+j)*1024+x+20)])


def text(x,s):
    expected=b''.join(bytes([24 if font[ord(c)*9+y]&(1<<i) else 200])*3
                      for y in range(9) for c in s for i in range(6))
    d.wait(s,lambda f:crop(f,x,11,6*len(s),9)==expected)


def tool(i):
    d.click(35+25*i+5*(i>=3),59)
    d.move(970,675)


def dialog(title):
    d.wait(title,lambda f:any(h['runtime']['caption_at'](f,title,x,y)
                              for x,y in ((200,204),(328,324),(328,320))))


def view(f):
    return crc32(crop(f,5,30,512,512))


def sheet(f):
    tiles=[crop(f,530+128*(i%2),30+128*(i//2),128,128) for i in range(8)]
    if all(any(t) for t in tiles) and len(set(tiles))==8:
        return crc32(b''.join(tiles))


text(333,'F3: Open VOX')
tool(1)
dialog('Open file')
# Files applies the VOX filter before paginating and keeps directories.
entries=fat(disk.read_bytes(),long_names=True).root()
visible=[e for e in entries if e.is_dir or e.name.lower().endswith('.vox')]
index=next(j for j,e in enumerate(visible) if e.name=='PAIR.VOX')
for _ in range(index//11):
    d.key('right')
for _ in range(index%11):
    d.key('down')
d.key('ret')
first=d.wait('eight distinct projections',sheet)
base=d.wait('main projection',view)
tool(8)
text(382,'2')
text(542,'10')
d.key('right')
d.wait('arrow rotation',lambda f:view(f)!=base)
tool(0)
d.wait('reset camera',lambda f:view(f)==base)
d.drag((201,218),(295,313))
d.move(970,675)
d.wait('drag rotation',lambda f:view(f)!=base)
tool(0)
tool(6)
nobox=d.wait('without wire box',lambda f:view(f)!=base and view(f))
tool(5)
lit=d.wait('smoothly lit faces',lambda f:view(f)!=nobox and
           len(set(crop(f,5,30,512,512)[::3]))>16 and view(f))
tool(9)
d.wait('new thumbnails preserve main view',lambda f:sheet(f) not in (None,first) and view(f)==lit)
tool(7)
d.wait('automatic rotation',lambda f:view(f)!=lit)
tool(7)
tool(4)
text(301,'1')
text(382,'1')
text(542,'6')
tool(2)
dialog('Save file')
d.key('f4')
for c in 'small.vox':
    d.key('dot' if c=='.' else c)
d.key('ret')
d.wait('saved model',lambda f:any(e.name.lower()=='small.vox' for e in fat(disk.read_bytes()).root()))
fs=fat(disk.read_bytes())
assert fs.read('/PAIR.VOX')==original and fs.read('/SMALL.VOX')==bytes([1])+original[1:]
d.key('esc')
run(d,'vox_tgl /kolibrios/3d/voxel_editor/house1.vox')
d.move(970,675)
d.wait('original House1 projections',lambda f:sheet(f) not in (None,first) and view(f)!=base)
d.key('esc')
print('PASS Vox TGL TinyGL projections, mouse, keys, lighting, animation, statistics and VOX save')
