#!/usr/bin/env python3
"""Generate native Dungeons of Augastes from the original level and textures."""
import argparse
import lzma
from pathlib import Path
import re
import tempfile
import subprocess

from PIL import Image
from native_fasm import compile_c, fasm_source

ROOT = Path(__file__).resolve().parents[1]
APP = ROOT / 'user/dungeons'


def level_header(path):
    level = path.read_text('cp866')
    width, height = map(int, re.findall(r'\.(?:Width|Height)\s*= (\d+)', level))
    x, y = map(int, re.search(r'>, <(\d+), (\d+)>, AKODE_DIRECTION.SOUTH', level).groups())
    grid = [s.replace(',', '') for s in re.findall('^dd (.+)$', level, re.M)]
    assert len(grid) == height and all(len(row) == width for row in grid)
    lines = [f'enum {{ MAP_W={width}, MAP_H={height}, START_X={x}, START_Y={y} }};',
             'static const char grid[] =', *(f'    "{row}"' for row in grid), '    ;']
    objects = re.findall(r'\.([A-Za-z0-9]+)\s+akode.Object\s+textures.\w+, <(\d+), (\d+)>, 1, (\d)', level)
    assert len(objects) == 6
    lines.append('static const struct Object objects[] = {')
    lines.extend(f'    {{{name},{x},{y},{lit}}},' for name,x,y,lit in objects)
    lines.append('};')
    for proc in level.split('proc level1.')[1:]:
        name = proc.split()[0]
        for key,body in re.findall(r'\.(message\w*)\s+langstr0 ru_RU, <(.*?)>', proc, re.S):
            text = '\n'.join(s.rstrip() for s in re.findall("'([^']+)'",body))
            assert text and all(len(line)<=55 for line in text.splitlines())
            encoded = ''.join(f'\\{c:03o}' for c in text.encode('cp866'))
            lines.append(f'static const char {name}_{key}[] = "{encoded}";')
    return lines


def assets(source):
    path = source / 'Resources/Textures'
    entries = re.findall(r"\.(\w+)\s+TextureImage\s+[^,]+, '([^']+)'", (path/'textures.inc').read_text())
    entries += [(key, f'Objects/{key}.png') for key in ('Coin','Sun1','Sun2','Sun3')]
    entries += [(key, f'HUD/{key}.png') for key in ('Panel','LevelLoading','Death','End')]
    # The engine uses contiguous indices for the columns, sun tokens and
    # HUD, and 512-wide addressing for all world textures.
    assert [key for key,_ in entries[10:]] == [
        'Column1','Column2','Column3','Column4','Ogre','Portal',
        'Coin','Sun1','Sun2','Sun3','Panel','LevelLoading','Death','End']
    sizes = [(512,512)]*16 + [(40,40)]*4 + [(960,120),(960,712),(960,720),(960,720)]
    data = bytearray()
    lines = ['enum { '+', '.join(key for key,_ in entries)+', N_IMAGES };',
             'static const struct Texture textures[N_IMAGES] = {']
    for (name,filename),size in zip(entries,sizes):
        file = path/filename
        with Image.open(file) as im:
            if im.size != size:
                raise ValueError(f"unexpected texture dimensions for {file}: {im.size}")
            w,h = im.size
            jpeg = file.suffix == '.jpg'
            if jpeg:
                compressed = file.read_bytes()
            else:
                compressed = lzma.compress(im.convert('RGB').tobytes('raw','BGRX'), format=lzma.FORMAT_RAW,
                                           filters=[dict(id=lzma.FILTER_LZMA1, dict_size=1<<20)])
            lines.append(f'    {{{len(data)}, {len(compressed)}, {w*h}, {int(jpeg)}}},')
            data.extend(compressed)
    lines += ['};', f'enum {{ ARCHIVE_BYTES={len(data)} }};']
    return lines, data, entries


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--source', type=Path, default=ROOT.parent/'kolibrios/programs/games/Dungeons')
    ap.add_argument('--clang', default='clang')
    ap.add_argument('--check', action='store_true')
    ap.add_argument('--probe', action='store_true', help='exercise gameplay on the host with sanitizers')
    args = ap.parse_args()
    table, archive, entries = assets(args.source)
    header = '\n'.join(table+level_header(args.source/'Resources/Levels/1.inc'))+'\n'
    with tempfile.TemporaryDirectory() as tmp:
        src = Path(tmp)/'engine.c'
        src.write_bytes((APP/'engine.c').read_bytes())
        (src.parent/'level.h').write_text(header)
        if args.probe:
            program = src.parent/'probe'
            subprocess.run([args.clang,'-I',str(src.parent),'-O2','-fsanitize=address,undefined',
                            '-fno-sanitize-recover=all',APP/'probe.c','-o',program,'-lm'],check=True)
            inputs = bytearray((APP.parent/'charsets/fonts/cp866-6x9.raw').read_bytes())
            for name,filename in entries:
                if name == 'LevelLoading':
                    break
                with Image.open(args.source/'Resources/Textures'/filename) as im:
                    inputs.extend(im.convert('RGB').tobytes('raw','BGRX'))
            subprocess.run([program],input=inputs,check=True)
        asm = compile_c(src,args.clang,extra_flags=('-I',str(APP),'-O2','-fno-vectorize','-fno-slp-vectorize'))
        core = fasm_source(asm,'dng','0x100600000',initialized_data=True)
    for name,data in [('core.inc',core.encode()),('world.dat',archive),
                      ('Licenses.txt',(args.source/'Resources/Textures/Licenses.txt').read_text().encode()+b'\n')]:
        if args.check:
            if (APP/name).read_bytes()!=data:
                raise SystemExit(f'stale Dungeons file {name}')
        else:
            (APP/name).write_bytes(data)


if __name__ == '__main__':
    main()
