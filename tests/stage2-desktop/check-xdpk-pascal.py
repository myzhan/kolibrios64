#!/usr/bin/env python3
"""Compile and run the original SysUtils unit with a multi-unit Pascal program."""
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
SYSUTILS = '/KOLIBRIOS/DEVELOP/XDPASCAL/UNITS/SYSUTILS.PAS'
SOURCES = {
    'base': """unit Base;
interface
var runs: integer;
function ReadRuns: integer;
implementation
function ReadRuns: integer;
begin Result := runs end;
begin Inc(runs) end.
""",
    'lists': """unit Lists;
interface
uses Base;
type PNode = ^Node;
     Node = record value: Integer; next: PNode end;
function Make(v: Integer): PNode;
function WasInitialized: Boolean;
implementation
var ready: Boolean;
function Make(v: Integer): PNode;
begin
  New(Result);
  Result^.value:=v;
  Result^.next:=Result
end;
function WasInitialized: Boolean;
begin Result := ready end;
initialization
  ready:=ReadRuns=1
end.
""",
    'p': """program Test;
uses Lists, SysUtils, Base;
var x,y:PNode; text:string; pw:PWideChar;
    copybuf:array[0..15] of Char;
    code,num:Integer;
begin
  if not WasInitialized or (ReadRuns <> 1) then Halt(1);
  x:=Make(101);
  y:=x;
  if y^.next^.value <> 101 then Halt(2);
  Dispose(x);
  text:=IntToStr(-108);
  if StrToInt(text) <> -108 then Halt(3);
  pw:=StrToPWideChar(text);
  if PWideCharToStr(pw) <> '-108' then Halt(4);
  if StrToFloat('1.25') <> 1.25 then Halt(5);
  FillChar(copybuf,SizeOf(copybuf),0);
  Move(text[1],copybuf[0],Length(text));
  if copybuf <> text then Halt(6);
  IVal('123x',num,code);
  if (code<>4) or (num<>123) then Halt(7);
  text:='abc'#0'trailing';
  if Length(text)<>3 then Halt(8);
  SetLength(text,2);
  if text<>'ab' then Halt(9);
  WriteLn('Units OK ',FloatToStrF(3.125,ffFixed,6,3))
end.
""",
    'io': """program IO;
type TBinary = file;
procedure CheckFile(const Name:string; N: integer=5);
var f:TBinary; buf:array[0..7] of byte; nread:integer; p:^Byte;
begin
  Assign(f, Name);
  Reset(f,1);
  if (IOResult <> -2) or (IOResult <> 0) then Halt(1);
  Rewrite(f);
  if IOResult <> 0 then Halt(2);
  buf[0]:=11; buf[1]:=0; buf[2]:=255; buf[3]:=42; buf[4]:=32;
  BlockWrite(f,buf,N);
  if (FilePos(f)<>N) or (FileSize(f)<>N) then Halt(3);
  Seek(f,3);
  buf[0]:=15;
  BlockWrite(f,buf[0],1);
  Close(f);
  if IOResult <> 0 then Halt(4);
  Reset(f);
  if (FilePos(f)<>0) or (FileSize(f)<>N) or EOF(f) then Halt(5);
  GetMem(p,8);
  BlockRead(f,p^,2,nread);
  if (nread<>2) or (p^<>11) then Halt(6);
  FreeMem(p);
  Seek(f,1);
  BlockRead(f,buf,8,nread);
  if (nread<>4) or (buf[0]<>0) or (buf[1]<>255) or (buf[2]<>15) then Halt(7);
  if (not EOF(f)) or (IOResult<>0) then Halt(8);
  Close(f)
end;
begin
  CheckFile('/pas.dat');
  WriteLn('File OK')
end.
""",
    'variants': """program VariantTest;
const digits: set of char = ['0'..'9', 'A'..'F', #255];
      names: array[1..2] of string = ('integer','real');
type TTag=(Empty, Number, Text);
     TToken=packed record n:Byte; case kind:TTag of
       Empty,Number:(value:LongInt; y:Integer);
       Text:(ch:Char);
     end;
     TBytes=set of Byte;
var t:TToken; a,b:TBytes; i:Integer; holder: record tok:TToken; y:Integer end;
begin
  if not ('9' in digits) or ('Z' in digits) or not (#255 in digits) then Halt(15);
  if names[2]<>'real' then Halt(16);
  t.n:=7; t.kind:=Number; t.value:=$1234; t.y:=8;
  if (Ord(t.ch)<>52) or (t.y<>8) or (t.n<>7) or (SizeOf(t)<>13) then Halt(10);
  if not (t.kind in [Empty,Number]) then Halt(11);
  i:=63; a:=[0,31..33,i,255]; b:=[32,33]+[63];
  if (a*b<>b) or not (a>=b) or (a-b<>[0,31,255]) then Halt(12);
  if not ([]<=a) or (13 in a) or not (255 in a) then Halt(13);
  holder.y:=19;
  with holder, tok do begin y:=88; kind:=Text end;
  if (holder.tok.y<>88) or (holder.y<>19) then Halt(14);
  WriteLn('Variants and sets OK')
end.
""",
    'nested': """program Nested;
var total: Integer; nums: array[4..6] of Integer;
procedure Outer(var items:array of Integer; var sum:Integer; level:Integer);
var offset: Integer;
  procedure Bump(i:Integer);
  begin
    items[i] := items[i]+offset;
    Inc(sum,items[i])
  end;
  procedure Visit(i:Integer);
    procedure Step;
    begin
      Bump(i);
      if i<High(items) then Visit(i+1)
    end;
  begin Step end;
begin
  offset:=level;
  if level>1 then Outer(items,sum,level-1);
  Visit(0)
end;
begin
  Outer(nums,total,3);
  if (nums[6]<>6) or (total<>30) then Halt(1);
  WriteLn('Static links OK')
end.
""",
    'cycle': 'unit Cycle; interface uses Cycle; implementation end.',
    'bad': 'program Bad; uses Cycle; begin end.',
    'private': 'program Bad; uses Lists; begin ready:=False end.',
}


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN',
                                      '/PROGRAMS/XDPKC.BIN', SYSUTILS)}
    for name, source in SOURCES.items():
        file = work / (name + '.pas')
        file.write_text(source)
        manifest['/SRC/' + file.name.upper()] = file
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    with setup['machine'](work / 'vm', bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](work / 'vm', disk)

        def execute(cmd, status, text=None):
            run(cmd)
            if text:
                line(text)
            line(f'[Program exited] Status {status}')
            ui.key('esc')

        execute('xdpkc -g /src/p.pas -o /p.kex', 0, 'XDPK: /p.kex')
        execute('term --exec /p.kex', 0, 'Units OK 3.125')
        disk_before = ktcc['Fat32'](disk.read_bytes(), long_names=True)
        debug = disk_before.read('/P.DBG').lower()
        for name in ('sysutils', 'base', 'lists', 'p'):
            assert (name + '.pas:').encode() in debug, name
        print('PASS unit initialization, original SysUtils, pointers, records, NUL strings and source lines')
        for name, text in (('io', 'File OK'), ('variants', 'Variants and sets OK'), ('nested', 'Static links OK')):
            execute(f'xdpkc /src/{name}.pas -o /t.kex', 0, 'XDPK: /t.kex')
            execute('term --exec /t.kex', 0, text)
        assert ktcc['Fat32'](disk.read_bytes(), long_names=True).read('/PAS.DAT') == bytes([11, 0, 255, 15, 32])
        print('PASS binary files, packed variants, sets, and recursive captures of open arrays and var parameters')
        for name in ('bad', 'private'):
            execute(f'xdpkc /src/{name}.pas -o /p.kex', 1)
        execute('xdpkc /src/p.pas -o /src/base.pas', 1)
        after = ktcc['Fat32'](disk.read_bytes(), long_names=True)
        for path in ('/SRC/BASE.PAS', SYSUTILS, '/P.KEX', '/P.DBG'):
            assert after.read(path) == disk_before.read(path), path
        print('PASS circular uses, private variables and imported source protection')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-xdpk-pascal.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
