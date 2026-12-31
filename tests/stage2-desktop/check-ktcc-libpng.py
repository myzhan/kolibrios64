#!/usr/bin/env python3
"""Build upstream libpng in the guest, link it with zlib and exchange PNGs with Pillow."""
import argparse
from io import BytesIO
from pathlib import Path
import runpy
import tempfile
from PIL import Image

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']
PNG = runpy.run_path(str(ROOT/'tools/ktcc_archive.py'))['PNG']
CLASSIC = r'''
#include <png.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

_Static_assert(sizeof(png_uint_32)==4 && sizeof(png_size_t)==8,"PNG ABI");
enum { W=71, H=39 };
static png_byte pixels[H][W*2];
static png_bytep rows[H];

static int write_gray(const char *path) {
    FILE *f=fopen(path,"wb");
    png_structp p=png_create_write_struct(PNG_LIBPNG_VER_STRING,NULL,NULL,NULL);
    png_infop info=png_create_info_struct(p);
    if (!p || !info || !f) return 1;
    if (setjmp(png_jmpbuf(p))) return 2;
    png_init_io(p,f);
    png_set_IHDR(p,info,W,H,16,PNG_COLOR_TYPE_GRAY,PNG_INTERLACE_ADAM7,
                 PNG_COMPRESSION_TYPE_DEFAULT,PNG_FILTER_TYPE_DEFAULT);
    png_text comment={0};
    comment.compression=PNG_TEXT_COMPRESSION_zTXt;
    comment.key="Software";
    comment.text="KolibriOS64 KTCC";
    png_set_text(p,info,&comment,1);
    for (int y=0;y<H;++y) {
        rows[y]=pixels[y];
        for (int x=0;x<W;++x) {
            unsigned v=x*773+y*1987;
            pixels[y][2*x]=v>>8;
            pixels[y][2*x+1]=v;
        }
    }
    png_set_rows(p,info,rows);
    png_write_png(p,info,PNG_TRANSFORM_IDENTITY,NULL);
    png_destroy_write_struct(&p,&info);
    return fclose(f)!=0;
}

static int read_gray(const char *path) {
    FILE *f=fopen(path,"rb");
    png_structp p=png_create_read_struct(PNG_LIBPNG_VER_STRING,NULL,NULL,NULL);
    png_infop info=png_create_info_struct(p);
    if (!p || !info || !f) return 3;
    if (setjmp(png_jmpbuf(p))) {
        png_destroy_read_struct(&p,&info,NULL);
        fclose(f);
        return 4;
    }
    png_init_io(p,f);
    png_read_png(p,info,PNG_TRANSFORM_IDENTITY,NULL);
    if (png_get_image_width(p,info)!=W || png_get_image_height(p,info)!=H ||
        png_get_rowbytes(p,info)!=W*2 || png_get_bit_depth(p,info)!=16 ||
        png_get_interlace_type(p,info)!=PNG_INTERLACE_ADAM7) return 5;
    png_textp text=NULL;
    if (png_get_text(p,info,&text,NULL)!=1 || strcmp(text->key,"Software") ||
        strcmp(text->text,"KolibriOS64 KTCC")) return 6;
    png_bytepp decoded=png_get_rows(p,info);
    for (int y=0;y<H;y++) if (memcmp(decoded[y],pixels[y],W*2)) return 7;
    png_destroy_read_struct(&p,&info,NULL);
    return fclose(f)!=0;
}

int main(void) {
    int rc=write_gray("/gray.png");
    if (rc) return rc;
    if (read_gray("/cut.png")!=4) return 8;
    if ((rc=read_gray("/gray.png"))) return rc;
    puts("Adam7 gray16, zTXt and error recovery OK");
    return 0;
}
'''


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'],ROOT/'user/desktop-manifest.json')
    lib, alias = SDK+'LIB/LIBPNG16.A', SDK+'LIB/LIBPNG.A'
    maker, root = SDK+'TINY_LIBMAKER.C', SDK+'LIBPNG/'
    extra = {p: files[p] for p in (lib,alias,maker,SDK+'LIB/LIBZ.A')}
    for path, source in files.items():
        if path.startswith(root):
            extra[path] = source
            if path.endswith(('.C','.H')):
                extra['/libpng/'+path.split('/')[-1]] = source
    size = (157,91)
    indexed = Image.frombytes('P',size,bytes((i*17+i//317)%256 for i in range(size[0]*size[1])))
    indexed.putpalette(bytes((i*37+i//7)&255 for i in range(768)))
    indexed.info['transparency'] = bytes(range(256))
    indexed.save(work/'palette.png')
    expected = indexed.convert('RGBA').tobytes()
    (work/'classic.c').write_text(CLASSIC)
    (work/'cut.png').write_bytes((work/'palette.png').read_bytes()[:39])
    extra.update({'/'+name:work/name for name in ('classic.c','cut.png','palette.png')})
    commands = []
    def add(cmd, status=0, marker=b''):
        commands.append((cmd,status,marker))

    add(f'{maker} -o /maker.bin')
    units = PNG.units()
    for name in units:
        add(f'-Werror {PNG.flags(name)} -c libpng/{name}.c -o /{name}.o')
    add('!/maker.bin rcs /local.a '+' '.join('/'+n+'.o' for n in units))
    add('@'+root.lower()+'build.rsp -MD -o /all.o')
    for tag,library in [('sdk','-lpng16'),('alias','-lpng'),('rebuilt','/local.a'),('all','/all.o')]:
        add(f'-Werror {root}PNGCOPY.C {library} -lz -lm -o /copy.bin')
        add(f'!/copy.bin /palette.png /{tag}.png',0,b'157x91 RGBA')
    add('!/copy.bin /cut.png /sdk.png',1,b'PNG conversion failed')
    add('!/copy.bin /missing.png /sdk.png',1,b'PNG conversion failed')
    add('-Werror /classic.c /local.a -lz -lm -o /classic.bin')
    add('!/classic.bin',0,b'Adam7 gray16, zTXt and error recovery OK')
    results = suite['run_batch'](work,bin_dir,extra,[cmd for cmd,_,_ in commands],memory=384)
    for (cmd,status,marker),(code,log) in zip(commands,results,strict=True):
        assert code==status and marker in log, (cmd,code,log[-600:])
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    archive = fs.read('/LOCAL.A')
    PNG.check_exports(archive)
    assert archive == fs.read(lib) == fs.read(alias)
    deps = fs.read('/ALL.D').upper()
    assert fs.read('/ALL.O').startswith(b'\x7fELF\x02\x01')
    for name in units:
        assert (root+name.upper()+'.C').encode() in deps,name
    for tag in ('SDK','ALIAS','REBUILT','ALL'):
        data = fs.read('/'+tag+'.PNG')
        with Image.open(BytesIO(data)) as image:
            assert image.mode=='RGBA' and image.size==size
            assert image.tobytes()==expected, tag
    gray = fs.read('/GRAY.PNG')
    assert gray[24:26] == b'\x10\x00' and gray[28]==1 and b'zTXt' in gray
    with Image.open(BytesIO(gray)) as image:
        assert image.size==(71,39) and image.info['Software']=='KolibriOS64 KTCC'
        assert all(image.getpixel((x,y))==(x*773+y*1987)&65535 for y in range(39) for x in range(71))
    print('PASS libpng,',len(units),'C units,',PNG.exports,'exports,',len(archive),'identical archive bytes')
    print('PASS two-way palette, alpha, RGBA, Adam7 gray16, zTXt, setjmp and truncated-input recovery')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-libpng.') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
