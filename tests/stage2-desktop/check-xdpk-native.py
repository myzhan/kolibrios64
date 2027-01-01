#!/usr/bin/env python3
"""Bootstrap XD Pascal twice on a guest disk with no KTCC or C frontend."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
XP = '/KOLIBRIOS/DEVELOP/XDPASCAL/'
NATIVE = XP+'NATIVE/'


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/XDPK.BIN')}
    manifest.update({p: src for p, src in files.items() if p.startswith(NATIVE)})
    manifest['/HELLO.PAS'] = files[XP+'PROJECTS2025/HELLO.PAS']
    manifest['/N.PAS'] = files[XP+'PROJECTS2025/ENTERNUMBER.PAS']
    manifest['/A.PAS'] = files[XP+'PROJECTS2025/CMDLINEARGS.PAS']
    probe = work / 'probe.pas'
    probe.write_text("""program Probe;
(* Delimited comments must not consume a following expression. *)
type TSmall = packed record one: Byte end;
var x: ^Integer; s: string; a: array[-1..2] of Integer; n: Integer;
    tiny: TSmall; b: Byte; w: Word;
function Small: TSmall;
begin Result.one := 123 end;
function Half(v: Double): Double;
begin Result := v / 2.0 end;
function F(i: Integer): Integer;
begin
  if i < 2 then Result := 1 else Result := i * F(i - 1);
end;
begin
  if SizeOf(Pointer) <> 8 then Halt(1);
  New(x); x^ := F(6); a[-1] := x^; Dispose(x);
  if a[-1] <> 720 then Halt(2);
  s := 'abcdef';
  Move(s[1], s[2], 5);
  if s <> 'aabcde' then Halt(3);
  if Abs(Sqrt(2.25) - 1.5) > 0.00001 then Halt(4);
  n := 0;
  while n < 3 do Inc(n);
  if Abs(Half(4.0) + Half(6.0) - 5.0) > 0.00001 then Halt(5);
  tiny := Small;
  if tiny.one <> 123 then Halt(6);
  x := @a[0]; Inc(x, n - 1); x^ := 37;
  Dec(x, 3);
  if (x^ <> 720) or (a[2] <> 37) then Halt(7);
  b := 250; Inc(b, 8);
  w := 1; Dec(w, 2);
  if (b <> 2) or (w <> 65535) then Halt(8);
  WriteLn('Native OK ', a[-1], ' ', n);
end. (* trailing comment *)
""")
    manifest['/PROBE.PAS'] = probe
    # The second compiler runs at the root, with its own units directory.
    for name in ('SYSTEM.PAS', 'SYSUTILS.PAS', 'STARTUP.BIN'):
        manifest['/UNITS/'+name] = files[NATIVE+'UNITS/'+name]
    bad = work / 'bad.pas'
    bad.write_text('program Bad; begin writeln( end.')
    manifest['/BAD.PAS'] = bad
    for name, suffix in [('tail', ' extra'), ('open', ' (* unclosed')]:
        path = work / (name+'.pas')
        path.write_text('program Invalid; begin end.'+suffix)
        manifest['/'+name.upper()+'.PAS'] = path
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    with setup['machine'](work / 'vm', bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](work / 'vm', disk, timeout=150)

        key = ui.key
        ui.key = lambda k: key('shift-apostrophe' if k == '"' else k)

        def execute(command, message, status=0):
            run('term --exec '+command.lower())
            line(message)
            line(f'[Program exited] Status {status}')
            ui.key('esc')
            print('PASS', command, flush=True)

        def read(path):
            return ktcc['Fat32'](disk.read_bytes(), long_names=True).read(path)

        seed = NATIVE+'X64.KEX'
        complete = 'Complete. Code size:'
        execute(seed+' /hello.pas', complete)
        hello = read('/HELLO.KEX')
        assert hello[:8] == b'K64APP01'
        # No TERM prefix. Both explicit APPTYPE CONSOLE programs must
        # relaunch with the supplied arguments when run from the desktop.
        run('xdpk /hello.pas -o /direct.kex')
        line(complete)
        line('[Program exited] Status 0')
        ui.key('esc')
        assert read('/DIRECT.KEX') == hello
        run('/direct.kex')
        line('Hello, World!')
        line('[Program exited] Status 0')
        ui.key('esc')
        print('PASS desktop Pascal compiler and automatic console attachment', flush=True)
        execute('/hello.kex', 'Hello, World!')
        execute(seed+' '+NATIVE+'XDPK.PAS /next.kex', complete)
        assert read('/NEXT.KEX') == read(seed)
        execute('/next.kex '+NATIVE+'XDPK.PAS /third.kex', complete)
        assert read('/THIRD.KEX') == read(seed)
        for name in ('bad', 'tail', 'open'):
            execute(f'/third.kex /{name}.pas /hello.kex', f'{name}.pas (1) Error:', 1)
            assert read('/HELLO.KEX') == hello
        execute('/third.kex /hello.pas /child.kex', complete)
        assert read('/CHILD.KEX') == hello
        execute('/child.kex', 'Hello, World!')
        execute('/third.kex /probe.pas', complete)
        execute('/probe.kex', 'Native OK 720 3')
        execute('/third.kex /a.pas', complete)
        execute('/a.kex x "two words"', 'ParamStr(2) = two words')
        execute('/third.kex /n.pas', complete)
        run('term --exec /n.kex')
        line('Enter Number please:')
        for k in ('minus', '4', '1', 'backspace', '2', 'ret'):
            ui.key(k)
        line('You entered "-42"')
        line('[Program exited] Status 0')
        ui.key('esc')
        print('PASS signed input and backspace', flush=True)
        source = read('/HELLO.PAS')
        execute('/third.kex /a.pas /hello.pas', 'a.pas (23) Error: Output would replace source', 1)
        assert read('/HELLO.PAS') == source


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-xdpk-native.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
