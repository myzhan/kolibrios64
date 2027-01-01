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


# Fill FAT32 using native file calls after the large-image success cases.
# Discard the last complete block to leave room for a map and its rollback,
# but less than two MiB for the replacement executable.
FILL = '''program Pressure;
uses SysUtils;
var block: array[0..1048575] of Byte; i: Integer; path: string;
begin
  i := 0;
  repeat
    Inc(i);
    path := '/pad' + IntToStr(i);
  until K64ReplaceFile(@path[1], @block[0], SizeOf(block)) <> 0;
  if i < 2 then Halt(1);
  path := '/pad' + IntToStr(i - 1);
  if K64DeleteFile(@path[1]) <> 0 then Halt(2);
  if CreateFile('/empty.dbg') <> 0 then Halt(3);
  WriteLn('disk pressure')
end.
'''


# Force a writable image larger than the 256 MiB native global segment.
LARGE_BSS = """program LargeBss;
const seed: Integer = 39;
var arr: array[0..269484031] of Byte;
begin
  if (arr[0] <> 0) or (arr[269484031] <> 0) then Halt(2);
  arr[269484031] := seed + 3;
  WriteLn('BSS=', arr[269484031])
end.
"""


def large_data():
    return """{$APPTYPE CONSOLE}
program LargeData;
const data: array [0..8192] of string = (
""" + ("'abc',"*64+"\n")*128 + """'tail');
var buf: array[0..1048577] of Byte;
begin
  if (data[0] <> 'abc') or (data[8192] <> 'tail') then Halt(2);
  if (buf[0] <> 0) or (buf[1048577] <> 0) then Halt(3);
  buf[1048577] := 42;
  WriteLn('large data ', buf[1048577])
end.
"""


def large_code():
    return """program LargeCode;
var n: Integer;
begin
  n := 0;
""" + ("n:=n+1;"*64+"\n")*1200 + """  if n <> 76800 then Halt(2);
  WriteLn('large code ',n)
end.
"""

def check_segments(fs, name, heap=False):
    image = fs.read('/' + name + '.KEX')
    magic, header, entry, flags = struct.unpack_from('<8sIIQ', image)
    assert (magic, header, entry, flags) == (b'K64APP01', 48, 119, 5)
    assert not any(image[24:40])
    rx, rw, main, init, total, code = struct.unpack_from('<6I', image, 40)
    assert main < code and init <= total
    if heap:
        assert rw == init and total > 256 * 1024 * 1024
    else:
        assert rw == total + 4096
    assert rx == (code + 2048 + 4095) & ~4095 and len(image) == rx + init
    assert not any(image[2048 + code:rx])
    symbols = parse_map(fs.read('/' + name + '.DBG'))
    base = 0x400000800
    assert symbols['main'] == base + main
    assert all(base <= pc < base + code for pc in symbols.values())
    return code, init


def check(work, bin_dir):
    files = fixture_manifest(suite['builder'], ROOT / 'user/desktop-manifest.json')
    manifest = {p[len(NATIVE)-1:]: src for p, src in files.items() if p.startswith(NATIVE)}
    # The installed paths sit outside NATIVE/. Keep the original i386
    # unit in place so accidentally using it fails the executable comparison.
    manifest.update({p: src for p, src in files.items() if p.startswith(NATIVE+'UNITS/')
                     or p in ('/PROGRAMS/XDPK.BIN', XP+'XDPK.KEX', XP+'UNITS/SYSTEM.PAS', '/SYS/DEVELOP/XDPK')})
    # Build the unmodified 32-bit-target compiler inside the native guest.
    # Keep its own runtime alongside it and separate from the 64-bit units.
    for unit in ('XDPK', 'SCANNER', 'PARSER', 'COMMON', 'CODEGEN', 'LINKER'):
        path = XP + 'PROJECTS2025/COMPILER/' + unit + '.PAS'
        manifest['/ORIG/' + unit + '.PAS'] = files[path]
    manifest['/I386/UNITS/SYSTEM.PAS'] = files[XP + 'UNITS/SYSTEM.PAS']
    manifest['/I386/HELLO.PAS'] = files[XP + 'PROJECTS2025/HELLO.PAS']
    for name, source in [('FILL', FILL), ('BIG', large_data()), ('CODE', large_code()),
                         ('BSS', LARGE_BSS), ('G', PROGRAM), ('CALLBACKS', UNIT), ('PTR', POINTER),
                         ('BAD', 'program Bad; begin z := 0 end.')]:
        path = work / (name + '.pas')
        path.write_text(source)
        manifest['/' + name + '.PAS'] = path
    for locked in ('LOCKED.DBG', 'NEW.KEX', 'EMPTY.KEX', 'BLOCK.DBG/CHILD'):
        manifest['/' + locked] = work / 'G.pas'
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
        ('/programs/xdpk.bin -segments -g /g.pas -o /small.kex', 0, b'XDPK: /small.dbg'),
        ('/small.kex', 0, b'linked 42'),
        ('/third.kex -g /big.pas', 0, b'XDPK: /big.dbg'),
        ('/big.kex', 0, b'large data 42'),
        ('/third.kex -g /code.pas', 0, b'XDPK: /code.dbg'),
        ('/code.kex', 0, b'large code 76800'),
        ('/third.kex -segments -g /bss.pas', 0, b'XDPK: /bss.dbg'),
        ('/bss.kex', 0, b'BSS=42'),
        ('/third.kex /g.pas -o /locked.kex', 0, b'Complete.'),
        ('/third.kex -g /ptr.pas /locked.kex', 1, b'Cannot write /locked.dbg'),
        ('/third.kex -g /ptr.pas /block.kex', 1, b'Cannot preserve /block.dbg'),
        ('/third.kex -g /ptr.pas /new.kex', 1, b'Cannot write /new.kex'),
        ('/third.kex /fill.pas', 0, b'Complete.'),
        ('/fill.kex', 0, b'disk pressure'),
        ('/third.kex -g /ptr.pas /empty.kex', 1, b'Cannot write /empty.kex'),
        ('/third.kex -g /big.pas /smart.kex', 1, b'Cannot write /smart.kex'),
        ('/third.kex /big.pas /plain.kex', 1, b'Cannot write /plain.kex'),
        ('/smart.kex', 0, b'linked 42'),
        ('/third.kex -g /g.pas /again.kex', 0, b'Complete.'),
    ]
    # Only the Pascal compiler and its children are invoked. Each command
    # includes an explicit executable to bypass the harness's default driver.
    commands = ['!' + c[0] for c in cases]
    results = suite['run_batch'](work, bin_dir, manifest, commands, memory=768)
    for (command, status, expected), (code, output) in zip(cases, results, strict=True):
        assert status == code and expected in output, (command, code, output[-1000:])
    fs = suite['fat']['Fat32']((work / 'disk.img').read_bytes(), long_names=True)
    smart = fs.read('/SMART.KEX')
    full = fs.read('/FULL.KEX')
    assert smart == fs.read('/ORIG.KEX') and full == fs.read('/SYS.KEX')
    assert fs.read('/SMART.DBG') == fs.read('/ORIG.DBG')
    assert fs.read('/LOCKED.KEX') == smart
    for path in ('LOCKED.DBG', 'NEW.KEX', 'EMPTY.KEX', 'BLOCK.DBG/CHILD'):
        assert fs.read('/' + path) == PROGRAM.encode()
    assert not {'NEW.DBG', 'BLOCK.KEX'} & {e.name.upper() for e in fs.root()}
    assert fs.read('/EMPTY.DBG') == b''
    print('PASS read-only output, directory, absent/empty map and FAT32 out-of-space rollback')
    check_segments(fs, 'BSS', heap=True)
    assert check_segments(fs, 'BIG')[1] > 2**21
    assert check_segments(fs, 'CODE')[0] > 2**21
    _, init, _, code = struct.unpack_from('<4I', smart, 24)
    assert check_segments(fs, 'SMALL') == (code, init)
    print('PASS segmented Pascal code, initialized data, BSS and high-address debug maps')
    print('PASS installed XD Pascal paths and', len(commands), 'commands')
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
    assert 'LinkRoutines' in seed_map and 'BuildDebugMap' in seed_map and 'PublishOutputs' in seed_map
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
