#!/usr/bin/env python3
"""Compile and run the XD Pascal CRT demos against the native terminal."""
import argparse
from math import exp, pi, sin
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
runtime = setup['RUNTIME']
EXAMPLES = '/KOLIBRIOS/DEVELOP/XDPASCAL/PROJECTS2025/'
ORIGINS = ((204, 234), (332, 354), (332, 350))
COLORS = ('ff5555', 'ffff55', '55ff55', '55ffff', '5555ff', 'ff55ff', 'ffffff',
          'aaaaaa', '555555', 'aa00aa', '0000aa', '00aaaa', '00aa00', 'aa5500', 'aa0000')

PROBE = b"""program CRTProbe;
uses CRT;
var K: TKey;
begin
  CRT_initialization;
  SetTitle('Pascal CRT');
  ClrScr;
  if TextColor(LightGreen) <> LightGray then Halt(1);
  if TextBackground(Blue) <> LightGreen then Halt(2);
  GotoXY(4, 1);
  Write(#195#169'BCXYZ');
  GotoXY(6, 1);
  Write(#27'[1K');
  if (WhereX <> 6) or (WhereY <> 1) then Halt(3);
  GotoXY(2, 2);
  Write('discard');
  GotoXY(5, 2);
  Write(#27'[2K');
  if (WhereX <> 5) or (WhereY <> 2) then Halt(4);
  GotoXY(3, 3);
  Write('ABCDEFG');
  GotoXY(5, 3);
  ClrEOL;
  if (WhereX <> 5) or (WhereY <> 3) then Halt(5);
  if NormVideo <> 26 then Halt(6);
  GotoXY(1, 4);
  WriteLn('Keys ready');
  repeat Delay(10) until KeyPressed;
  if not KeyPressed then Halt(7);
  K := ReadKeyEx;
  if (Ord(K.CharCode) <> 113) or (Ord(K.ScanCode) <> 16) then Halt(8);
  if ReadKeyWord <> $1E61 then Halt(9);
  if Ord(ReadKey) <> 0 then Halt(10);
  if not KeyPressed then Halt(11);
  if Ord(ReadKey) <> 59 then Halt(12);
  WriteLn('CRT keys OK')
end.
"""


def cells(row, col, text, fg='e9edf2', bg='10171f', rows=16):
    expected = runtime['glyph_line'](text, bytes.fromhex(fg), bytes.fromhex(bg))
    width = len(text)*24

    def matches(image, x, y):
        start = ((y+row*16)*1024+x+col*8)*3
        return all(image[start+i*3072:start+i*3072+width] == expected[i*width:(i+1)*width]
                   for i in range(rows))
    return matches


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    apps = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/XDPKC.BIN')
    manifest = {p: files[p] for p in apps}
    manifest['/C.PAS'] = files[EXAMPLES + 'CLREOL_CRT.PAS']
    manifest['/G.PAS'] = files[EXAMPLES + 'EXPSINGRAPH_CRT.PAS']
    probe = work / 'keys.pas'
    probe.write_bytes(PROBE)
    manifest['/K.PAS'] = probe
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])

    with setup['machine'](work / 'vm', bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](work / 'vm', disk)

        def screen(label, *checks):
            ui.wait(label, lambda frame: any(all(test(frame, x, y) for test in checks)
                                              for x, y in ORIGINS))

        def start(stem):
            run(f'xdpkc /{stem}.pas')
            line(f'XDPK: /{stem}.kex')
            line('[Program exited] Status 0')
            ui.key('esc')
            run(f'term --exec /{stem}.kex')

        start('c')
        paragraph = (cells(0, 0, 'The function CLREOL clears all characters from the'),
                     cells(1, 0, 'cursor position to the end of the line within the'),
                     cells(2, 0, 'current text window, without moving the cursor.'))
        # Ignore the two-pixel cursor underline while the sample waits in ReadKey.
        screen('original ClrEOL prompt', *paragraph,
               cells(3, 0, 'Press any key to continue . . .', rows=14))
        ui.key('z')
        screen('ClrEOL keeps prefix and earlier lines', *paragraph,
               cells(3, 0, 'Press any key'.ljust(74), rows=14))
        ui.key('x')
        line('[Program exited] Status 0')
        ui.key('esc')
        print('PASS original ClrEOL, cursor movement, line clearing and two independent key waits')

        start('g')
        line('[Program exited] Status 0', COLORS[32 % 15], '000000')
        # The last 15 samples remain visible above a blank line and the exit status.
        graph = []
        for i in range(18, 33):
            x = i / 16
            column = round((32 / 1.5) * exp(-x) * sin(2*pi*x)) + 34
            graph.append(cells(i-18, 0, ' '*column+'*', COLORS[i % 15], '000000'))
        screen('ExpSinGraph coordinates and all 15 colors', *graph)
        ui.key('esc')
        print('PASS original ExpSinGraph, exponential and sine coordinates in all 15 colors')

        start('k')
        screen('title, colored UTF-8 erase spans and normal video',
               lambda frame, x, y: runtime['caption_at'](frame, 'Pascal CRT', x-4, y-30),
               cells(0, 0, '      XYZ', '55ff55', '0000aa'),
               cells(1, 0, ' '*74, '55ff55', '0000aa'),
               cells(2, 2, 'AB'.ljust(72), '55ff55', '0000aa'),
               cells(3, 0, 'Keys ready', 'aaaaaa', '000000'))
        for key in ('q', 'a', 'f1'):
            ui.key(key)
        line('CRT keys OK', 'aaaaaa', '000000')
        line('[Program exited] Status 0', 'aaaaaa', '000000')
        ui.key('esc')
        print('PASS CRT title, attributes, WhereX/Y, CSI K/1K/2K, KeyPressed and all key formats')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-pcrt.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
