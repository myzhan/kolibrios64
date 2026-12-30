#!/usr/bin/env python3
"""Feed original libimg load_img real encoded filenames in both C link modes."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']


def vectors(size):
    folder = '/Тест'
    leaf = 'Язык №1.png'  # U+042F has the same low byte as ASCII slash.
    filename = folder+'/'+leaf
    emoji = folder+'/文😀Ā.png'  # Surrogate pair followed by a zero low byte.

    def marked(path, encoding, prefix=b''):
        codec = ('ascii', 'cp866', 'utf-16-le', 'utf-8')[encoding]
        return prefix+bytes([encoding])+(path+'\0').encode(codec)

    data = {
        'folder16': marked(folder, 2), 'folder8': marked(folder, 3, b'/'),
        'native': filename.encode()+b'\0', 'leaf': leaf.encode()+b'\0',
        'full16': marked(filename, 2), 'full8': marked(filename[1:], 3, b'/'),
        'full866': marked(filename[1:], 1, b'/'),
        'relative16': marked('./'+leaf, 2),
        'relative866': marked(leaf, 1), 'relative8': marked(leaf, 3),
        'emoji16': marked(emoji[1:], 2, b'/'), 'emoji8': marked(emoji, 3),
        'dot16': marked('/logo.png/.', 2), 'slash16': marked('/logo.png/', 2),
        'bad_high': b'\x02A\x00\x00\xd8B\x00\x00\x00',
        'bad_low': b'\x02A\x00\x00\xdc\x00\x00',
        'bad_utf8': b'\x03A\xed\xa0\x80\x00',
        'too_long': marked('文'*1366, 2),
    }
    return f'#define PNG_SIZE {size}\n'+''.join(
        f'static char {key}[]={{'+','.join(str(n) for n in raw)+'};\n'
        for key, raw in data.items())


def check(work, bin_dir, require_upstream):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    sample = suite['REFERENCE']/'libc.obj/samples/clayer'
    original = (sample/'libimg.c').is_file() and (sample/'logo.png').is_file()
    if not original and not require_upstream:
        sample = ROOT/'user/ktcc/clayer'
    code = (sample/'libimg.c').read_text()
    start = code.index('void* load_img(' if original else 'void *load_img(')
    (work/'loader.h').write_text(code[start:code.index('void draw_gui(', start)])
    logo = sample/'logo.png'
    (work/'vectors.h').write_text(vectors(logo.stat().st_size))
    extra = {SDK+'LIB/LIBC.A': files[SDK+'LIB/LIBC.A'], '/CRT.O': files[SDK+'LIB/CRT0.O'],
             '/F.C': HERE/'ktcc-filenames.c', '/LOADER.H': work/'loader.h',
             '/VECTORS.H': work/'vectors.h', '/LOGO.PNG': logo}
    commands = ['-Werror -c /f.c -o /f.o', '/f.o -o /f.bin', '!/f.bin',
                '-nostdlib /crt.o /f.o -lc -o /a.bin', '!/a.bin']
    results = suite['run_batch'](work, bin_dir, extra, commands)
    for cmd, (status, output) in zip(commands, results, strict=True):
        if status or (cmd.startswith('!') and b'PASS KTCC encoded filenames' not in output):
            raise AssertionError((cmd, status, output[:700]))
    disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    assert disk.read('/LOGO.PNG') == logo.read_bytes()
    assert not {'Тест', 'ABSENT', 'A'} & {entry.name for entry in disk.readdir('/')}
    print('PASS KTCC', 'upstream' if original else 'SDK', 'load_img, tagged CP866/UTF-16LE/UTF-8,',
          'directory snapshots, invalid paths and both libc modes')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--require-upstream', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='ktcc-names-', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.require_upstream)
