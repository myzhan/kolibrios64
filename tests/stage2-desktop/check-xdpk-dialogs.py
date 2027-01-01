#!/usr/bin/env python3
"""Compile original XD Pascal file and color dialogs and verify their results."""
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

SAVE_PROBE = b"""program SaveProbe;
uses OpenDlg, ColorDlg;
var D: TOpenDialog;
    C: TColorDialog;
begin
  OpenDlg_initialization;
  ColorDlg_initialization;
  C.Init();
  C.Color := $123456;
  C.ColorType := 1;
  C.Start();
  if (C.Status <> CDS_ALTER) or (C.Color <> $123456) then Halt(1);
  D.Init();
  D.DirDefaultPath := '/test';
  D.SetFilter('txt,png');
  if D.FilterArea^.Size <> 12 then Halt(2);
  if (D.FilterArea^.Text[3] <> #0) or (D.FilterArea^.Text[7] <> #0) then Halt(3);
  D.SetFilter('txt,,asm');
  D.Start();
  if D.Status <> ODS_ALTER then Halt(4);
  D.SetFilter(nil);
  D.Mode := ODM_SAVE;
  PString(D.FileNameArea)^ := 'draft.txt';
  D.Start();
  if D.Status <> ODS_OK then Halt(5);
  if PString(D.OpenFilePath)^ <> '/test/draft.txt' then Halt(6);
  if PString(D.FileNameArea)^ <> 'draft.txt' then Halt(7);
  D.Mode := ODM_OPEN;
  D.Start();
  if D.Status <> ODS_CANCEL then Halt(8);
  if PString(D.OpenFilePath)^ <> '/test/draft.txt' then Halt(9);
  WriteLn('Native Save As OK');
end.
"""


def check(work, bin_dir, native=False):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    required = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/XDPKC.BIN',
                '/SYS/File Managers/OPENDIAL', '/SYS/COLRDIAL', '/LIB/PROC_LIB.K64', '/LIB/SORT.K64')
    manifest = {p: f for p, f in files.items() if p in required}
    if native:
        manifest.pop('/PROGRAMS/XDPKC.BIN', None)
        manifest['/X.KEX'] = files[NATIVE+'X64.KEX']
        for unit in ('STARTUP.BIN', 'SYSTEM.PAS', 'KOLIBRIOS.PAS', 'LIBS.PAS',
                     'PROCLIB.PAS', 'OPENDLG.PAS', 'COLORDLG.PAS'):
            manifest['/UNITS/'+unit] = files[NATIVE+'UNITS/'+unit]
        probe = work / 'save.pas'
        probe.write_bytes(SAVE_PROBE)
        manifest['/S.PAS'] = probe
        manifest['/TEST/OTHER.BIN'] = probe
    manifest['/F.PAS'] = files[EXAMPLES+'SELECT_FILE_IN_OPENDIALOG.PAS']
    manifest['/C.PAS'] = files[EXAMPLES+'SELECT_COLOR_IN_COLORDIALOG.PAS']
    # The last file sorts after Z.TXT but must be excluded by SetFilter.
    manifest['/SYS/Z.TXT'] = manifest['/SYS/ZZ.BIN'] = manifest['/F.PAS']
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    with setup['machine'](work / 'vm', bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](work / 'vm', disk)

        def launch(name, console=False):
            if native:
                run('term --exec /x.kex /'+name+'.pas')
                line('Complete. Code size:')
            else:
                run('xdpkc /'+name+'.pas')
            line('[Program exited] Status 0')
            ui.key('esc')
            volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
            src = '/'+name.upper()+'.PAS'
            assert volume.read(src) == (ROOT / manifest[src]).read_bytes()
            if native:
                stub = volume.read('/UNITS/STARTUP.BIN')
                program = volume.read('/'+name.upper()+'.KEX')
                assert program[:24] == stub[:24] and program[40:2048] == stub[40:]
            run(('term --exec ' if console else '')+'/'+name+'.kex')

        def picker(title):
            ui.wait(title, lambda f: any(setup['RUNTIME']['caption_at'](f, title, x, y)
                                         for x, y in ((200, 204), (328, 324), (328, 320))))

        def result(label):
            ui.wait(label, lambda f: setup['MATCH'](f, 399, 422, label,
                                                    bytes.fromhex('1f7f1f'), b'\xff'*3))

        launch('f')
        result('Yet not selected.')
        ui.key('ret')
        picker('Open file')
        ui.key('end')
        ui.key('ret')
        result('File = "/sys/Z.TXT"')
        ui.key('spc')
        picker('Choose folder')
        ui.key('f4')
        result('Dir = "/sys"')
        ui.key('ret')
        picker('Open file')
        ui.key('esc')
        result('Dir = "/sys"')
        ui.click(628, 300)
        print('PASS original OpenDlg extension filter, file, directory and cancellation')

        def is_palette(f):
            return setup['DESKTOP']['pixels'](f, [(215, 204)]) == ((255, 0, 0),)

        def color(value):
            def matches(f):
                ink = bytes.fromhex(value)
                return sum(f[at:at+3] == ink for y in range(355, 387)
                           for at in range(3*(1024*y+214), 3*(1024*y+680), 3)) > 500
            ui.wait('text color '+value, matches)

        def palette():
            ui.key('a')
            ui.wait('ColorDialog', is_palette)

        launch('c')
        color('707070')
        palette()
        ui.key('tab')
        for key in '12abff':
            ui.key(key)
        ui.key('ret')
        color('12abff')
        palette()
        ui.key('esc')
        color('12abff')
        ui.click(800, 268)
        print('PASS original ColorDlg redraw, accepted RGB value and cancelled selection')

        if native:
            launch('s', console=True)
            picker('Save file')
            ui.key('ret')
            picker('Open file')
            ui.key('esc')
            line('Native Save As OK')
            line('[Program exited] Status 0')
            ui.key('esc')
            volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
            assert [e.name.upper() for e in volume.readdir('/TEST')] == ['OTHER.BIN']
            print('PASS native dialog validation, filter layout, save draft and record reuse')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--native', action='store_true', help='use the Pascal x86-64 backend')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-xpdialogs.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.native)
