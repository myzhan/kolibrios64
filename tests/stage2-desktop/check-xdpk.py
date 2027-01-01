#!/usr/bin/env python3
"""Compile and run XD Pascal console examples in a KolibriOS64 guest."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
debug = runpy.run_path(str(HERE / 'check-ktcc-debug.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
EXAMPLES = '/KOLIBRIOS/DEVELOP/XDPASCAL/PROJECTS2025/'


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    apps = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/XDPKC.BIN')
    manifest = {p: files[p] for p in apps}
    # Keep Run commands short while using the actual unedited image payloads.
    for letter, name in [('H', 'HELLO'), ('A', 'CMDLINEARGS'), ('N', 'ENTERNUMBER')]:
        manifest[f'/{letter}.PAS'] = files[EXAMPLES + name + '.PAS']

    probe = work / 'g.pas'
    probe.write_bytes(b"""program Probe;
procedure Unused;
begin
  WriteLn('unused routine marker')
end;
begin
  WriteLn('main routine marker')
end.
""")
    invalid = work / 'e.pas'
    invalid.write_bytes(b"program Broken;\nbegin\n  unknown := 42\nend.\n")
    manifest['/G.PAS'] = probe
    manifest['/E.PAS'] = invalid
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])

    def volume():
        return ktcc['Fat32'](disk.read_bytes(), long_names=True)

    with setup['machine'](work / 'vm', bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](work / 'vm', disk)
        key = ui.key
        ui.key = lambda k: key('shift-apostrophe' if k == '"' else k)

        def done(status=0):
            line(f'[Program exited] Status {status}')
            ui.key('esc')

        def execute(command, *messages, status=0):
            run(command)
            for message in messages:
                line(message)
            done(status)

        execute('xdpkc /h.pas', 'XDPK: /h.kex')
        assert volume().read('/H.KEX')[:8] == b'K64APP01'
        execute('term --exec /h.kex', 'Hello, World!')
        execute('xdpkc /a.pas', 'XDPK: /a.kex')
        execute('term --exec /a.kex x "two words"', 'ParamCount = 2',
                'ParamStr(0) = /', 'ParamStr(1) = x', 'ParamStr(2) = two words')
        print('PASS original Hello and CmdLineArgs, native default output and quoted parameters')

        execute('xdpkc /n.pas', 'XDPK: /n.kex')
        run('term --exec /n.kex')
        line('Enter Number please:')
        for k in ('minus', '4', '1', 'backspace', '2', 'ret'):
            ui.key(k)
        line('You entered "-42"')
        done()
        print('PASS original EnterNumber console input, editing, signed conversion and output')

        execute('xdpkc /g.pas', 'XDPK: /g.kex')
        smart = volume().read('/G.KEX')
        assert b'main routine marker' in smart and b'unused routine marker' not in smart
        execute('xdpkc -g -nosmart /g.pas', 'XDPK: /g.dbg', 'XDPK: /g.kex')
        compiled = volume()
        executable = compiled.read('/G.KEX')
        symbols = compiled.read('/G.DBG')
        assert b'unused routine marker' in executable and b'main routine marker' in executable
        rx, copied = struct.unpack_from('<II', executable, 32)
        assert rx + copied == len(executable)
        labels = debug['parse'](symbols)
        for name in ('main', 'g.pas:4', 'g.pas:7'):
            assert 0x100400000 <= labels[name] < 0x100400000 + rx
        execute('xdpkc -g /e.pas -o /g.kex', 'tcc: error: /e.pas(3):', status=1)
        failed = volume()
        assert failed.read('/G.KEX') == executable and failed.read('/G.DBG') == symbols
        assert failed.read('/E.PAS') == invalid.read_bytes()
        print('PASS smart linking, -nosmart, Pascal source labels, and failed rebuild protection')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-xdpk.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
