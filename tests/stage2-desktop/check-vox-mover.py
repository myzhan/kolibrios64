"""Drive Vox Mover through APP+, verify wrapped coordinates in the file and editor."""
from pathlib import Path
import runpy
import sys
import tempfile
from fixture_manifest import fixture_manifest

h=runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
root=h['ROOT']
header=bytes([2,0,0,0,*range(8)])
original=header+bytes.fromhex('00000081 0000ff01 0000ff00 ff000080 ff000000')
if sys.argv[2]=='--prepare':
    build=runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files=fixture_manifest(build,root/'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as directory:
        source=Path(directory)/'CORNERS.VOX'
        source.write_bytes(original)
        files['/CORNERS.VOX']=source
        Path(sys.argv[1]).write_bytes(build['build_image'](manifest=files)[0])
    sys.exit()

d=h['Desktop'](Path(sys.argv[1]))
disk=Path(sys.argv[2])
fat=runpy.run_path(str(root/'tests/stage2-fs/fat32_model.py'))['Fat32']
run=runpy.run_path(str(Path(__file__).with_name('check-ac97snd.py')))['run_command']
h['open_additional_panel'](d)
h['launch_additional_app'](d,'VoxMover')
d.move(970,675)


def pixel(f,x,y):
    return h['pixels'](f,[(10+x,34+y)])[0]


def tool(k):
    d.click(25+25*k+5*(k>=3),49)
    d.move(970,675)


def dialog(title):
    d.wait(title,lambda f:any(h['runtime']['caption_at'](f,title,x,y)
                              for x,y in ((200,204),(328,324),(328,320))))


active=(36,87,164)
red=(255,0,0)
blue=(0,0,255)
d.wait('Vox Mover',lambda f:pixel(f,235,5)==active and pixel(f,737,507)==(120,134,144))
tool(1)
dialog('Open file')
# Files applies the VOX filter before paginating and keeps directories.
entries=fat(disk.read_bytes(),long_names=True).root()
visible=[e for e in entries if e.is_dir or e.name.lower().endswith('.vox')]
index=next(j for j,e in enumerate(visible) if e.name=='CORNERS.VOX')
for _ in range(index//11):
    d.key('right')
for _ in range(index%11):
    d.key('down')
d.key('ret')
d.wait('source origin',lambda f:pixel(f,405,60)==red)
for k in (5,12,15,16,11):
    tool(k)
d.wait('Z rotation, X- Y+ Z-',lambda f:pixel(f,422,52)==blue and pixel(f,285,5)==active)
d.key('pgup')
d.wait('red on plane one',lambda f:pixel(f,417,47)==red)
d.key('ret')
d.wait('repeat from original',lambda f:pixel(f,417,47)==red)
tool(10)
d.wait('supersampling',lambda f:pixel(f,260,5)==active)
d.key('f2')
dialog('Save file')
d.key('f4')
for c in 'moved.vox':
    d.key('dot' if c=='.' else c)
d.key('ret')
d.wait('saved',lambda f:any(e.name.lower()=='moved.vox' for e in fat(disk.read_bytes()).root()))
fs=fat(disk.read_bytes())
assert fs.read('/CORNERS.VOX')==original
raw=fs.read('/MOVED.VOX')
assert raw==header+bytes.fromhex('00000020 0000ff42 ff000000 0000ff00'),raw.hex()
d.key('esc')
run(d,'voxel /moved.vox')
d.move(970,675)
d.wait('blue at 3,0,2 in editor',lambda f:h['pixels'](f,[(442,90)])==(blue,))
d.key('pgup')
d.wait('red at 2,1,3 in editor',lambda f:h['pixels'](f,[(434,82)])==(red,))
d.key('esc')
print('PASS Vox Mover rotation, signed offsets, repeated preview, save and VoxelEditor')
