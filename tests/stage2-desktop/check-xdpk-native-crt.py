#!/usr/bin/env python3
"""Compile stock CRT examples with the guest's self-hosted x86-64 Pascal compiler."""
import argparse
from math import exp, pi, sin
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
crt = runpy.run_path(str(HERE / 'check-xdpk-crt.py'))
ROOT, setup, ktcc, builder = (crt[k] for k in ('ROOT', 'setup', 'ktcc', 'builder'))
cells, colors = crt['cells'], crt['COLORS']
XP = '/KOLIBRIOS/DEVELOP/XDPASCAL/'
NATIVE = XP+'NATIVE/'

PROBE = b"""program NativeCRT;
uses CRT;
var K: TKey;
    C: Char;
    Invalid: string;
    Started: Integer;
begin
  if SizeOf(TKey) <> 2 then Halt(1);
  CRT_initialization;
  Started := GetTickCount;
  Delay(100);
  if GetTickCount - Started < 70 then Halt(17);
  SetTitle('Native Pascal CRT');
  Invalid := 'Reject';
  Invalid[3] := #7;
  SetTitle(Invalid);
  ClrScr;
  if TextColor(LightGreen) <> LightGray then Halt(2);
  if TextBackground(Blue) <> LightGreen then Halt(3);
  GotoXY(4, 1);
  Write(#195, #169, 'BCXYZ');
  GotoXY(6, 1);
  Write(#27, '[1K');
  if (WhereX <> 6) or (WhereY <> 1) then Halt(4);
  GotoXY(2, 2);
  Write('discard');
  GotoXY(5, 2);
  Write(#27, '[2K');
  if (WhereX <> 5) or (WhereY <> 2) then Halt(5);
  GotoXY(3, 3);
  Write('ABCDEFG');
  GotoXY(5, 3);
  ClrEOL;
  if (WhereX <> 5) or (WhereY <> 3) then Halt(6);
  if NormVideo <> 26 then Halt(7);
  GotoXY(1, 4);
  WriteLn('Keys ready');
  repeat Delay(10) until KeyPressed;
  if not KeyPressed then Halt(8);
  K := ReadKeyEx;
  if (K.CharCode <> 'q') or (Ord(K.ScanCode) <> 16) then Halt(9);
  if ReadKeyWord <> $1E61 then Halt(10);
  if Ord(ReadKey) <> 0 then Halt(11);
  if not KeyPressed then Halt(12);
  if Ord(ReadKey) <> 59 then Halt(13);
  WriteLn('Buffered read');
  Read(C);
  if (C <> 'b') or not KeyPressed then Halt(14);
  K := ReadKeyEx;
  if (K.CharCode <> 'c') or (Ord(K.ScanCode) <> 0) then Halt(15);
  if ReadKeyWord <> 13 then Halt(16);
  WriteLn('Native CRT OK')
end.
"""


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN')}
    # Keep the Run commands short. The volume contains only the native
    # compiler, System, CRT and the matching startup stub for development.
    manifest['/X.KEX'] = files[NATIVE+'X64.KEX']
    for name in ('SYSTEM.PAS', 'CRT.PAS', 'STARTUP.BIN'):
        manifest['/UNITS/'+name] = files[NATIVE+'UNITS/'+name]
    manifest['/C.PAS'] = files[XP+'PROJECTS2025/CLREOL_CRT.PAS']
    manifest['/G.PAS'] = files[XP+'PROJECTS2025/EXPSINGRAPH_CRT.PAS']
    probe = work / 'probe.pas'
    probe.write_bytes(PROBE)
    manifest['/K.PAS'] = probe
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)

        def screen(label, *checks):
            ui.wait(label, lambda frame: any(all(test(frame, x, y) for test in checks)
                                             for x, y in crt['ORIGINS']))

        def start(stem):
            run(f'term --exec /x.kex /{stem}.pas')
            line('Complete. Code size:')
            line('[Program exited] Status 0')
            ui.key('esc')
            volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
            code = volume.read(f'/{stem.upper()}.KEX')
            stub = volume.read('/UNITS/STARTUP.BIN')
            assert code[:24] == stub[:24] and code[40:2048] == stub[40:]
            run(f'term --exec /{stem}.kex')

        start('c')
        paragraph = (cells(0, 0, 'The function CLREOL clears all characters from the'),
                     cells(1, 0, 'cursor position to the end of the line within the'),
                     cells(2, 0, 'current text window, without moving the cursor.'))
        screen('original ClrEOL prompt', *paragraph,
               cells(3, 0, 'Press any key to continue . . .', rows=14))
        ui.key('z')
        screen('ClrEOL preserves the prefix and previous rows', *paragraph,
               cells(3, 0, 'Press any key'.ljust(74), rows=14))
        ui.key('x')
        line('[Program exited] Status 0')
        ui.key('esc')
        print('PASS native Pascal ClrEOL_CRT, delayed clear, cursor and two key waits')

        start('g')
        line('[Program exited] Status 0', colors[32 % 15], '000000')
        graph = []
        for i in range(18, 33):
            x = i/16
            column = round((32/1.5)*exp(-x)*sin(2*pi*x))+34
            graph.append(cells(i-18, 0, ' '*column+'*', colors[i % 15], '000000'))
        screen('original ExpSinGraph samples and colors', *graph)
        ui.key('esc')
        print('PASS native Pascal ExpSinGraph_CRT, all 15 colors and plotted coordinates')

        start('k')
        screen('title, UTF-8 erase spans and restored attributes',
               lambda frame, x, y: crt['runtime']['caption_at'](frame, 'Native Pascal CRT', x-4, y-30),
               cells(0, 0, '      XYZ', '55ff55', '0000aa'),
               cells(1, 0, ' '*74, '55ff55', '0000aa'),
               cells(2, 2, 'AB'.ljust(72), '55ff55', '0000aa'),
               cells(3, 0, 'Keys ready', 'aaaaaa', '000000'))
        for key in ('q', 'a', 'f1'):
            ui.key(key)
        line('Buffered read', 'aaaaaa', '000000')
        for key in ('b', 'c', 'ret'):
            ui.key(key)
        line('Native CRT OK', 'aaaaaa', '000000')
        line('[Program exited] Status 0', 'aaaaaa', '000000')
        ui.key('esc')
        print('PASS native CRT title, attributes, WhereX/Y, split scan codes and buffered Read')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-native-crt.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
