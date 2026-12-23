#!/usr/bin/env python3
"""Exercise IconEdit from the Graphics menu and verify BMP and PNG exports."""

import argparse
from io import BytesIO
from pathlib import Path
import runpy
import struct
import tempfile
import time

from PIL import Image
from fixture_manifest import fixture_manifest

desktop = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
ROOT = desktop['ROOT']
model = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))
Fat32 = model['Fat32']
CLIENT_X, CLIENT_Y = 100, 124


def source():
    image = Image.new('RGB', (32, 32))
    image.putdata([(x * 7, y * 7, (x + y) * 4) for y in range(32) for x in range(32)])
    return image


def prepare(disk):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as temporary:
        scratch = Path(temporary)
        bottom_up = BytesIO()
        source().save(bottom_up, format='BMP')
        top_down = bytearray(bottom_up.getvalue())
        struct.pack_into('<i', top_down, 22, -32)
        top_down[54:] = b''.join(top_down[i:i + 96] for i in range(len(top_down) - 96, 53, -96))
        good = scratch / 'write.bmp'
        good.write_bytes(top_down)
        bad = scratch / 'bad.bmp'
        struct.pack_into('<I', top_down, 10, len(top_down) - 1)
        bad.write_bytes(top_down)
        manifest.update({'/WRITE.BMP': good, '/BAD.BMP': bad})
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])


def check(art, disk):
    ui = desktop['Desktop'](art)

    def click(x, y):
        ui.click(CLIENT_X + x, CLIENT_Y + y)

    def wait_pixels(label, points, colors):
        ui.move(915, 606)
        ui.wait(label, lambda frame: desktop['pixels'](frame, points) == tuple(colors))

    def preview(label, x, y, color):
        wait_pixels(label, [(CLIENT_X + 462 + x, CLIENT_Y + 340 + y)], [color])

    def type_path(value):
        ui.key('f4')
        for key in value:
            ui.key({'/': 'slash', '.': 'dot'}.get(key, key))
        ui.key('ret')

    ui.click(32, 754)
    ui.click(100, 414)                 # Graphics
    ui.click(300, 648)                 # IconEdit
    expected = source()
    preview('top-down BMP appears in the live icon preview', 3, 28, expected.getpixel((3, 28)))
    # A compact client must change the zoom, move hit targets and keep
    # the actual raster at its original resolution. Maximize and restore
    # must not overwrite the preferred zoom or normal window geometry.
    ui.drag((795,635),(611,486))
    wait_pixels('minimum client and relocated palette',
                [(657,527),(CLIENT_X+316+185,CLIENT_Y+211),(CLIENT_X+322+3,CLIENT_Y+340+28)],
                [(120,134,144),(255,255,0),expected.getpixel((3,28))])
    click(501,211)
    click(42+8*2+3,73+8*4+3)
    wait_pixels('compact grid hit test',[(CLIENT_X+324,CLIENT_Y+344)],[(255,255,0)])
    ui.click(624,112)
    wait_pixels('maximized native preview',[(786+2,24+340+4)],[(255,255,0)])
    ui.click(988,12)
    wait_pixels('restored compact client',[(657,527)],[(120,134,144)])
    ui.drag((655,525),(795,635))
    ui.key('ctrl-z')
    preview('history survives resizing',2,4,expected.getpixel((2,4)))
    wait_pixels('restored preferred zoom',[(CLIENT_X+64+11*3+1,CLIENT_Y+80+11*6+1)],
                [expected.getpixel((3,6))])

    def grid(x,y):
        return CLIENT_X+64+11*x+4,CLIENT_Y+80+11*y+4

    def right(x,y):
        ui.move(*grid(x,y))
        for buttons in (2,0):
            desktop['runtime']['monitor'](art,f'mouse_button {buttons}')
            time.sleep(.15)

    # Decode each original monochrome CUR independently of the OS loader.
    for key,name in zip('iflrbsp',('pipette','fill','line','rectangle','bar','select','pencil')):
        cur=(ROOT/'user/iconedit/cursors'/(name+'.cur')).read_bytes()
        hot_x,hot_y=struct.unpack_from('<HH',cur,10)
        x,y=grid(12,13)
        points=[]
        colors=[]
        for j in range(32):
            for i in range(32):
                offset=(31-j)*4+i//8
                bit=128>>(i%8)
                if not cur[198+offset]&bit:
                    start=66 if cur[70+offset]&bit else 62
                    points.append((x-hot_x+i,y-hot_y+j))
                    colors.append(tuple(cur[start:start+3][::-1]))
        assert points
        ui.key(key)
        ui.move(x,y)
        ui.wait(name+' cursor and hotspot',lambda f:desktop['pixels'](f,points)==tuple(colors))

    yellow=(255,255,0)
    secondary=(191,202,210)
    def palette(label,points,colors):
        wait_pixels(label,[(CLIENT_X+456+x,CLIENT_Y+y) for x,y in points],colors)
    white,black=(255,255,255),(0,0,0)
    palette('upstream palette order and contiguous cells',
            [(0,135),(17,152),(18,135),(233,296)],
            [white,white,(255,204,229),(51,0,0)])
    click(456+10*18+5,135+4*18+5)
    ramp=[(0,80),(39,80),(79,80),(156,80),(233,80)]
    shades=[white,(255,255,130),yellow,(127,127,0),black]
    palette('brightness pivot and gradient marker',ramp+[(79,71)],shades+[black])
    click(456+39,80)
    palette('sample changes the marker without rebuilding the ramp',
            ramp+[(39,71),(5,50),(122,50),(5,110),(22,110)],
            shades+[black,shades[1],secondary,shades[1],yellow])
    click(456+22,110)
    palette('recent color restores the primary swatch',[(5,50)],[yellow])
    click(456+72,51)
    wait_pixels('open system RGB dialog',[(215,204)],[(255,0,0)])
    for key in ('tab','1','2','3','4','5','6','ret'):
        ui.key(key)
    custom=(18,52,86)
    palette('RGB value accepted',[(5,50),(122,50),(5,110)],[custom,secondary,custom])
    click(456+117+72,51)
    wait_pixels('secondary picker shares recent colors',[(215,204),(608,224)],[(255,0,0),custom])
    ui.click(608,224)
    ui.key('esc')
    palette('cancel leaves both colors unchanged',[(5,50),(122,50)],[custom,secondary])
    click(456+22,110)
    palette('recent yellow for pencil',[(5,50)],[yellow])
    ui.click(*grid(5,7))
    expected.putpixel((5,7),yellow)
    preview('palette color paints the enlarged grid and live icon',5,7,yellow)
    right(6,8)
    expected.putpixel((6,8),secondary)
    preview('right button paints the secondary color',6,8,secondary)
    # ShowWindow_TestIcon uses the selected secondary color as a key.
    # Swap it with yellow to distinguish it from the default gray.
    click(476, 52)
    palette('swap preview transparency key', [(5,50),(122,50)], [secondary,yellow])
    ui.key('ctrl-t')
    def four_backgrounds(frame):
        wallpaper, work = desktop['pixels'](frame, [(0,0),(CLIENT_X+32,CLIENT_Y+40)])
        for i, bg in enumerate((black,white,wallpaper,work)):
            x = CLIENT_X+160+(i%2)*128
            y = CLIENT_Y+176+(i//2)*128
            if desktop['pixels'](frame, [(x-4,y-4),(x+5,y+7),(x+6,y+8)]) != (bg,bg,secondary):
                return False
        return True
    ui.wait('four backgrounds use the current transparency key', four_backgrounds)
    ui.key('esc')
    click(476, 52)
    palette('restore swatches after Test', [(5,50),(122,50)], [yellow,secondary])
    preview('test leaves original pixels intact',5,7,yellow)

    # Sample the two solid swatches, inspecting the live preview without
    # moving the pointer away from the source until the tool has exited.
    def sample(x, color):
        ui.move(CLIENT_X+x, CLIENT_Y+54)
        point = (CLIENT_X+462+10, CLIENT_Y+340+12)
        ui.wait('live screen sample '+str(color),
                lambda f: desktop['pixels'](f,[point]) == (color,))

    ui.key('ctrl-z')
    preview('prepare a redo entry',6,8,source().getpixel((6,8)))
    ui.key('q')
    sample(476,yellow)
    sample(593,secondary)
    ui.key('esc')
    preview('cancel capture restores the canvas',10,12,expected.getpixel((10,12)))
    ui.key('ctrl-y')
    preview('canceled capture kept redo',6,8,secondary)
    ui.key('q')
    sample(476,yellow)
    ui.key('ret')
    preview('Enter commits capture',10,12,yellow)
    ui.key('ctrl-z')
    preview('one undo removes the complete capture',10,12,expected.getpixel((10,12)))
    ui.key('q')
    sample(593,secondary)
    click(593,54)
    preview('click commits capture',10,12,secondary)
    ui.key('ctrl-z')
    preview('undo click capture',10,12,expected.getpixel((10,12)))
    click(286,11)
    expected=expected.transpose(Image.Transpose.FLIP_TOP_BOTTOM)
    preview('vertical flip',5,24,yellow)
    click(256,11)
    expected=expected.transpose(Image.Transpose.FLIP_LEFT_RIGHT)
    preview('horizontal flip',26,24,yellow)
    for turn in range(2):
        ui.key('ctrl-r')
        expected=expected.transpose(Image.Transpose.ROTATE_270)
    preview('two clockwise turns',5,7,yellow)
    ui.key('ctrl-right')
    preview('shift',6,7,yellow)
    ui.key('ctrl-z')
    preview('undo shift',5,7,yellow)
    type_path('/bad.bmp')
    ui.key('f3')
    preview('invalid bitmap preserves the current icon', 5, 7, (255, 255, 0))
    type_path('/out.bmp')
    ui.key('f2')
    click(541,12)
    preview('clear icon',5,7,secondary)
    ui.key('f3')
    preview('saved bitmap reloads', 5, 7, (255, 255, 0))
    click(647,13)
    point = (851, 500)
    wait_pixels('icon tiles the desktop', [point],
                [expected.getpixel(tuple(value % 32 for value in point))])
    with Image.open(BytesIO(Fat32(disk.read_bytes()).read('/OUT.BMP'))) as saved:
        assert saved.size == expected.size and saved.convert('RGB').tobytes() == expected.tobytes()
    # Compare the whole unshaded preview, including the background under
    # intermediate drag positions and pixels outside transformed selections.
    def raster(label, image):
        points=[(CLIENT_X+462+x,CLIENT_Y+340+y) for y in range(32) for x in range(32)]
        wait_pixels(label,points,list(image.getdata()))

    ui.key('s')
    ui.drag(grid(12,12),grid(10,10))
    tint=tuple(a*64//255+b*191//255 for a,b in zip(expected.getpixel((11,11)),(170,229,239)))
    wait_pixels('reversed selection shading',[grid(11,11),grid(9,11)],[tint,expected.getpixel((9,11))])
    part=expected.crop((10,10,13,13))
    moved=expected.copy()
    moved.paste(part,(16,16))
    ui.drag(grid(11,11),grid(17,17))
    raster('drag keeps the source',moved)
    ui.key('v')
    origin=expected.copy()
    origin.paste(part,(0,0))
    raster('move to origin restores previous background',origin)
    ui.key('ctrl-z')
    raster('undo move to origin',moved)
    ui.key('ctrl-z')
    raster('single undo for the entire drag',expected)
    ui.drag(grid(10,10),grid(12,12))
    desktop['runtime']['monitor'](art,'sendkey shift 1500')
    time.sleep(.12)
    ui.drag(grid(11,11),grid(21,21))
    cut=expected.copy()
    cut.paste(secondary,(10,10,13,13))
    cut.paste(part,(20,20))
    raster('Shift drag clears the source',cut)
    time.sleep(1.1)
    ui.key('ctrl-z')
    raster('undo Shift drag',expected)
    ui.drag(grid(10,10),grid(12,12))
    ui.key('ctrl-right')
    shifted=part.copy()
    shifted.paste(part.crop((2,0,3,3)),(0,0))
    shifted.paste(part.crop((0,0,2,3)),(1,0))
    local=expected.copy()
    local.paste(shifted,(10,10))
    raster('wrap only within selection',local)
    click(256,11)
    flipped=shifted.transpose(Image.Transpose.FLIP_LEFT_RIGHT)
    local.paste(flipped,(10,10))
    raster('flip only within selection',local)
    ui.key('ctrl-r')
    local.paste(flipped.transpose(Image.Transpose.ROTATE_270),(10,10))
    raster('turn only within selection',local)
    ui.key('delete')
    local.paste(secondary,(10,10,13,13))
    raster('delete only selected pixels',local)
    ui.key('f3')
    raster('reload after local edits',expected)
    ui.drag(grid(28,30),grid(31,31))
    ui.key('ctrl-r')
    local=expected.copy()
    local.paste(expected.crop((28,30,32,32)).transpose(Image.Transpose.ROTATE_270),(28,28))
    raster('rectangular rotation at bottom edge',local)
    ui.key('ctrl-z')
    ui.key('ctrl-a')
    ui.key('ctrl-right')
    preview('wrap full selection',0,0,expected.getpixel((31,0)))
    ui.key('ctrl-z')
    raster('restore after select all',expected)
    ui.key('p')
    # A drag is one history operation. Filling inside must stop at the outline.
    click(541,12)
    ui.key('r')
    ui.drag(grid(2,3),grid(8,7))
    preview('rectangle',8,4,yellow)
    preview('empty rectangle center',3,4,secondary)
    ui.key('z')
    preview('undo entire rectangle',8,4,secondary)
    ui.key('y')
    preview('redo rectangle',8,4,yellow)
    ui.key('f')
    ui.click(*grid(4,4))
    preview('flood fills center',3,4,yellow)
    preview('flood respects border',9,4,secondary)
    ui.key('s')
    ui.drag(grid(2,3),grid(8,7))
    ui.key('ctrl-c')
    click(541,12)
    ui.key('ctrl-v')
    preview('paste selection at origin',0,0,yellow)
    preview('paste bounds',7,0,secondary)
    ui.drag(grid(0,0),grid(29,31))
    pasted=Image.new('RGB',(32,32),secondary)
    pasted.paste(yellow,(25,27,32,32))
    raster('pasted selection clamps to canvas and restores background',pasted)
    ui.key('v')
    preview('pasted selection returns to origin',0,0,yellow)
    ui.key('s')
    ui.drag(grid(0,0),grid(8,5))
    click(398,12)
    ui.key('ctrl-r')
    type_path('/crop.png')
    ui.key('f2')
    def exported(_):
        try:
            data=Fat32(disk.read_bytes()).read('/CROP.PNG')
            with Image.open(BytesIO(data)) as png:
                return png.convert('RGB')
        except (ValueError, OSError, KeyError, model['Fat32Error']):
            return None
    saved=ui.wait('rotated PNG stored on disk',exported)
    cropped=Image.new('RGB',(9,6),secondary)
    cropped.paste(yellow,(0,0,7,5))
    expected=cropped.transpose(Image.Transpose.ROTATE_270)
    assert saved.size==expected.size and saved.tobytes()==expected.tobytes()
    click(650,318)
    for key in ('1','2','x','8','ret'):
        ui.key(key)
    preview('resize retains the top left',1,2,yellow)
    preview('resize extends with secondary color',11,7,secondary)
    ui.key('ctrl-s')
    def numbered(_):
        try:
            data=Fat32(disk.read_bytes()).read('/ICON_1.PNG')
            with Image.open(BytesIO(data)) as png:
                return png.convert('RGB')
        except (ValueError, OSError, KeyError, model['Fat32Error']):
            return None
    resized=ui.wait('numbered PNG export',numbered)
    expanded=Image.new('RGB',(12,8),secondary)
    expanded.paste(expected,(0,0))
    assert resized.size==expanded.size and resized.tobytes()==expanded.tobytes()
    ui.key('ctrl-shift-s')
    ui.wait('IconEdit Save As',lambda f:any(desktop['runtime']['caption_at'](f,'Save file',x,y)
            for x,y in ((200,204),(328,324),(328,320))))
    for key in ('ctrl-a','c','o','p','y','dot','b','m','p','ret'):
        ui.key(key)
    def copy_saved(_):
        try:
            volume=Fat32(disk.read_bytes())
            with Image.open(BytesIO(volume.read('/COPY.BMP'))) as copy:
                return copy.format=='BMP' and copy.convert('RGB').tobytes()==expanded.tobytes()
        except (ValueError, OSError, KeyError, model['Fat32Error']):
            return False
    ui.wait('Save As preserves the resized image in BMP',copy_saved)
    print('PASS IconEdit live capture, four backgrounds, palette, drawing, transforms, history, clipboard, crop, BMP, PNG and desktop tile')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('first', type=Path)
    parser.add_argument('disk', type=Path, nargs='?')
    parser.add_argument('--prepare', action='store_true')
    args = parser.parse_args()
    if args.prepare:
        prepare(args.first)
    else:
        check(args.first, args.disk)
