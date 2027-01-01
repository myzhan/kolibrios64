#!/usr/bin/env python3
"""Exercise XD Pascal System file I/O and KolibriOS directory calls on FAT32."""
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

SYSTEM = b"""program FileCalls;
const Path = '/data.bin';
var
  B: array[0..65540] of Byte;
  N, RC: Integer;
  A: TFileAttributes;
begin
  if SizeOf(A) <> 40 then Halt(1);
  if GetFileAttributes(Path, A) <> 5 then Halt(2);
  if ReadFile(Path, B, 8, 0, 0, N) <> 5 then Halt(3);
  if N <> 0 then Halt(4);
  if CreateFile('/locked.txt') = 0 then Halt(5);
  if WriteFile('/locked.txt', B, 4, 0, 0, N) = 0 then Halt(6);
  if N <> 0 then Halt(7);
  if CreateFile(Path) <> 0 then Halt(8);
  if WriteFile(Path, B, -1, 0, 0, N) = 0 then Halt(9);
  if N <> 0 then Halt(10);
  B[0] := 17; B[65535] := 255; B[65536] := 128; B[65540] := 31;
  if WriteFile(Path, B, SizeOf(B), 0, 0, N) <> 0 then Halt(11);
  if N <> SizeOf(B) then Halt(12);
  if GetFileAttributes(Path, A) <> 0 then Halt(13);
  if (A.SizeLo <> SizeOf(B)) or (A.SizeHi <> 0) then Halt(14);
  if ReadFile(Path, B, 5, 0, 1, N) <> 6 then Halt(15);
  if N <> 0 then Halt(16);
  RC := ReadFile(Path, B, 12, 65535, 0, N);
  if (RC <> 6) or (N <> 6) then Halt(17);
  if (B[0] <> 255) or (B[1] <> 128) or (B[5] <> 31) then Halt(18);
  if CreateFile(Path) <> 0 then Halt(19);
  if GetFileAttributes(Path, A) <> 0 then Halt(20);
  if A.SizeLo <> 0 then Halt(21);
  if WriteFile(Path, B, 6, 0, 0, N) <> 0 then Halt(22);
  if WriteFile(Path, B[5], 1, 2, 0, N) <> 0 then Halt(23);
  if K64ReplaceFile('/locked.txt', @B[0], SizeOf(B)) = 0 then Halt(24);
  if K64ReplaceFile('/stage.bin', @B[0], -1) = 0 then Halt(25);
  if K64ReplaceFile('/stage.bin', @B[0], SizeOf(B)) <> 0 then Halt(26);
  if GetFileAttributes('/stage.bin', A) <> 0 then Halt(27);
  if A.SizeLo <> SizeOf(B) then Halt(28);
  if K64DeleteFile('/stage.bin') <> 0 then Halt(29);
  if GetFileAttributes('/stage.bin', A) <> 5 then Halt(30);
  WriteLn('Positioned I/O OK')
end.
"""

TEXT = b"""program TextFiles;
var
  F: Text;
  S: string;
  I: Integer;
  C: Char;
  B: Boolean;
  X: Real;
begin
  Assign(F, '/text.txt');
  Reset(F);
  if (IOResult <> -2) or (IOResult <> 0) then Halt(1);
  Rewrite(F);
  WriteLn(F, 'line one');
  Write(F, 'A ');
  WriteLn(F, -17, ' 2.5 TRUE');
  WriteLn(F);
  Write(F, 'no newline');
  if IOResult <> 0 then Halt(2);
  Close(F);
  Reset(F);
  ReadLn(F, S);
  if S <> 'line one' then Halt(3);
  Read(F, C);
  if C <> 'A' then Halt(4);
  ReadLn(F, I, X, B);
  if (I <> -17) or (X <> 2.5) or not B then Halt(5);
  ReadLn(F, S);
  if S <> '' then Halt(6);
  ReadLn(F, S);
  if S <> 'no newline' then Halt(7);
  if (not EOF(F)) or (IOResult <> 0) then Halt(8);
  Seek(F, 0);
  C := 'L';
  BlockWrite(F, C, 1);
  Seek(F, 0);
  ReadLn(F, S);
  if (S <> 'Line one') or (FilePos(F) <> 10) then Halt(9);
  Close(F);
  Assign(F, '/mixed.txt');
  Reset(F);
  ReadLn(F, S);
  if S <> 'first' then Halt(10);
  ReadLn(F);
  ReadLn(F, I);
  if (I <> 123) or (IOResult <> 0) then Halt(11);
  ReadLn(F, I);
  if (IOResult <> -2) or (IOResult <> 0) then Halt(12);
  Close(F);
  Read(F, C);
  if IOResult <> -2 then Halt(13);
  Assign(F, '/locked.txt');
  Reset(F);
  if IOResult <> 0 then Halt(14);
  Read(F, C);
  if (C <> 'u') or (IOResult <> 0) then Halt(15);
  Seek(F, 0);
  C := 'X';
  BlockWrite(F, C, 1);
  if (IOResult <> -2) or (IOResult <> 0) then Halt(16);
  Close(F);
  Rewrite(F);
  if IOResult <> -2 then Halt(17);
  WriteLn('Text streams OK')
end.
"""

DIRECTORY = b"""program Directories;
uses KolibriOS;
var
  F: TFileAttributes;
  D: TDirectoryEntry;
  N: Integer;
  S: string;
procedure Stamp(var Day: Byte; var Year: Word);
begin
  Day := 15; Year := 2024
end;
begin
  if CreateDirectory('/LAB') <> 0 then Halt(1);
  if CreateDirectory('/LAB') = 0 then Halt(2);
  if not DirectoryExists('/LAB') or FileExists('/LAB') then Halt(3);
  if not SetCurrentDir('/LAB') then Halt(4);
  if GetCurrentDir <> '/LAB' then Halt(5);
  if SetCurrentDir('/absent') then Halt(6);
  if CreateFile('./original file.bin') <> 0 then Halt(7);
  if SetFileSize('original file.bin', 8, 0) <> 0 then Halt(8);
  S := 'OK';
  if WriteFile('original file.bin', S, 2, 2, 0, N) <> 0 then Halt(9);
  if GetFileAttributes('original file.bin', F) <> 0 then Halt(10);
  Stamp(F.ModifyDate.Day, F.ModifyDate.Year);
  F.ModifyDate.Month := 5;
  if F.ModifyTime.Zero <> 0 then Halt(35);
  F.ModifyTime.Hours := 12;
  F.ModifyTime.Minutes := 34;
  F.ModifyTime.Seconds := 56;
  if SetFileAttributes('original file.bin', F) <> 0 then Halt(11);
  if not SetAppDirAsCurrent then Halt(12);
  if GetCurrentDir <> '/' then Halt(13);
  if RenameFile('/LAB/original file.bin', 'result file.bin') <> 0 then Halt(14);
  if not FileExists('/LAB/result file.bin') then Halt(15);
  if FileExists('/LAB/original file.bin') then Halt(16);
  if ReadDirectory('/LAB', 0, D, N) <> 0 then Halt(17);
  if (N <> 1) or (D.Name <> 'result file.bin') then Halt(18);
  if (D.Info.SizeLo <> 8) or (D.Info.ModifyDate.Year <> 2024) then Halt(19);
  if (D.Info.ModifyTime.Hours <> 12) or (D.Info.ModifyTime.Seconds <> 56) then Halt(20);
  if ReadDirectory('/LAB', 1, D, N) <> 6 then Halt(21);
  if (N <> 1) or (D.Name <> '') then Halt(22);
  if ReadFolder('/LAB', 0, D, N) <> 0 then Halt(23);
  if (N <> 3) or (D.Name <> '.') then Halt(24);
  if ReadFolder('/LAB', 2, D, N) <> 0 then Halt(25);
  if D.Name <> 'result file.bin' then Halt(26);
  if ReadDirectory('/missing', 0, D, N) <> 5 then Halt(27);
  if RemoveDirectory('/LAB') = 0 then Halt(28);
  if CreateDirectory('/tmp') <> 0 then Halt(29);
  if CreateFile('/tmp/gone') <> 0 then Halt(30);
  if DeleteFile('/tmp/gone') <> 0 then Halt(31);
  if DeleteFile('/tmp/gone') <> 5 then Halt(32);
  if RemoveDirectory('/tmp') <> 0 then Halt(33);
  if DirectoryExists('/tmp') then Halt(34);
  WriteLn('Directories OK')
end.
"""


def check(work, bin_dir, native=False):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN')}
    probes = [('s', SYSTEM, 'Positioned I/O OK'), ('t', TEXT, 'Text streams OK')]
    if native:
        source = '/KOLIBRIOS/DEVELOP/XDPASCAL/NATIVE/'
        for name in ('X64.KEX', 'UNITS/SYSTEM.PAS', 'UNITS/STARTUP.BIN'):
            manifest['/' + name] = files[source + name]
    else:
        manifest['/PROGRAMS/XDPKC.BIN'] = files['/PROGRAMS/XDPKC.BIN']
        probes.append(('d', DIRECTORY, 'Directories OK'))
    fixtures = [(stem.upper() + '.PAS', data) for stem, data, _ in probes]
    fixtures += [('LOCKED.TXT', b'unchanged'), ('MIXED.TXT', b'first\rsecond\n123\r\ninvalid\n')]
    for name, data in fixtures:
        path = work / name
        path.write_bytes(data)
        manifest['/'+name] = path
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)
        for stem, _, expected in probes:
            run(f'term --exec /x64.kex /{stem}.pas' if native else f'xdpkc /{stem}.pas')
            line('Complete. Code size:' if native else f'XDPK: /{stem}.kex')
            line('[Program exited] Status 0')
            ui.key('esc')
            run(f'term --exec /{stem}.kex')
            line(expected)
            line('[Program exited] Status 0')
            ui.key('esc')
            print('PASS', 'X64' if native else 'XDPK', expected, flush=True)
    fs = ktcc['Fat32'](disk.read_bytes(), long_names=True)
    assert fs.read('/LOCKED.TXT') == b'unchanged'
    assert fs.read('/DATA.BIN') == bytes([255, 128, 31, 0, 0, 31])
    assert fs.read('/TEXT.TXT') == b'Line one\r\nA -17 2.5 TRUE\r\n\r\nno newline'
    if not native:
        assert fs.read('/LAB/result file.bin') == b'\0\0OK\0\0\0\0'
        assert 'TMP' not in {entry.name.upper() for entry in fs.readdir('/')}
    print('PASS XD Pascal FAT32 contents and read-only preservation')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--native', action='store_true', help='compile System tests using X64.KEX')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-xdpk-fs.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.native)
