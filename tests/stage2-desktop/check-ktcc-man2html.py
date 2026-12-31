#!/usr/bin/env python3
"""Compile the four original man2html translation units in K64 and compare output."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE/'check-setup.py'))
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
ktcc = runpy.run_path(str(HERE/'check-ktcc.py'))
web = runpy.run_path(str(HERE/'check-webview.py'))
SDK = '/KOLIBRIOS/DEVELOP/TCC/'
SOURCE = SDK+'MAN2HTML/'
APP = '/KOLIBRIOS/UTILS/MAN2HTML'
# Exact order used in the original Tupfile. Build from the source directory
# using a shell startup script so quoted includes and paths use the real CWD.
BUILD = b'''#SHS
cd /kolibrios/develop/tcc/man2html
run -c tcc -Werror man2html.c cgibase.c abbrev.c strdefs.c -o /stock
cd 0:/
run -c /stock /page.1 /guest.htm
run -c /stock /bsd.1 /bsd.htm
run -c /kolibrios/utils/man2html /bsd.1 /bsd2.htm
run -c /kolibrios/utils/man2html /man1/demo.1 /refs.htm
run -c /kolibrios/utils/man2html /loop.man /loop.htm
run -c /kolibrios/utils/man2html /bad.man /keep.htm
run -c /kolibrios/utils/man2html /page.1 /PAGE.1
echo jobs-done
exit 17
'''
REFERENCE = b'.SH REFERENCES\n.TX KR\nSee printf(3) and www.example.com here\n'
PAGE = br'''.TH ALPHA 1 "May 2026"
.SH NAME
alpha \- print a table
.SH SYNOPSIS
.B alpha
.I file
.SH DESCRIPTION
.ds Nm Sample
Value \*(Nm & details
.nf
header <stdio.h>
.fi
.TS
l l.
Name	Count
Red	12
Blue	34
.TE
.so /ref.3
.SH APPENDIX
''' + b'Body & details\n'*900 + b'End of manual\n'
BSD = b'''.Dd May 6, 2026
.Dt BONUS 1
.Os KolibriOS
.Sh NAME
.Nm bonus
.Nd add numbers
.Sh SYNOPSIS
.Nm
.Fl v
.Ar file
.Sh EXAMPLES
.Bd -literal
bonus -v numbers.txt
.Ed
'''


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    needed = (APP, '/PROGRAMS/RUN.BIN', '/SYS/SHELL', '/SYS/TERMINAL', SDK+'TCC',
              '/SYS/NETWORK/WEBVIEW', '/LIB/UNICODE.K64')
    entries = {k: files[k] for k in needed}
    entries.update({k: v for k, v in files.items() if k.startswith((SOURCE, SDK+'INCLUDE/'))})
    for name in ('man2html.c', 'cgibase.c', 'abbrev.c', 'strdefs.c', 'defs.h'):
        assert Path(entries[SOURCE+name.upper()]).read_bytes() == (
            ROOT/'user/man2html/upstream'/name).read_bytes()
    fixtures = {
        '/BUILD.SHS': BUILD, '/PAGE.1': PAGE, '/REF.3': REFERENCE, '/BSD.1': BSD,
        '/MAN1/DEMO.1': b'.TH DEMO 1\r\n.so man3/help.3\r\n.ex\r\nDiscarded\r\n',
        '/MAN3/HELP.3': REFERENCE, '/LOOP.MAN': b'.TH LOOP 1\n.so loop.man\n',
        '/BAD.MAN': b'plain text', '/KEEP.HTM': b'keep',
        '/Long Name.man': b'.TH LONG 1\n.SH NAME\nPreview with WebView\n',
    }
    for i, (name, data) in enumerate(fixtures.items()):
        source = work/f'fixture{i}'
        source.write_bytes(data)
        entries[name] = source
    # Make the sentinels writable so an early truncation really would be visible.
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](
        manifest=entries, include_roms=False, writable_paths=('/PAGE.1', '/KEEP.HTM'))[0])

    def volume():
        return ktcc['Fat32'](disk.read_bytes(), long_names=True)

    def body(doc):
        # cgibase.c uses asctime(), whereas the K64 converter uses ISO dates.
        index, sep, stamp = doc.partition(b'This document was created by')
        assert sep and b'man2html</A>' in stamp and b'</HTML>' in stamp, doc[-500:]
        assert b'<H2>Index</H2>' in index
        return index

    with setup['machine'](work/'vm', bin_dir, disk, pcie=True, memory=256):
        ui, run, line, _ = ktcc['compiler_session'](work/'vm', disk, timeout=55)
        run('/sys/shell /build.shs')
        line('[Shell exited] Status 17')
        line('jobs-done')
        fs = volume()
        assert fs.read('/STOCK').startswith(b'K64APP01')
        guest = body(fs.read('/GUEST.HTM'))
        for tag in (b'Manpage of ALPHA', b'<B>alpha</B>', b'<I>file</I>',
                    b'Sample &amp; details', b'file:/usr/include/stdio.h',
                    b'<TABLE', b'Red', b'Blue', b'</TABLE>', b'The C Programming Language',
                    b'./printf.html', b'http://www.example.com', b'End of manual'):
            assert tag in guest, (tag, guest[:2000])
        assert guest.count(b'Body &amp; details') == 900
        bsd = body(fs.read('/BSD.HTM'))
        assert b'BSD mandoc' in bsd and b'bonus -v numbers.txt' in bsd
        assert bsd == body(fs.read('/BSD2.HTM'))
        print('PASS KTCC -Werror four stock C files, links, macros, tables, includes and BSD mandoc')

        refs = body(fs.read('/REFS.HTM'))
        assert b'The C Programming Language' in refs and b'Discarded' not in refs
        assert 'LOOP.HTM' not in {e.name.upper() for e in fs.root()}
        assert fs.read('/KEEP.HTM') == b'keep' and fs.read('/PAGE.1') == PAGE
        print('PASS section-relative include, .ex, loop guard and output protection')
        ui.key('esc')

        # Direct launch must reopen the original path in Terminal, without
        # requiring MAN2HTML.BIN, TERM.BIN, WEBVIEW.BIN or TCC.BIN.
        run(APP.lower()+' /page.1 /native.htm')

        def converted(frame):
            fs = volume()
            if 'NATIVE.HTM' in {e.name.upper() for e in fs.root()}:
                doc = fs.read('/NATIVE.HTM')
                return doc if b'</HTML>' in doc else None

        native = ui.wait('direct conversion', converted)
        assert body(native) == guest
        print('PASS', APP, 'matches guest HTML through the index')
        run(APP.lower()+' /long name.man')
        ui.wait('temporary HTML preview', lambda f: web['tab_label'](f, 0, 'Manpage of LONG', count=1))
        print('PASS long filename preview in original /SYS/NETWORK/WEBVIEW')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-mhtml.', dir='/tmp') as d:
        check(Path(d), parser.parse_args().bin_dir.resolve())
