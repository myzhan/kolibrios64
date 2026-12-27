#!/usr/bin/env python3
"""Build KTCC -g executables in the guest and use the generated labels in KolDbg."""
import argparse
from pathlib import Path
import re
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
dbg = runpy.run_path(str(HERE / 'check-koldbg.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))

SOURCES = {
    '/a.c': '''static int state=7;
int helper(void) {
    return state;
}
''',
    '/main.c': '''static int state=11;
int value=47;
int size;
char title[]="payload";
char seen;
int helper(void);
int main(void) {
    seen=helper()+state+value;
    return seen;
}
''',
    '/other/a.c': 'static int state=42;\nint other(void) { return state; }\n'
                  + ''.join(f'int extra{i};\n' for i in range(6000)),
    '/ok.c': 'int main(void) { return 42; }\n',
    '/err.c': '#error expected\n',
    '/inc.c': '#include "inc.dbg"\nint main(void) { return ONE; }\n',
    '/inc.dbg': '#define ONE 1\n',
    '/old.bin/keep': 'directory prevents executable publication',
    '/old.dbg': 'original map',
    '/old.d': 'original dependencies',
    '/fresh.bin/keep': 'directory prevents executable publication',
    '/skip.dbg/keep': 'directory prevents symbol publication',
    '/skip.bin': 'previous executable',
    '/out.v1/keep': 'directory with dotted name',
    '/many.c': ''.join(f'int symbol{i};\n' for i in range(65540)) + 'int main(void){return 1;}\n',
}

# Each line is one compiler argument, including paths with spaces.
JOBS = {
    'a': '-g\n-c\n/a.c',
    'rel': '-g\n-r\n-o\n/pair.o\n/a.o',
    'link': '-g\n-MD\n-o\n/probe.bin\n/pair.o\n/other/a.c\n/main.c',
    'dot': '-g\n-o\n/out.v1/a b.bin\n/ok.c',
    'many': '-g\n/many.c',
}
ERRORS = {
    'alias': ('-g -o /probe.DBG /ok.c', 'tcc: error: debug file would replace'),
    'source': ('-g -o /probe.bin /PROBE.dbg', 'tcc: error: output would replace'),
    'inc': ('-g /inc.c', 'tcc: error: output would replace'),
    'dep': ('-g -MD -MF /probe.dbg -o /probe.bin /ok.c', 'tcc: error: dependency file'),
    'err': ('-g -MD -o /probe.bin /err.c', '/err.c:'),
    'old': ('-g -MD -o /old.bin /ok.c', 'tcc: error: cannot save'),
    'fresh': ('-g -o /fresh.bin /ok.c', 'tcc: error: cannot save'),
    'skip': ('-g -o /skip.bin /ok.c', 'tcc: error: cannot preserve'),
}


def parse(data):
    assert 0 < len(data) <= 64*1024*1024 and data.endswith(b'\r\n')
    labels = {}
    for row in data[:-2].split(b'\r\n'):
        match = re.fullmatch(rb'0x([0-9A-F]{16}) ([_$.:a-zA-Z0-9]+)', row)
        assert match, row
        name = match[2].decode()
        assert name not in labels, name
        labels[name] = int(match[1], 16)
    return labels


def inspect(fs):
    image = fs.read('/probe.bin')
    assert image[:8] == b'K64APP01'
    rx, copied = struct.unpack_from('<II', image, 32)
    assert rx + copied == len(image)
    labels = parse(fs.read('/probe.dbg'))
    for name in ('main', 'helper', 'main.c:8', 'main.c:9', 'a.c:3'):
        assert 0x100400000 <= labels[name] < 0x100400000 + rx
    assert labels['main'] == labels['main.c:7'] < labels['main.c:8'] < labels['main.c:9']
    assert labels['helper'] == labels['a.c:2'] < labels['a.c:3']
    assert labels['other'] == labels['a.c:2.2'] != labels['a.c:2']
    assert 'state' not in labels and 'size' not in labels and '__k64_start' not in labels
    for name, expected in (('value', 47), ('a.c.state', 7), ('a.c.state.2', 42), ('main.c.state', 11)):
        pos = rx + labels[name] - 0x100600000
        assert rx <= pos < len(image)
        assert struct.unpack_from('<i', image, pos)[0] == expected
    for name in ('seen', 'sym.size'):
        assert 0x100600000 + copied <= labels[name] < 0x1007ef000
    assert b'.k64.line.a.c:3\0' in fs.read('/pair.o')
    assert b'/main.c' in fs.read('/probe.d').lower()
    return labels


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    apps = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN', '/PROGRAMS/KOLDBG.BIN')
    manifest = {p: f for p, f in files.items() if p in apps}
    sources = dict(SOURCES)
    sources.update({'/'+job: cmd for job, cmd in JOBS.items()})
    sources.update({'/'+job: '\n'.join(cmd.split()) for job, (cmd, _) in ERRORS.items()})
    for i, (name, source) in enumerate(sources.items()):
        path = work / f'source-{i}'
        path.write_text(source)
        manifest[name.upper()] = path
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])

    def volume():
        return ktcc['Fat32'](disk.read_bytes(), long_names=True)

    with setup['machine'](work / 'vm', bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](work / 'vm', disk)

        def compile_job(job, expected, status=0):
            run('tcc @/' + job)
            line(expected)
            line(f'[Program exited] Status {status}')
            ui.key('esc')

        compile_job('a', 'TCC: /a.o')
        compile_job('rel', 'TCC: /pair.o')
        compile_job('link', 'TCC: /probe.dbg')
        original = volume()
        labels = inspect(original)
        print('PASS KTCC relocated functions, data, BSS, static scope and object line labels')

        compile_job('dot', 'TCC: /out.v1/a b.dbg')
        assert 'main' in parse(volume().read('/out.v1/a b.dbg'))
        compile_job('many', 'TCC: /many.dbg')
        many = parse(volume().read('/many.dbg'))
        assert 'main' in many and len(many)>65540
        addresses = {many[f'symbol{i}'] for i in range(65540)}
        assert len(addresses)==65540 and min(addresses)>=0x100600000
        assert max(addresses)<0x1007ef000
        print('PASS all 65540 data labels, main and source line after index growth')
        for job, (_, message) in ERRORS.items():
            compile_job(job, message, 1)
        fs = volume()
        for path in ('/probe.bin', '/probe.d', '/probe.dbg', '/inc.dbg', '/old.dbg',
                     '/old.d', '/old.bin/keep', '/skip.bin', '/skip.dbg/keep'):
            assert fs.read(path) == original.read(path), path
        assert not {'FRESH.DBG', 'INC.BIN'} & {entry.name.upper() for entry in fs.root()}
        print('PASS KTCC symbol bounds, path collision detection and sidecar rollback')

        run('koldbg /probe.bin')
        ui.wait('KolDbg suspended', lambda f: dbg['status'](f, 'Suspended'))

        def command(text):
            for ch in text:
                ui.key({' ': 'spc', '?': 'shift-slash', ':': 'shift-semicolon', '.': 'dot'}.get(ch, ch))
            ui.key('ret')

        def log(text):
            ui.wait(text, lambda f: dbg['log'](f, text))

        assert len(original.read('/probe.dbg'))>128*1024
        command('? extra5999')
        log(f"= {labels['extra5999']:016X}h")
        command('? value')
        log(f"= {labels['value']:016X}h")
        targets = ('main', 'helper', 'main.c:9')
        for i, name in enumerate(targets):
            command('bp ' + name)
            log(f'BP {i:02X} enabled  {labels[name]:016X}')
        for i, name in enumerate(targets):
            command('g')
            log(f'Hit BP {i:02X} at {labels[name]:016X}')
        for name, text in (('title', 'payload'), ('seen', 'A')):
            command('d ' + name)
            ui.wait('live ' + name, lambda f: dbg['matches'](f, 600, 239, text, dbg['WHITE'], dbg['BACK']))
        command('g')
        ui.wait('program exit', lambda f: dbg['status'](f, 'No program loaded'))
        print('PASS KolDbg automatic KTCC map loading, function and line breakpoints and live data')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-debug.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
