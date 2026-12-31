#!/usr/bin/env python3
"""Build GNU UnRTF 0.18.1 from its 16 C modules, compare the installed converter."""
import argparse
from io import BytesIO
from pathlib import Path
import runpy
import tempfile

from PIL import Image

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']
SDK = suite['SDK']
SOURCE = SDK+'UNRTF/'
RECIPE = SDK+'BUILD/UNRTF.RSP'
APP = '/KOLIBRIOS/MEDIA/UNRTF'
FORMATS = {
    'html': (b'<html>', b'<b>', b'</html>', b'&amp;'),
    'text': (b'gamma', b'End'),
    'vt': (b'\x1b[7m',),
    'ps': (b'%!PS', b'B1 ', b'% /lineAscent'),
    'latex': (br'\documentclass', br'{\bf '),
    'wpml': (b'<WPML>',),
    'dump': (br'\rtf1', br'\ansi'),
}


def check(work, bin_dir):
    manifest = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    files = {p.upper(): v for p, v in manifest.items()}
    extra = {p: files[p] for p in (APP, RECIPE, SOURCE+'K64.H', SOURCE+'K64.C', SOURCE+'COPYING')}
    original = {SOURCE+p.name.upper(): p for p in (ROOT/'user/unrtf/upstream').glob('*.[ch]')}
    assert len(original) == 33 and sum(name.endswith('.C') for name in original) == 16
    for key, path in original.items():
        extra[key] = files[key]
        assert Path(files[key]).read_bytes() == path.read_bytes(), key
    picture = BytesIO()
    Image.new('RGB', (1, 1), (32, 64, 128)).save(picture, format='PNG')
    png = picture.getvalue()
    inputs = {
        '/doc.rtf': br'{\rtf1\ansi Alpha {\b Beta} & gamma\par End}',
        '/Long Name.rtf': br'{\rtf1\ansi '+b'X'*9000+b' End}',
        '/deep.rtf': b'{'*160+b'Too deep'+b'}'*160,
        '/attrs.rtf': br'{\rtf1'+br'\b'*1001+b' Too many}',
        '/font.rtf': br'{\rtf1{\fonttbl{\f0 '+b'A'*300+br';}}Text}',
        '/image.rtf': br'{\rtf1\ansi Before {\pict\pngblip\picw1\pich1 '+png.hex().encode()+b'} After}',
    }
    for i, (name, payload) in enumerate(inputs.items()):
        path = work/f'doc{i}'
        path.write_bytes(payload)
        extra[name] = path

    cases = [
        ('@'+RECIPE.lower()+' -MD -o /rtf', 0, b'TCC: /rtf'),
        ('!/rtf --version', 0, b'0.18.1'),
        ('!/rtf --help', 0, b'Usage: unrtf'),
        ('!/rtf --text /doc', 0, b'Alpha Beta & gamma'),
    ]
    # No /PROGRAMS/UNRTF.BIN alias. Check all six renderers and the parse tree.
    for mode in FORMATS:
        cases += [(f'!/rtf --{mode} /doc -o /stock/{mode}.out', 0, b'words were hashed.'),
                  (f'!{APP} --{mode} /doc -o /native/{mode}.out', 0, b'Done.')]
    cases += [
        ('!/rtf -t text "/Long Name.rtf" -o /large.txt', 0, b'Done.'),
        ('!/rtf --inline --html /doc -o /inline.htm', 0, b'Done.'),
        ('!/rtf --nopict --html /image.rtf -o /nopict.htm', 0, b'Done.'),
        ('!/rtf --html /image.rtf -o /image.htm', 0, b'Done.'),
        ('!/rtf --html /image.rtf', 10, b'cannot create picture'),
        ('!/rtf --text /attrs.rtf', 10, b'too many attributes'),
        ('!/rtf --text /font.rtf', 10, b'string too long'),
        ('!/rtf /missing.rtf -o /absent.htm', 10, b'cannot open input file'),
        ('!/rtf /deep.rtf -o /deep.htm', 10, b'too many nested groups'),
        ('!/rtf --text /doc -o /large.txt', 10, b'cannot create output file'),
    ]
    for dest in ('/stock/', '/native/'):
        extra[dest+'keep'] = extra['/doc.rtf']
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _, _ in cases], memory=256)
    for (cmd, code, marker), (status, output) in zip(cases, results, strict=True):
        assert status == code and marker in output, (cmd, status, output[-800:])
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    image = fs.read('/rtf')
    assert image.startswith(b'K64APP01') and image != fs.read(APP)
    deps = fs.read('/rtf.d').upper()
    for key in (*original, SOURCE+'K64.H', SOURCE+'K64.C', RECIPE):
        assert key.encode() in deps, key
    print('PASS guest KTCC @unrtf.rsp, 16 original C files and 17 headers,', len(image), 'bytes')
    for mode, markers in FORMATS.items():
        stock = fs.read(f'/stock/{mode}.out')
        installed = fs.read(f'/native/{mode}.out')
        assert all(tag in stock for tag in (b'Alpha', b'Beta', *markers)), (mode, stock[:400])
        assert b'Processing /doc' not in stock
        assert stock == installed, (mode, len(stock), len(installed))
        print('PASS', mode, len(stock), 'bytes match', APP)
    assert fs.read('/stock/text.out') in results[3][1]
    inline = fs.read('/inline.htm')
    assert b'<html>' not in inline and b'Beta' in inline and b'&amp;' in inline
    assert b'X'*9000+b' End' in fs.read('/large.txt')
    skipped = fs.read('/nopict.htm')
    assert b'<img' not in skipped and b'Before ' in skipped and b' After' in skipped
    assert b'pict001.png' in fs.read('/image.htm') and fs.read('/pict001.png') == png
    assert not {'absent.htm', 'deep.htm'} & {item.name.lower() for item in fs.root()}
    assert all(fs.read(path) == data for path, data in inputs.items())
    print('PASS stdout, -t, --inline, --nopict, picture bytes, long tokens and error paths')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-unrtf.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
