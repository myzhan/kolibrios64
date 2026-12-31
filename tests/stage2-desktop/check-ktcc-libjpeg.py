#!/usr/bin/env python3
"""Rebuild IJG 6b and its tools in KTCC and check both directions with Pillow."""
import argparse
from io import BytesIO
from pathlib import Path
import runpy
import tempfile

from PIL import Image

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']
JPEG = runpy.run_path(str(ROOT/'tools/ktcc_archive.py'))['JPEG']
TOOLS = ('cjpeg','djpeg','jpegtran','rdjpgcom','wrjpgcom')


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'],ROOT/'user/desktop-manifest.json')
    lib, maker, root = SDK+'LIB/LIBJPEG.A', SDK+'TINY_LIBMAKER.C', SDK+'LIBJPEG/'
    recipes = {tool:SDK+'BUILD/'+tool.upper()+'.RSP' for tool in TOOLS}
    extra = {p: files[p] for p in (lib,maker,*recipes.values())}
    for path, source in files.items():
        if path.startswith((root, SDK+'JPEG/')):
            extra[path] = source
        if path.startswith(root) and path.endswith(('.C','.H')):
            # Match compilation paths in the distributed archive.
            extra['/libjpeg/'+path.split('/')[-1]] = source
    size = (96,64)
    rgb = Image.frombytes('RGB', size, bytes(v for y in range(64) for x in range(96)
                                            for v in (2*x,3*y,x+y)))
    rgb.save(work/'in.ppm')
    rgb.save(work/'host.jpg',quality=90,progressive=True)
    rgb.convert('L').save(work/'gray.jpg',quality=95)
    (work/'bad.jpg').write_bytes(b'not a jpeg')
    (work/'keep.jpg').write_bytes(b'existing file')
    for name in ('in.ppm','host.jpg','gray.jpg','bad.jpg','keep.jpg'):
        extra['/'+name] = work/name
    commands = []
    def add(cmd, status=0, marker=b''):
        commands.append((cmd,status,marker))

    add(f'{maker} -o /maker.bin')
    units = JPEG.units()
    for name in units:
        add(f'-Werror {JPEG.flags(name)} -c libjpeg/{name}.c -o /{name}.o')
    add('!/maker.bin rcs /local.a '+' '.join('/'+n+'.o' for n in units))
    add('@'+root.lower()+'build.rsp -MD -o /all.o')
    for tool, recipe in recipes.items():
        add('@'+recipe.lower()+' -MD -o /'+tool)
    add('!/cjpeg -quality 95 -sample 1x1 -optimize -progressive /in.ppm /a.jpg')
    add('!/djpeg -ppm /a.jpg /out.ppm')
    add('!/wrjpgcom -comment K64-IJG /a.jpg /marked.jpg')
    add('!/rdjpgcom /marked.jpg',0,b'K64-IJG')
    add('!/jpegtran -copy all -rotate 90 /marked.jpg /r.jpg')
    add('!/jpegtran -copy all -rotate 270 /r.jpg /back.jpg')
    add('!/djpeg -bmp -scale 1/2 -outfile /thumb.bmp /host.jpg')
    add('!/djpeg -ppm /gray.jpg /gray.pgm')
    add('!/djpeg /bad.jpg /bad.ppm',1,b'Not a JPEG file')
    add('!/cjpeg /in.ppm /keep.jpg',1,b"can't open")
    for tag, library in [('local','/local.a'),('all','/all.o')]:
        rsp = work/(tag+'.rsp')
        rsp.write_text((ROOT/files[recipes['djpeg']]).read_text().replace('-ljpeg',library))
        extra['/'+rsp.name] = rsp
        add('@/'+rsp.name+' -o /decode')
        add('!/decode -ppm /a.jpg /'+tag+'.ppm')
    results = suite['run_batch'](work,bin_dir,extra,[cmd for cmd,_,_ in commands],memory=384)
    for (cmd,status,marker),(code,log) in zip(commands,results,strict=True):
        assert code==status and marker in log, (cmd,code,log[-600:])
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    archive = fs.read('/LOCAL.A')
    JPEG.check_exports(archive)
    assert archive == fs.read(lib)
    deps = fs.read('/ALL.D').upper()
    assert fs.read('/ALL.O').startswith(b'\x7fELF\x02\x01')
    for name in units:
        assert (root+name.upper()+'.C').encode() in deps,name
    for tool in TOOLS:
        assert (SDK+'JPEG/'+tool.upper()+'.C').encode() in fs.read('/'+tool.upper()+'.D').upper()
    assert fs.read('/KEEP.JPG') == b'existing file'
    assert fs.read('/LOCAL.PPM') == fs.read('/ALL.PPM') == fs.read('/OUT.PPM')
    def read(name):
        image = Image.open(BytesIO(fs.read('/'+name)))
        image.load()
        return image
    def compare(a,b,tolerance):
        assert a.size==b.size and a.mode==b.mode,(a.size,b.size,a.mode,b.mode)
        error=max(abs(x-y) for x,y in zip(a.tobytes(),b.tobytes(),strict=True))
        assert error<=tolerance,(a.format,b.format,error)
    encoded = read('A.JPG')
    assert encoded.info.get('progressive') or encoded.info.get('progression')
    compare(encoded,rgb,4)
    compare(read('OUT.PPM'),encoded,1)
    compare(read('GRAY.PGM'),read('GRAY.JPG'),1)
    compare(read('R.JPG'),encoded.transpose(Image.Transpose.ROTATE_270),3)
    compare(read('BACK.JPG'),encoded,0)
    assert b'K64-IJG' in fs.read('/BACK.JPG')
    thumb = read('THUMB.BMP')
    assert thumb.format=='BMP'
    compare(thumb,read('HOST.JPG').resize((48,32)),6)
    print('PASS libjpeg,',len(units),'C units,',JPEG.exports,'exports,',len(archive),'identical archive bytes')
    print('PASS five IJG tools, progressive JPEG, grayscale, BMP, rotation, comments and I/O errors')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-libjpeg.') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
