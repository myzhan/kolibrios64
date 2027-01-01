#!/usr/bin/env python3
"""Verify smart linking, KolDbg maps and self-hosting in native XD Pascal."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
suite = runpy.run_path(str(HERE / 'check-ktcc-upstream.py'))
parse_map = runpy.run_path(str(HERE / 'check-ktcc-debug.py'))['parse']
XP = '/KOLIBRIOS/DEVELOP/XDPASCAL/'
NATIVE = XP + 'NATIVE/'

PROGRAM = """program Probe;
uses Callbacks;
type TAction = function(i: Integer): Integer;
var dispatch: TAction;
    count: Integer;
procedure Dead;
const unused: Integer = 777;
begin
  WriteLn('unused routine marker', unused);
  Dead
end;
const saved: Integer = 22;
procedure Invoke;
  function Adjust(i: Integer): Integer;
  begin
    Result := dispatch(i) + saved
  end;
begin
  count := Adjust(19)
end;
begin
  dispatch := @Bump;
  Invoke;
  if count <> 42 then Halt(7);
  WriteLn('linked ', count)
end.
"""
UNIT = """unit Callbacks;
interface
function Bump(i: Integer): Integer;
procedure Skip;
implementation
procedure Skip;
begin
  WriteLn('dead unit marker')
end;
function Bump(i: Integer): Integer;
begin
  if i < 20 then Result := Bump(i + 1) else Result := i
end;
end.
"""


POINTER = """program ByteOffsets;
var data: array[0..4] of Char; p: Pointer; delta: Integer;
begin
  if (SizeOf(Integer) <> 4) or (SizeOf(Pointer) <> 8) then Halt(1);
  data[0] := 'a'; data[1] := 'b'; data[2] := 'c'; data[3] := 'd'; data[4] := 'e';
  p := @data[2]; delta := -2;
  if PChar(Integer(p))^ <> 'c' then Halt(2);
  if PChar(Integer(p) + delta)^ <> 'a' then Halt(3);
  if PChar(Integer(p) - delta)^ <> 'e' then Halt(4);
  if PChar(delta + Integer(p) + 1)^ <> 'b' then Halt(5);
  if PChar(2 + Integer(p) - 1)^ <> 'd' then Halt(6);
  WriteLn('byte offsets OK')
end.
"""


def check(work, bin_dir):
    files = fixture_manifest(suite['builder'], ROOT / 'user/desktop-manifest.json')
    manifest = {p[len(NATIVE)-1:]: src for p, src in files.items() if p.startswith(NATIVE)}
    # The two installed paths sit outside NATIVE/. Keep the original i386
    # unit in place so accidentally using it fails the executable comparison.
    manifest.update({p: src for p, src in files.items() if p.startswith(NATIVE+'UNITS/')
                     or p in (XP+'XDPK.KEX', XP+'UNITS/SYSTEM.PAS', '/SYS/DEVELOP/XDPK')})
    # Build the unmodified 32-bit-target compiler inside the native guest.
    # Keep its own runtime alongside it and separate from the 64-bit units.
    for unit in ('XDPK', 'SCANNER', 'PARSER', 'COMMON', 'CODEGEN', 'LINKER'):
        path = XP + 'PROJECTS2025/COMPILER/' + unit + '.PAS'
        manifest['/ORIG/' + unit + '.PAS'] = files[path]
    manifest['/I386/UNITS/SYSTEM.PAS'] = files[XP + 'UNITS/SYSTEM.PAS']
    manifest['/I386/HELLO.PAS'] = files[XP + 'PROJECTS2025/HELLO.PAS']
    for name, source in [('G', PROGRAM), ('CALLBACKS', UNIT), ('PTR', POINTER),
                         ('BAD', 'program Bad; begin z := 0 end.')]:
        path = work / (name + '.pas')
        path.write_text(source)
        manifest['/' + name + '.PAS'] = path
    cases = [
        ('/x64.kex /g.pas -g -o /smart.kex', 0, b'XDPK: /smart.dbg'),
        ('/x64.kex -g -nosmart /g.pas /full.kex', 0, b'XDPK: /full.dbg'),
        ('/x64.kex -o /plain.kex /g.pas', 0, b'Complete. Code size:'),
        ('/x64.kex /bad.pas -g -o /smart.kex', 1, b'Error:'),
        ('/x64.kex /g.pas -g -o /smart.DBG', 1, b'Debug output would replace'),
        ('/x64.kex /g.pas -o /G.PAS', 1, b'Output would replace source'),
        ('/x64.kex /g.pas -o', 1, b'Usage:'),
        ('/x64.kex /g.pas /smart.kex -o /bad.kex', 1, b'Usage:'),
        ('/x64.kex -unknown /g.pas', 1, b'Usage:'),
        ('/x64.kex -h', 0, b'Usage:'),
        ('/x64.kex --help', 0, b'Usage:'),
        ('/smart.kex', 0, b'linked 42'),
        ('/full.kex', 0, b'linked 42'),
        ('/x64.kex -nosmart -o /all.kex /xdpk.pas', 0, b'Complete. Code size:'),
        ('/all.kex /xdpk.pas -o /next.kex', 0, b'Complete. Code size:'),
        ('/next.kex -g /xdpk.pas /third.kex', 0, b'XDPK: /third.dbg'),
        ('/third.kex -g /g.pas -o /again.kex', 0, b'XDPK: /again.dbg'),
        ('/again.kex', 0, b'linked 42'),
        ('/third.kex /ptr.pas', 0, b'Complete. Code size:'),
        ('/ptr.kex', 0, b'byte offsets OK'),
        ('/third.kex /orig/xdpk.pas -o /i386/cross.kex', 0, b'Complete. Code size:'),
        ('/i386/cross.kex /i386/hello.pas', 0, b'Complete. Code size:'),
        ('/kolibrios/develop/xdpascal/xdpk.kex /g.pas -g -o /orig.kex', 0, b'XDPK: /orig.dbg'),
        ('/SYS/DEVELOP/XDPK /g.pas -nosmart /sys.kex', 0, b'XDPK: /sys.kex'),
    ]
    # Only the Pascal compiler and its children are invoked. Each command
    # includes an explicit executable to bypass the harness's default driver.
    commands = ['!' + c[0] for c in cases]
    results = suite['run_batch'](work, bin_dir, manifest, commands)
    for (command, status, expected), (code, output) in zip(cases, results, strict=True):
        assert status == code and expected in output, (command, code, output[-1000:])
    fs = suite['fat']['Fat32']((work / 'disk.img').read_bytes(), long_names=True)
    smart = fs.read('/SMART.KEX')
    full = fs.read('/FULL.KEX')
    assert smart == fs.read('/ORIG.KEX') and full == fs.read('/SYS.KEX')
    assert fs.read('/SMART.DBG') == fs.read('/ORIG.DBG')
    print('PASS both installed XD Pascal paths and', len(commands), 'commands')
    assert fs.read('/G.PAS') == PROGRAM.encode()
    assert fs.read('/I386/CROSS.KEX')[:8] == b'K64APP01'
    hello = fs.read('/I386/HELLO.KEX')
    magic, version, entry, end, memory, stack, cmd, path = struct.unpack_from('<8s7I', hello)
    assert magic == b'MENUET01' and version == 1
    assert 36 <= entry < end == len(hello) <= path < cmd < stack == memory
    assert b'Hello, World!' in hello
    print('PASS native Pascal bootstrap built the original compiler and an i386 MENUET01 program')
    assert fs.read('/X64.KEX') == fs.read('/NEXT.KEX') == fs.read('/THIRD.KEX')
    seed_map = parse_map(fs.read('/THIRD.DBG'))
    assert len(seed_map) > 1000
    assert seed_map['main'] == 0x100400800 + struct.unpack_from('<I', fs.read('/X64.KEX'), 24)[0]
    assert 'LinkRoutines' in seed_map and 'WriteDebugMap' in seed_map
    assert len(fs.read('/ALL.KEX')) > len(fs.read('/NEXT.KEX'))
    assert smart == fs.read('/PLAIN.KEX') == fs.read('/AGAIN.KEX')
    assert fs.read('/SMART.DBG') == fs.read('/AGAIN.DBG')
    assert len(smart) < len(full)
    for marker in (b'unused routine marker', b'dead unit marker'):
        assert marker in full and marker not in smart
    for image, path in [(smart, '/SMART.DBG'), (full, '/FULL.DBG')]:
        symbols = parse_map(fs.read(path))
        base = 0x100400800
        main, init, total, code = struct.unpack_from('<4I', image, 24)
        assert init <= total and 2048 + code + init == len(image)
        assert all(base <= pc < base + code for pc in symbols.values())
        assert symbols['main'] == base + main == symbols['g.pas:21']
        assert symbols['main'] < symbols['g.pas:22'] < symbols['g.pas:23']
        assert symbols['Bump'] <= symbols['CALLBACKS.pas:12'] < symbols['Invoke']
        for label in ('Dead', 'Skip', 'g.pas:9', 'CALLBACKS.pas:8'):
            assert (label in symbols) == (path == '/FULL.DBG'), label
    print('PASS Pascal smart links', len(smart), 'vs', len(full),
          'bytes, debug symbols, callbacks, recursion, globals, errors and three bootstrap stages')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-xdpk-link.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
