"""Run GNU UnRTF directly and as a foreground console program in a Shell script."""
from hashlib import sha256
from io import BytesIO
from pathlib import Path
from PIL import Image
import runpy
import sys
import tempfile
from fixture_manifest import fixture_manifest

here = Path(__file__).resolve().parent
h = runpy.run_path(str(here/'demo-session.py'))
root = h['ROOT']
formats = {
    'html': (b'<html>', b'<b>', b'</html>', b'&amp;'),
    'text': (b'Alpha', b'Beta'),
    'vt': (b'\x1b[7m',),
    'ps': (b'%!PS', b'B1 '),
    'latex': (br'\documentclass', br'{\bf '),
    'wpml': (b'<WPML>',),
}
# stdout of the original programs/media/unrtf 0.18.1 C sources built
# separately with host Clang (-DAMIGA=1 -funsigned-char), using DOC.RTF.
# For PS, escape literal percent signs before /lineAscent, /lineDescent
# and TABLE in ps.c so libc leaves those PostScript comments intact.
original = {
    'html': '457a2d802f9d3665918e11085f1550164e3d3efe4a45d1d1fe57e93b30009fcf',
    'text': '763d63184d8b8a1da9dddc69adb946666f2915e29fdbc3a5fa28c5e411b0e377',
    'vt': '2803a43814bf4e4c510a9ac540bce7120af828f008b79a4aa932266d96006b6a',
    'ps': '9d8c875eb8f7f41a70096f5c7a72551ce9a330486848bcf1d0de20749e7645fa',
    'latex': '1620156928a0c560aa1eaf973243cb23925bd03854027f52bcef147f07db4157',
    'wpml': '13272e58a03cdea5de0ab82c1d71ac9225777779268b1275f4f59043a0c45e3a',
    'dump': '491db300b42e4513c7e4c31c01f7e600a867709f0fa87e2c2df07f9d3a019a45',
}
picture = BytesIO()
Image.new('RGB', (1, 1), (32, 64, 128)).save(picture, format='PNG')
if sys.argv[2] == '--prepare':
    build = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files = fixture_manifest(build, root/'user/desktop-manifest.json')
    jobs = [f'--{mode} /doc -o /{mode}.out' for mode in formats]
    jobs += [f'--{mode} /utf.rtf -o /u{mode}.out' for mode in ('text', 'vt', 'html')]
    jobs += [f'--{mode} /latin.rtf -o /u{mode}.out' for mode in ('ps', 'latex', 'wpml')]
    jobs += ['-d /doc.rtf -o /tree.out', '-n --inline /img.rtf -o /skip.out',
             '--html /img.rtf -o /assets/pic.out', '--text /deep.rtf -o /bad.out',
             '-t text "/long name.rtf" -o /last.out']
    script = '#SHS\n'+''.join('run -c /programs/unrtf.bin '+job+'\n' for job in jobs)
    with tempfile.TemporaryDirectory() as tmp:
        for name, raw in {
            'SETTINGS/.shell': script.encode(),
            'DOC.RTF': br'{\rtf1\ansi Alpha {\b Beta} & gamma\par End}',
            'ASSETS/PICT001.PNG': b'keep',
            'IMG.RTF': br'{\rtf1\ansi Before {\pict\pngblip\picw1\pich1 '+picture.getvalue().hex().encode()+b'} After}',
            # Nested fallback widths, a hex escape, a surrogate pair, HTML
            # punctuation, and both types of unmatched surrogate.
            'UTF.RTF': (br"{\rtf1\ansi A\u20013?{\uc2\u25991\'3f?}\u-10179?\u-8704?"
                        br"\u60?B{\uc0\u38C}\u-8704?D\u-10179?E}"),
            # Latin-1, RTF-provided fallback for unsupported text, delimiters
            # that must be escaped, and a dash outside ISO Latin-1.
            'LATIN.RTF': (br"{\rtf1\ansi A\u233?{\uc2\u20013XY\u252\'3f?}"
                          br"\u40?\u92?\u41?\u38?\u8212-Z\u255?}"),
            'DEEP.RTF': b'{'*160+b'Too deep'+b'}'*160,
            'Long Name.rtf': br'{\rtf1\ansi '+b'X'*9000+b' End}',
        }.items():
            path = Path(tmp)/Path(name).name
            path.write_bytes(raw)
            files['/'+name] = path
        Path(sys.argv[1]).write_bytes(build['build_image'](manifest=files)[0])
    sys.exit()

ui = h['Desktop'](Path(sys.argv[1]))
disk = Path(sys.argv[2])
fat = runpy.run_path(str(root/'tests/stage2-fs/fat32_model.py'))['Fat32']
helpers = runpy.run_path(str(here/'check-ac97snd.py'))
match = helpers['mp3info']['matches']


def report(s):
    return lambda f: any(match(f,x,y+16*i,s,bytes.fromhex('e9edf2'),bytes.fromhex('10171f'))
                         for x,y in ((204,234),(332,354)) for i in range(17))


helpers['run_command'](ui, 'unrtf --version')
ui.wait('UnRTF version', report('0.18.1'))
ui.wait('exit status', report('[Program exited] Status 0'))
ui.key('esc')
ui.click(854,160)
ui.click(854,160)
ui.wait('batch complete', report('0:/> '), timeout=55)
fs = fat(disk.read_bytes(), long_names=True)
names = {e.name.upper() for e in fs.root()}
print('UnRTF files', sorted(n for n in names if n.endswith(('.OUT','.PNG'))))
for name, tags in formats.items():
    raw = fs.read('/'+name.upper()+'.OUT')
    assert all(x in raw for x in (*tags, b'Alpha', b'Beta')), (name, raw[:512])
    assert b'Processing /doc' not in raw
    assert sha256(raw).hexdigest() == original[name], (name, len(raw), sha256(raw).hexdigest())
assert sha256(fs.read('/TREE.OUT')).hexdigest() == original['dump']
assert b'\\rtf1' in fs.read('/TREE.OUT')
assert b'<html>' not in fs.read('/SKIP.OUT') and b'pict001' not in fs.read('/SKIP.OUT')
assert fs.read('/ASSETS/PICT001.PNG') == b'keep'
assert b'pict002.png' in fs.read('/ASSETS/PIC.OUT')
assert fs.read('/ASSETS/PICT002.PNG') == picture.getvalue()
for name in ('UTEXT', 'UVT'):
    assert 'A中文😀<B&C\ufffdD\ufffdE'.encode() in fs.read('/'+name+'.OUT')
assert b'A&#20013;&#25991;&#128512;&#60;B&#38;C&#65533;D&#65533;E' in fs.read('/UHTML.OUT')
assert br'(A)A (\351)A (XY)A (\374)A (\()A (\\)A (\))A (&)A (-Z)A (\377)A' in fs.read('/UPS.OUT')
assert br"""A\'{e}XY\"{u}(\textbackslash{})\&---Z\"{y}""" in fs.read('/ULATEX.OUT')
assert b'A&#233;&#20013;&#252;&#40;&#92;&#41;&#38;&#8212;Z&#255;' in fs.read('/UWPML.OUT')
assert 'BAD.OUT' not in names
assert b'X'*9000+b' End' in fs.read('/LAST.OUT')
print('PASS UnRTF six formats, Unicode, dump, inline, pictures, depth limit and long tokens')
