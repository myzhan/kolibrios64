#!/usr/bin/env python3
"""Run XD Pascal record, string, matrix and callback examples on x86-64."""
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
EXAMPLES = '/KOLIBRIOS/DEVELOP/XDPASCAL/PROJECTS2025/'
NATIVE = '/KOLIBRIOS/DEVELOP/XDPASCAL/NATIVE/'


NATIVE_ARRAYS = b"""program Rebase;
type
  TVisit = function(var a: array of Integer; tail: Integer): Integer;
  TList = array[-2..2] of Integer;
var
  data: TList;
  pair: array[4..5] of Integer;
  chars: array[0..3] of Char;
  labelText: string[9];
  block: array[0..1023] of Byte;
  visit: TVisit;
  calls: Integer;

procedure Modify(a: array of Integer);
begin
  if (Length(a) <> 5) or (a[0] <> 11) then Halt(2);
  a[0] := 28;
  Exit
end;

function Inner(var values: array of Integer; tail: Integer): Integer;
begin
  if (Low(values) <> 0) or (High(values) <> 4) or (Length(values) <> 5) then Halt(3);
  if (SizeOf(values) <> 20) or (values[High(values)] <> 42) then Halt(4);
  Modify(values);
  if values[0] <> 11 then Halt(5);
  values[1] := values[0] + values[High(values)];
  Result := tail + Length(values)
end;

procedure Outer(prefix: Integer; var a, b: array of Integer; const c: array of Char);
  procedure Nested;
  begin
    if (prefix <> 12) or (Length(a) <> 5) or (Length(b) <> 2) then Halt(6);
    if (Length(c) <> 4) or (c[High(c)] <> 'K') then Halt(7);
    if visit(a, 100) <> 105 then Halt(8);
    b[High(b)] := a[1];
  end;
begin
  Nested
end;

function Raw(var items: array of Integer; count: Integer): Integer cdecl;
begin
  Result := items[count-1]
end;

function Index: Integer;
begin
  Inc(calls);
  Result := 1
end;

begin
  FillChar(block, SizeOf(block), #88);
  block[511] := 19;
  Move(block[0], block[1], 1023);
  if (block[512] <> 19) or (block[1023] <> 88) then Halt(13);
  Move(block[1], block[0], 1023);
  if (block[511] <> 19) or (block[512] <> 88) then Halt(14);
  labelText := 'Hi';
  if (Length(labelText) <> 2) or (Length(chars) <> 4) then Halt(9);
  if (Low(data) <> -2) or (High(data) <> 2) or (Length(data) <> 5) then Halt(10);
  data[Low(data)] := 11;
  data[High(data)] := 42;
  chars[3] := 'K';
  if Raw(data, 5) <> 42 then Halt(15);
  visit := @Inner;
  Outer(12, data, pair, chars);
  if (data[-2] <> 11) or (data[-1] <> 53) or (pair[5] <> 53) then Halt(11);
  data[Index] := 17;
  if (data[1] <> 17) or (calls <> 1) then Halt(12);
  WriteLn('rebasing checked');
  data[Low(data) - calls] := 1
end.
"""

BOUNDS = b"""program Bounds;
var data: array[-2..2] of Integer;
procedure Inner(var values: array of Integer);
begin
  if (Low(values) <> 0) or (High(values) <> 4) or (Length(values) <> 5) then Halt(5);
  if values[High(values)] <> 42 then Halt(6);
  WriteLn('bounds checked');
  values[Length(values)] := 1
end;
procedure Outer(var values: array of Integer);
begin
  Inner(values)
end;
begin
  data[High(data)] := 42;
  Outer(data)
end.
"""


def check(work, bin_dir, native=False):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN')}
    if native:
        manifest['/X.KEX'] = files[NATIVE+'X64.KEX']
        for name in ('SYSTEM.PAS', 'STARTUP.BIN'):
            manifest['/UNITS/'+name] = files[NATIVE+'UNITS/'+name]
    else:
        manifest['/PROGRAMS/XDPKC.BIN'] = files['/PROGRAMS/XDPKC.BIN']
    for name in ('SPIRALMAT', 'SIERPINSKI', 'SORT', 'FACTOR'):
        manifest['/' + name + '.PAS'] = files[EXAMPLES + name + '.PAS']
    bounds = work / 'bounds.pas'
    bounds.write_bytes(BOUNDS)
    if native:
        extra = work / 'extra.pas'
        extra.write_bytes(NATIVE_ARRAYS)
        manifest['/E.PAS'] = extra
    manifest['/B.PAS'] = bounds
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    with setup['machine'](work / 'vm', bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](work / 'vm', disk)

        def done():
            line('[Program exited] Status 0')
            ui.key('esc')

        def launch(name):
            if native:
                run(f'term --exec /x.kex /{name}.pas')
                line('Complete. Code size:')
            else:
                run(f'xdpkc /{name}.pas')
                line(f'XDPK: /{name}.kex')
            done()
            if native:
                volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
                src = f'/{name.upper()}.PAS'
                assert volume.read(src) == (ROOT / manifest[src]).read_bytes()
                code = volume.read(f'/{name.upper()}.KEX')
                stub = volume.read('/UNITS/STARTUP.BIN')
                assert code[:24] == stub[:24] and code[40:2048] == stub[40:]
            run(f'term --exec /{name}.kex')

        def enter(prompt, key):
            line(prompt)
            ui.key(key)
            ui.key('ret')

        launch('spiralmat')
        line('  15  24  25  20   7')
        line('  13  12  11  10   9')
        done()
        print('PASS SpiralMat record constants, enumerations and matrix return')
        launch('sierpinski')
        line('* * * * * * * * * * * * * * * *')
        done()
        print('PASS Sierpinski string results and indexed character writes')
        launch('sort')
        enter('Select order', 'a')
        enter('Select method', 'q')
        line('Sorted: TRUE')
        line('Done.')
        ui.key('ret')
        done()
        print('PASS Sort nested recursion, function pointers and var arguments')
        launch('factor')
        enter('From number', '6')
        enter('To number', '9')
        line('6 = 2 3')
        line('7 = 7')
        line('8 = 2 2 2')
        line('9 = 3 3')
        line('Done.')
        ui.key('ret')
        done()
        print('PASS Factor integer input and output')
        if native:
            launch('e')
            line('rebasing checked')
            line('[Program exited] Status 201')
            ui.key('esc')
            print('PASS grouped arrays, nested access, indirect calls, value copies and lower bound')
        launch('b')
        line('bounds checked')
        line('[Program exited] Status 201')
        ui.key('esc')
        print('PASS array bounds, rebasing and open-array length forwarding')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--native', action='store_true', help='use the native x86-64 Pascal compiler')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-xdpk-arrays.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.native)
