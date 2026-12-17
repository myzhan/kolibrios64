"""Create a VOX from three textures through Files, inspect the octree and reopen in VoxelEditor."""
from pathlib import Path
import runpy
import sys
import tempfile
from PIL import Image
from fixture_manifest import fixture_manifest

h=runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
root=h['ROOT']
images=[('ATOP.PNG',(255,0,0)),('BSIDE.BMP',(0,255,0)),('CFRONT.JPG',(0,0,254))]
large=[('DTOP.TIF',(255,128,0)),('ESIDE.XCF',(0,192,192)),('FFRONT.XBM',(0,0,0))]
if sys.argv[2]=='--prepare':
    build=runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files=fixture_manifest(build,root/'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as directory:
        for name,color in images:
            source=Path(directory)/name
            Image.new('RGB',(8,8),color).save(source)
            files['/'+name]=source
        fixture=runpy.run_path(str(Path(__file__).with_name('check-xcf.py')))['Fixture'](128,128)
        table=fixture.reserve(3)
        fixture.patch(table,fixture.layer(128,128,0,3,lambda x,y:large[1][1]))
        for name,color in large:
            source=Path(directory)/name
            if name.endswith('XCF'):
                source.write_bytes(fixture.data)
            elif name.endswith('XBM'):
                img=Image.new('1',(128,128),0)
                img.putpixel((2,2),1)
                img.save(source,'XBM')
            else:
                Image.new('RGB',(128,128),color).save(source,compression='tiff_lzw')
            files['/'+name]=source
        Path(sys.argv[1]).write_bytes(build['build_image'](manifest=files)[0])
    sys.exit()

d=h['Desktop'](Path(sys.argv[1]))
disk=Path(sys.argv[2])
fat=runpy.run_path(str(root/'tests/stage2-fs/fat32_model.py'))['Fat32']
run=runpy.run_path(str(Path(__file__).with_name('check-ac97snd.py')))['run_command']
h['open_additional_panel'](d)
h['launch_additional_app'](d,'VoxCreator')
d.move(970,675)


def pixel(f,x,y):
    return h['pixels'](f,[(20+x,44+y)])[0]


def tool(k):
    d.click(35+25*k+5*(k>=3),59)
    d.move(970,675)


def dialog(title):
    d.wait(title,lambda f:any(h['runtime']['caption_at'](f,title,x,y)
                              for x,y in ((200,204),(328,324),(328,320))))


def select(i,name,color):
    tool(i+3)
    dialog('Open file')
    index=next(j for j,e in enumerate(fat(disk.read_bytes()).root()) if e.name==name)
    for _ in range(index//11):
        d.key('right')
    for _ in range(index%11):
        d.key('down')
    d.key('ret')
    d.wait(name,lambda f:pixel(f,7+128*i,37)==color and not h['runtime']['caption_at'](f,'Open file',328,324))


def status(label):
    font=(root/'user/charsets/fonts/cp866-6x9.raw').read_bytes()
    rows=[b''.join(bytes([24 if font[ord(c)*9+y]&(1<<x) else 200])*3
                   for c in label for x in range(6)) for y in range(9)]
    indices=[((44+485+y)*1024+25)*3 for y in range(9)]
    d.wait(label,lambda f:all(f[i:i+len(row)]==row for i,row in zip(indices,rows)))


status('Load top, side and front textures')
for i,(name,color) in enumerate(images):
    select(i,name,color)
tool(6)
d.wait('solid projected model',lambda f:pixel(f,197,259) in [c for _,c in images])
tool(2)
dialog('Save file')
d.key('f4')
for c in 'cube.vox':
    d.key('dot' if c=='.' else c)
d.key('ret')
d.wait('saved cube',lambda f:any(e.name.lower()=='cube.vox' for e in fat(disk.read_bytes()).root()))
raw=fat(disk.read_bytes()).read('/CUBE.VOX')
assert raw[:12]==bytes([3,0,0,0,*range(8)])
leaves={}


def node(at,x,y,z,w):
    b,g,r,mask=raw[at:at+4]
    at+=4
    if not mask:
        assert w==1
        leaves[x,y,z]=(r,g,b)
    w//=2
    for i in range(8):
        if mask&(1<<i):
            at=node(at,x+w*(i&1),y+w*(i>>1&1),z+w*(i>>2&1),w)
    return at


assert node(12,0,0,0,8)==len(raw)
assert len(leaves)==296
for (x,y,z),c in leaves.items():
    assert 0 in (x,y,z) or 7 in (x,y,z)
    assert c==images[1 if x==7 else 0 if z==7 else 2][1]
# Exercise all remaining decoders, growth with live inputs, Stop and rotation.
tool(9)
status('Rotated around Z')
for i,(name,color) in enumerate(large):
    select(i,name,color)
    if i==0:
        d.wait('texture slots survive growth',lambda f:pixel(f,136,38)==images[1][1] and
               pixel(f,264,38)==images[2][1])
tool(6)
d.wait('generation running',lambda f:pixel(f,210,5)==(149,191,255))
tool(8)
status('Stopped')
d.key('esc')
run(d,'voxel /cube.vox')
d.move(970,675)
d.wait('VoxelEditor reads cube',lambda f:h['pixels'](f,[(426,82),(474,90),(426,90)])==
       ((255,0,0),(0,255,0),(0,0,254)))
d.key('esc')
print('PASS Vox Creator six texture formats, rotation, Stop, 296 exposed voxels, saved octree and VoxelEditor interoperability')
