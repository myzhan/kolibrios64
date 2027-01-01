#!/usr/bin/env python3
"""Run XD Pascal methods and interface dispatch, then render the original scene."""
import argparse
from pathlib import Path
import runpy
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
EXAMPLES = '/KOLIBRIOS/DEVELOP/XDPASCAL/PROJECTS2025/'
NATIVE = '/KOLIBRIOS/DEVELOP/XDPASCAL/NATIVE/'

PROBE = """program Dispatch;
type
  A = record value: Integer; end;
  B = record other: Integer; end;
  Counter = interface
    Change: procedure(var step: Integer);
    Get: function: Integer;
  end;
procedure Change for x: A (var step: Integer);
begin Inc(x.value,step); Inc(step) end;
procedure Change for x: B (var step: Integer);
begin Dec(x.other,step); Inc(step) end;
function Get for x: A: Integer;
begin Result:=x.value end;
function Get for x: B: Integer;
begin Result:=x.other end;
var
  obj1: A; obj2: B; items: array[1..2] of Counter;
  n, calls: Integer;
function Index: Integer;
begin Inc(calls); Result:=2 end;
begin
  obj1.value:=10; obj2.other:=20; n:=3;
  items[1]:=obj1; items[2]:=obj2;
  items[1].Change(n);
  items[Index].Change(n);
  if (calls<>1) or (n<>5) or (obj1.value<>13) or (obj2.other<>16) then Halt(1);
  if (items[1].Get()<>13) or (items[2].Get()<>16) then Halt(2);
  with obj2 do Change(n);
  if (obj2.Get()<>11) or (n<>6) then Halt(3);
  WriteLn('Methods OK')
end.
"""


def scene(payload):
    header = b'P6 640 480 255 '
    assert payload[:len(header)] == header, payload[:32]
    body = payload[len(header):]
    assert len(body) == 640*480*3, len(body)
    # The stochastic renderer varies between boots. Check the sky and
    # independent material regions instead of comparing a single seed.
    def region(x, y, w, h):
        return [tuple(body[i:i+3]) for row in range(y, y+h)
                for i in range(3*(row*640+x), 3*(row*640+x+w), 3)]

    sky = region(0, 0, 32, 32)
    assert sky.count((51, 51, 51)) > 970, sky[:5]
    sphere = region(375, 215, 50, 50)
    assert sum(r > b > g for r, g, b in sphere) > 1500, sphere[:5]
    assert len(set(region(160, 130, 310, 240))) > 100
    print('PASS original raytracer P6 header, 640x480 RGB pixels, sky and sphere')


def check(work, bin_dir, native=False):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN')}
    if native:
        manifest['/X.KEX'] = files[NATIVE+'X64.KEX']
        for name in ('SYSTEM.PAS', 'STARTUP.BIN'):
            manifest['/UNITS/'+name] = files[NATIVE+'UNITS/'+name]
    else:
        manifest['/PROGRAMS/XDPKC.BIN'] = files['/PROGRAMS/XDPKC.BIN']
    manifest['/R.PAS'] = files[EXAMPLES+'RAYTRACER.PAS']
    for name, src in [('m', PROBE), ('bad', PROBE.replace('Get: function: Integer;',
                                                        'Get: function: Boolean;'))]:
        path = work / (name+'.pas')
        path.write_text(src)
        manifest['/'+path.name.upper()] = path
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    with setup['machine'](work / 'vm', bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](work / 'vm', disk)

        def finish(status=0):
            line(f'[Program exited] Status {status}')
            ui.key('esc')

        def compile_program(name, status=0):
            if native:
                run(f'term --exec /x.kex /{name}.pas')
                if not status:
                    line('Complete. Code size:')
            else:
                run(f'xdpkc /{name}.pas')
            finish(status)
            volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
            src = f'/{name.upper()}.PAS'
            assert volume.read(src) == (ROOT / manifest[src]).read_bytes()
            output = f'{name.upper()}.KEX'
            if status:
                assert all(e.name.upper() != output for e in volume.readdir('/'))
            elif native:
                code = volume.read('/'+output)
                stub = volume.read('/UNITS/STARTUP.BIN')
                assert code[:24] == stub[:24] and code[40:2048] == stub[40:]

        compile_program('m')
        run('term --exec /m.kex')
        line('Methods OK')
        finish()
        compile_program('bad', 1)
        print('PASS method overloads, writable receivers, single evaluation and signature rejection')
        compile_program('r')
        run('term --exec /r.kex')
        line('Rays per pixel')
        ui.key('1')
        ui.key('ret')
        # Rendering and the console's per-scanline progress can take
        # considerably longer under software emulation than one UI action.
        deadline = time.monotonic()+240
        while time.monotonic() < deadline:
            volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
            if any(entry.name.upper() == 'SCENE.PPM' and entry.size >= 640*480*3
                   for entry in volume.readdir('/')):
                break
            time.sleep(1)
        line('Done. See scene.ppm')
        ui.key('ret')
        finish()
        scene(ktcc['Fat32'](disk.read_bytes(), long_names=True).read('/SCENE.PPM'))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--native', action='store_true', help='use the native x86-64 Pascal compiler')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-xpmethods.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.native)
