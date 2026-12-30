#!/usr/bin/env python3
"""Build and run from the original Shell, Terminal and TCC paths, without aliases."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE/'check-setup.py'))
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
console = runpy.run_path(str(HERE/'check-ktcc.py'))
matches = runpy.run_path(str(HERE/'check-console-examples.py'))['matches']
SDK = '/KOLIBRIOS/DEVELOP/TCC/'
SOURCE = b'''#include <stdio.h>
int main(int n, char **v) {
    if (n != 3) return 50;
    FILE *out = fopen(v[1], "wb");
    if (!out) return 51;
    if (fputs(v[2], out) < 0 || fclose(out)) return 52;
    puts(v[2]);
    return RESULT;
}
'''


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    required = ('/PROGRAMS/RUN.BIN', '/SYS/TERMINAL', '/SYS/SHELL', SDK+'TCC',
                SDK+'LIB/LIBM.A', SDK+'LIB/LIBTCC1.A', SDK+'LIB/SETJMP.O')
    manifest = {p: payload for p, payload in files.items()
                if p in required or p.startswith(SDK+'INCLUDE/')}
    assert all(p in manifest for p in required)
    # No "cd" here. The original Shell uses the containing directory for
    # an absolute startup script. The compiler must inherit that directory.
    commands = [
        '#SHS', 'pwd',
        'run -c tcc -DRESULT=37 -o built.bin "my file.c"',
        'run -c built.bin first.txt "from compiled code"',
        'tcc -DRESULT=38 -o second.bin "my file.c"',
        'run -c second.bin second.txt "named compiler"',
        'run -c TCC -o bad.bin wrong.c',
        'script.c script.txt "from interpreter"',
        'echo build-complete', 'exit 7',
    ]
    fixtures = {
        '/JOBS/BUILD.SHS': ('\n'.join(commands)+'\n').encode(),
        '/JOBS/my file.c': SOURCE,
        '/JOBS/script.c': b'#!/KOLIBRIOS/DEVELOP/TCC/TCC -run -DRESULT=39\n'+SOURCE,
        '/JOBS/wrong.c': b'#error broken_input\n',
        '/SYS/.shell': b'#SHS\necho local-profile\nalias boot=echo local > /profile.txt\n',
        '/SYS/SETTINGS/.shell': b'#SHS\necho system-profile\necho fallback >> /profile.txt\nexit 9\n',
        '/.shell': b'#SHS\nexit 99\n',
    }
    for i, (name, data) in enumerate(fixtures.items()):
        source = work/f'fixture{i}'
        source.write_bytes(data)
        manifest[name] = source
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False,
                                            writable_paths=('/SYS/.shell',))[0])

    def volume():
        return console['Fat32'](disk.read_bytes(), long_names=True)

    with setup['machine'](work/'vm', bin_dir, disk, pcie=True, memory=256):
        ui, run, line, _ = console['compiler_session'](work/'vm', disk)

        def command(text):
            for c in text:
                ui.key({' ': 'spc', '/': 'slash', '.': 'dot'}.get(c, c))
            ui.key('ret')

        run('/sys/shell /jobs/build.shs')
        line('[Shell exited] Status 7')
        for status in (37, 38, 1, 39):
            line(f'Exit status: {status}')
        line('build-complete')
        fs = volume()
        assert fs.read('/jobs/first.txt') == b'from compiled code'
        assert fs.read('/jobs/second.txt') == b'named compiler'
        assert fs.read('/jobs/script.txt') == b'from interpreter'
        for name in ('built.bin', 'second.bin'):
            assert fs.read('/jobs/'+name).startswith(b'K64APP01')
        assert 'bad.bin' not in {e.name.lower() for e in fs.readdir('/jobs')}
        assert not {'first.txt', 'built.bin', 'bad.bin'} & {e.name.lower() for e in fs.root()}
        assert fs.read('/jobs/my file.c') == SOURCE
        print('PASS /SYS/SHELL absolute batch cwd, run -c, foreground tcc, error and C interpreter')

        # Restart is interactive, without reusing the batch argument.
        ui.key('ret')
        line('local-profile')
        command('boot')
        command('exit 8')
        line('[Shell exited] Status 8')
        assert volume().read('/profile.txt') == b'local\n\r'
        ui.key('esc')
        run('/sys/shell')
        line('local-profile')
        command('rm /sys/.shell')
        command('exit')
        line('[Shell exited] Status 0')
        assert '.shell' not in {e.name.lower() for e in volume().readdir('/sys')}
        ui.key('esc')
        run('/sys/terminal --shell')
        line('system-profile')
        line('[Shell exited] Status 9')
        assert volume().read('/profile.txt') == b'local\n\rfallback\n\r'
        ui.key('esc')
        print('PASS interactive Shell, restart, executable directory profile and settings fallback')

        run('/sys/terminal --shell exit 13')
        line('[Shell exited] Status 13')
        ui.key('esc')
        run('/sys/terminal --exec /jobs/built.bin /direct.txt direct')
        line('direct')
        line('[Program exited] Status 37')
        assert volume().read('/direct.txt') == b'direct'
        ui.key('esc')

        def serial_setup(frame):
            return any(matches(frame, x, y, 'Serial Terminal', bytes.fromhex('ade8f4'),
                               bytes.fromhex('182532')) for x, y in ((216, 246), (344, 338)))
        run('/sys/terminal')
        ui.wait('original serial setup', serial_setup)
        ui.key('esc')
        ui.wait('close serial setup', lambda f: not serial_setup(f))
        print('PASS /SYS/TERMINAL --shell, --exec compiled output and bare serial setup')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-shell-paths-', dir='/tmp') as tmp:
        check(Path(tmp), parser.parse_args().bin_dir.resolve())
