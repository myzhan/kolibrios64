#!/usr/bin/env python3
"""Run MiniZip, MiniUnz and Unz at their original paths without .BIN aliases."""
import argparse
from io import BytesIO
from pathlib import Path
import runpy
import tempfile
import time
from zipfile import ZipFile, ZIP_DEFLATED, ZIP_STORED

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE/'check-setup.py'))
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
console = runpy.run_path(str(HERE/'check-ktcc.py'))
matches = runpy.run_path(str(HERE/'check-mp3info.py'))['matches']
ZIP = '/KOLIBRIOS/UTILS/MINIZIP/MINIZIP'
UNZIP = '/KOLIBRIOS/UTILS/MINIZIP/MINIUNZ'
UNZ = '/SYS/UNZ'


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    paths = [ZIP, UNZIP, UNZ, '/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN',
             '/PROGRAMS/SHELL.BIN', '/SYS/File Managers/OPENDIAL']
    manifest = {p: files[p] for p in paths}
    data = (b'KolibriOS 64 ZIP test\r\n'+bytes(range(256))) * 180
    stored = b'An uncompressed member.\n'
    # Exercise the CLI inside Shell as well. No absolute operand here can
    # conceal a tool resolving relative names in the root directory.
    commands = [
        '#SHS', 'cd /jobs',
        f'run -c {ZIP} -o9 ./trial "data set.bin"',
        f'run -c {ZIP} -a0 trial more.txt',
        f'run -c {ZIP} -a trial missing.txt',
        f'run -c {UNZIP} -x trial -d ./out',
        f'run -c {UNZIP} -e trial "data set.bin" -d flat',
        # No -d should create the archive's subfolder in the current directory.
        f'run -c {UNZIP} -x ../packed "src/long file.bin"',
        f'run {UNZ} -h -f more.txt trial.zip',
        f'run {UNZ} -h -o gui -f "data set.bin" trial.zip',
        'echo archive-script-complete', 'exit 0',
    ]
    for i, (path, content) in enumerate({
        '/SRC/long file.bin': data, '/SRC/empty': b'', '/GUI/keep': b'',
        '/DEST/keep': b'', '/JOBS/data set.bin': data, '/JOBS/more.txt': stored,
        '/JOBS/OUT/keep': b'', '/JOBS/FLAT/keep': b'', '/JOBS/GUI/keep': b'',
        '/ARCHIVE.SHS': ('\n'.join(commands)+'\n').encode(),
    }.items()):
        source = work/f'fixture{i}'
        source.write_bytes(content)
        manifest[path] = source
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])

    def volume():
        return console['Fat32'](disk.read_bytes(), long_names=True)

    def inspect(path, entries):
        with ZipFile(BytesIO(volume().read(path))) as archive:
            assert archive.namelist() == list(entries)
            for name, (payload, method) in entries.items():
                assert archive.getinfo(name).compress_type == method
                assert archive.read(name) == payload

    with setup['machine'](work/'vm', bin_dir, disk, pcie=True, memory=256):
        ui, _, line, _ = console['compiler_session'](work/'vm', disk)
        monitor = console['session']['runtime']['monitor']

        def launch(cmd):
            ui.open_run()
            for c in cmd.lower():
                key = {' ': 'spc', '/': 'slash', '.': 'dot', '-': 'minus',
                       '"': 'shift-apostrophe'}.get(c, c)
                monitor(work/'vm', f'sendkey {key} 24')
                time.sleep(.07)
            ui.key('ret')
            ui.move(930, 710)

        def tool(cmd, expected, status=0):
            launch(cmd)
            line(expected)
            line(f'[Program exited] Status {status}')
            ui.key('esc')

        tool(f'{ZIP} -o9 /packed "/src/long file.bin" /src/empty', 'MiniZip: archive written.')
        inspect('/PACKED.ZIP', {'src/long file.bin': (data, ZIP_DEFLATED), 'src/empty': (b'', ZIP_DEFLATED)})
        previous = volume().read('/PACKED.ZIP')
        tool(f'{ZIP} -a /packed /missing', 'MiniZip: could not archive /missing.', 1)
        assert volume().read('/PACKED.ZIP') == previous
        tool(f'{UNZIP} -v /packed', ' Length  Method   Size  Ratio')
        tool(f'{UNZIP} -x /packed -d /dest', 'Extracting /dest/src/long file.bin')
        assert volume().read('/dest/src/long file.bin') == data
        assert volume().read('/dest/src/empty') == b''
        tool(f'{UNZIP} -x /packed missing -d /dest', 'MiniUnz: member not found.', 1)
        print('PASS original MiniZip and MiniUnz paths via Run and Terminal, quoted names and listing')

        def unz_text(text, y, bg):
            return ui.wait(text, lambda f: next((
                (x, y+offset) for x, offset in ((204, 0), (332, 120), (332, 116))
                if matches(f, x, y+offset, text, bytes.fromhex('e9edf2'), bytes.fromhex(bg))), None))

        def picker(title):
            caption_at = console['session']['runtime']['caption_at']
            ui.wait(title, lambda f: any(caption_at(f, title, x, y)
                    for x, y in ((200, 204), (328, 324), (328, 320))))

        launch(f'{UNZ} -o /gui /packed.zip')
        x, y = unz_text('src/long file.bin', 300, '365672')
        # Both picker buttons must work with only the original OPENDIAL
        # installed. Cancelling either must leave the current ZIP intact.
        for title, delta in (('Open file', -59), ('Choose folder', -33)):
            ui.click(x+596, y+delta)
            picker(title)
            ui.key('esc')
            unz_text('src/long file.bin', 300, '365672')
        ui.key('f5')
        unz_text('Extraction complete.', 498, '182532')
        assert volume().read('/gui/src/long file.bin') == data
        assert volume().read('/gui/src/empty') == b''
        ui.key('f5')
        unz_text('Extraction stopped.', 498, '182532')
        ui.key('esc')
        print('PASS /SYS/UNZ original OPENDIAL, F5 extraction and existing file protection')

        launch('term --exec /programs/shell.bin /archive.shs')
        line('archive-script-complete')
        line('[Program exited] Status 0')
        inspect('/JOBS/TRIAL.ZIP', {'data set.bin': (data, ZIP_DEFLATED), 'more.txt': (stored, ZIP_STORED)})
        fs = volume()
        for name in ('out/data set.bin', 'flat/data set.bin', 'src/long file.bin', 'gui/data set.bin'):
            assert fs.read('/jobs/'+name) == data, name
        for name in ('out/more.txt', 'trial/more.txt'):
            assert fs.read('/jobs/'+name) == stored, name
        assert {entry.name.lower() for entry in fs.readdir('/jobs/flat')} == {'keep', 'data set.bin'}
        assert not {'trial.zip', 'trial', 'out', 'flat'} & {entry.name.lower() for entry in fs.root()}
        print('PASS shell cwd, relative paths, append rollback, selected extraction and implicit destinations')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-archive-paths-', dir='/tmp') as tmp:
        check(Path(tmp), parser.parse_args().bin_dir.resolve())
