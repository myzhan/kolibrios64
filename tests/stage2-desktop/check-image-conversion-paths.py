#!/usr/bin/env python3
"""Take an indexed PNG through KTCC, Image Transform and zSea at their installed paths."""
import argparse
from io import BytesIO
from pathlib import Path
import runpy
import tempfile
from PIL import Image

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']
TRANSFORM = '/KOLIBRIOS/MEDIA/IMG_TRANSFORM'
ZSEA = '/KOLIBRIOS/MEDIA/ZSEA/ZSEA'


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'],ROOT/'user/desktop-manifest.json')
    keep = (TRANSFORM, ZSEA, '/SYS/File Managers/OPENDIAL', '/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN',
            '/PROGRAMS/TCC.BIN', SDK+'LIB/LIBPNG16.A', SDK+'LIB/LIBZ.A', SDK+'LIB/LIBM.A',
            SDK+'LIB/LIBTCC1.A', SDK+'LIB/SETJMP.O', SDK+'LIBPNG/PNGCOPY.C')
    manifest = {key:files[key] for key in keep}
    manifest.update((p,v) for p,v in files.items() if p.startswith(SDK+'INCLUDE/'))
    # Every column and every row changes color. The expected raster is
    # computed directly from source indices, independent of the PNG encoder.
    src = Image.new('P',(256,128))
    src.putpalette(bytes((i*67+i//9)%256 for i in range(768)))
    src.putdata([(x+y*19+x*y//32)%256 for y in range(128) for x in range(256)])
    src.save(work/'in.png')
    original = src.convert('RGB')
    manifest['/IN.PNG'] = work/'in.png'
    # KTCC response files keep spaces in names. Each line is one argument.
    (work/'build.rsp').write_text('-Werror\n'+SDK+'LIBPNG/PNGCOPY.C\n-lpng16\n-lz\n-lm\n')
    manifest['/BUILD.RSP'] = work/'build.rsp'
    disk = work/'disk.img'
    disk.write_bytes(suite['builder']['build_image'](manifest=manifest,include_roms=False)[0])

    def read(name):
        return suite['fat']['Fat32'](disk.read_bytes(),long_names=True).read(name)

    art = work/'vm'
    with suite['setup']['machine'](art,bin_dir,disk,pcie=True,memory=256):
        ui,run,line,_ = suite['ktcc']['compiler_session'](art,disk)
        desktop = suite['ktcc']['session']
        def pixel(label,x,y,rgb):
            ui.wait(label,lambda f: desktop['pixels'](f,[(x,y)])==(rgb,))

        run('tcc @/build.rsp -o /test.bin')
        line('TCC: /test.bin')
        line('[Program exited] Status 0')
        ui.key('esc')
        program = read('/TEST.BIN')
        assert program.startswith(b'K64APP01')
        print('PASS KTCC pngcopy',len(program),'bytes')
        run('term --exec /test.bin /in.png /card.png')
        line('[Program exited] Status 0')
        ui.key('esc')
        with Image.open(BytesIO(read('/CARD.PNG'))) as image:
            assert image.mode=='RGBA' and image.tobytes()==original.convert('RGBA').tobytes()
        print('PASS KTCC libpng expanded an indexed PNG to RGBA')
        run(TRANSFORM.lower()+' /card.png')
        pixel('original image',192,292,original.getpixel((100,50)))
        for i,(x,y) in enumerate(((32,16),(224,16),(224,112),(32,112)),1):
            ui.move(92+x,242+y)
            ui.key(str(i))
        ui.click(90,59)
        ui.click(115,59)
        ui.move(970,675)
        pixel('scaled preview',172,250,original.getpixel((92,22)))
        ui.key('ctrl-s')
        ui.wait('Save file',lambda f: any(desktop['runtime']['caption_at'](f,'Save file',x,y)
                                          for x,y in ((200,204),(328,324),(328,320))))
        ui.key('f4')
        for key in ('f','l','a','t','dot','p','n','g','ret'):
            ui.key(key)
        def saved(_):
            try:
                return bool(read('/FLAT.PNG'))
            except (suite['fat']['Fat32Error'],KeyError):
                return False
        ui.wait('saved PNG',saved)
        expected = b''.join(bytes(original.getpixel((32+(6*x+3)//8,16+(6*y+3)//8)))
                            for y in range(128) for x in range(256))
        with Image.open(BytesIO(read('/FLAT.PNG'))) as image:
            assert image.size==(256,128) and image.convert('RGB').tobytes()==expected
        print('PASS',TRANSFORM,'four control points, scale, save, all 32768 pixels')
        ui.key('esc')
        run(ZSEA.lower()+' /flat.png')
        # The desktop can stagger this window after the editor exits.
        # Locate both 76-pixel letterbox bars around the fitted 456x228 image.
        def fit(frame):
            bar = bytes((17,25,31))*76
            pos = frame.find(bar)
            while pos>=0:
                if pos%3 == 0 and all(frame[i:i+len(bar)]==bar
                        for r in (0,113,227) for i in (pos+r*3072,pos+r*3072+532*3)):
                    return pos//3%1024-16, pos//3072-46
                pos = frame.find(bar,pos+3)
        left,top = ui.wait('zSea fit viewport',fit)
        ui.key('i')
        def info(text,x,y,ink):
            glyph = desktop['runtime']['glyph_line'](text,bytes.fromhex(ink),bytes.fromhex('263b4c'))
            stride = len(text)*24
            start = ((top+y)*1024+left+x)*3
            ui.wait('zSea '+text,lambda f: all(
                f[start+r*3072:start+r*3072+stride]==glyph[r*stride:(r+1)*stride] for r in range(16)))
        info('File info',28,56,'ade8f4')
        info('256',140,138,'e9edf2')
        info('128',140,164,'e9edf2')
        ui.key('esc')
        ui.key('slash')
        def unscaled(rgb):
            start = ((top+96)*1024+left+192)*3
            return all(rgb[start+y*3072:start+y*3072+768]==expected[y*768:(y+1)*768]
                                    for y in range(128))
        ui.wait('zSea exact image at 100 percent',unscaled)
        ui.key('shift-equal')
        ui.wait('zSea zoom',lambda f:not unscaled(f))
        ui.key('minus')
        ui.wait('zSea restored 100 percent',unscaled)
        assert read('/IN.PNG')==(work/'in.png').read_bytes()
        print('PASS',ZSEA,'file information, exact preview, zoom and restore')


if __name__=='__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-conversion.') as d:
        check(Path(d),p.parse_args().bin_dir.resolve())
