#!/usr/bin/env python3
"""Build fNav's native implementation and import the original non-code assets."""
import argparse
import lzma
from pathlib import Path
from tempfile import TemporaryDirectory
from native_fasm import compile_c, fasm_source

app = Path(__file__).resolve().parents[1] / 'user/fnav'
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--clang', default='clang')
parser.add_argument('--assets', type=Path, help='KolibriOS data/common/File Managers/fNav')
args = parser.parse_args()
if args.assets:
    from PIL import Image
    for name in ['FNAV.SET', 'FNAV.EXT']:
        (app/name).write_text((args.assets/name).read_text(encoding='ascii').rstrip()+'\n')
    raw = (args.assets/'ABOUT.TXT').read_bytes()
    size = int.from_bytes(raw[4:8], 'little')
    assert raw[:4] == b'KPCK' and 0 < size < 65536
    codec = lzma.LZMADecompressor(format=lzma.FORMAT_RAW,
                                  filters=[dict(id=lzma.FILTER_LZMA1,dict_size=1<<20)])
    about = codec.decompress(b'\0'+raw[12:16][::-1]+raw[16:], size)
    assert len(about) == size
    (app/'ABOUT.TXT').write_text('\n'.join(s.rstrip() for s in about.decode('ascii').splitlines())+'\n')
    with Image.open(args.assets/'FNAV_FNT.PNG') as src:
        assert src.size == (96,144)
        font = src.convert('L')
        (app/'font.raw').write_bytes(bytes(
            sum(1<<x for x in range(6) if not font.getpixel((6*(i%16)+x,9*(i//16)+y)))
            for i in range(256) for y in range(9)))
    for name, size in [('ICN',(17,204)), ('CUR',(32,128))]:
        with Image.open(args.assets/('FNAV_'+name+'.PNG')) as src:
            assert src.size == size
            (app/(name+'.raw')).write_bytes(src.convert('RGBA').tobytes('raw','BGRA'))
with TemporaryDirectory() as directory:
    source = Path(directory)/'fnav.c'
    source.write_bytes((app/source.name).read_bytes())
    code = compile_c(source,args.clang,extra_flags=('-I'+str(app),))
    asm = fasm_source(code,'nav','nav_bss',read_only_tables=True)
    (app/'core.inc').write_text(asm.replace('end virtual\n','assert $ <= 0x1007ef000\nend virtual\n'))
