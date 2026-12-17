"""Convert manual pages from Shell and open a temporary page in WebView."""
from pathlib import Path
import runpy
import sys
import tempfile
from fixture_manifest import fixture_manifest

here = Path(__file__).resolve().parent
h = runpy.run_path(str(here/'demo-session.py'))
root = h['ROOT']
if sys.argv[2] == '--prepare':
    build = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files = fixture_manifest(build, root/'user/desktop-manifest.json')
    jobs = ['/man1/demo.1 /doc.htm', '/bad.man /keep.htm', '/loop.man /loop.htm',
            '/bad.man /BAD.MAN', '"/long name.man" /last.htm']
    script = '#SHS\n'+''.join('run -c /programs/man2html.bin '+job+'\n' for job in jobs)
    with tempfile.TemporaryDirectory() as tmp:
        for name, raw in {
            'SETTINGS/.shell': script.encode(),
            'MAN1/DEMO.1': b'.TH DEMO 1\r\n.SH NAME\r\nHello & more\r\n.B Bold\r\n.so man3/help.3\r\n',
            'MAN3/HELP.3': b'.SH EXAMPLES\nSee www.example.com here\n',
            'LOOP.MAN': b'.TH LOOP 1\n.so loop.man\n',
            'BAD.MAN': b'plain text',
            'KEEP.HTM': b'keep',
            'Long Name.man': b'.TH LARGE 1\n'+b'Large document\n'*900+b'End marker\n.ex\nIgnored text',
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


helpers['run_command'](ui, 'man2html')
ui.wait('usage', report('man2html 1.6f-1'))
ui.key('esc')
ui.click(854,160)
ui.click(854,160)
ui.wait('batch complete', report('0:/> '), timeout=55)
fs = fat(disk.read_bytes(), long_names=True)
names = {e.name.upper() for e in fs.root()}
assert 'LOOP.HTM' not in names
assert fs.read('/KEEP.HTM') == b'keep'
assert fs.read('/BAD.MAN') == b'plain text'
doc = fs.read('/DOC.HTM')
for tag in (b'Manpage of DEMO', b'Hello &amp; more', b'<B>Bold</B>', b'EXAMPLES',
            b'http://www.example.com', b'<H2>Index</H2>', b'</HTML>'):
    assert tag in doc, (tag, doc[:1200])
large = fs.read('/LAST.HTM')
assert b'Manpage of LARGE</TITLE>' in large
assert large.count(b'Large document') == 900 and b'End marker' in large and b'Ignored text' not in large
helpers['run_command'](ui, 'open /long name.man')
web = runpy.run_path(str(here/'check-webview.py'))
ui.wait('manual in WebView', lambda f: web['tab_label'](f, 0, 'Manpage of LARGE', count=1))
print('PASS man2html conversion, includes, error handling and WebView association')
