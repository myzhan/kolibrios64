#!/usr/bin/env python3
"""Build the upstream E80 frontend and Z80 core with guest KTCC and exercise 48K snapshots."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
setup = runpy.run_path(str(HERE/'check-setup.py'))
ktcc = runpy.run_path(str(HERE/'check-ktcc.py'))
runtime = ktcc['session']['runtime']
SDK = '/KOLIBRIOS/DEVELOP/TCC/'
E80 = SDK+'E80/'
TITLE = 'e80 v0.5.1'
RED, GREY = (255, 0, 0), (176, 176, 176)


def fixture(work):
    # The same diagnostic Z80 loop as check-e80.py. Only the emulated CPU
    # writes the bitmap and changes the attribute in response to IN A,(C).
    header = bytearray(27)
    struct.pack_into('<HBB', header, 23, 0xfffc, 1, 6)
    ram = bytearray(49152)
    struct.pack_into('<H', ram, 0xfffc - 0x4000, 0x8000)
    # Write 0xa5 at 0xffff, then read it back via (IX-1) in the same
    # slice. Read the first byte of ROM via (IY+1). The screen dump must
    # preserve both reads after the loop below starts polling the matrix.
    program = bytes.fromhex('f3 3ea5 32ffff dd210000 dd7eff 320140 fd21ffff fd7e01 320240 '
                            '3eff 320040 01fefd ed78 cb47 3e41 280c '
                            '067f ed78 e60a 3e42 2002 3e44 320058 18e4')
    ram[0x4000:0x4000+len(program)] = program
    (work/'keys.sna').write_bytes(header+ram)
    struct.pack_into('<H', header, 23, 0xffff)
    (work/'bad.sna').write_bytes(header+ram)
    return program


def check(work, bin_dir, executable=None):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN',
             '/LIB/MSGBOX.K64', SDK+'BUILD/E80.RSP')
    manifest = {p: f for p, f in files.items() if p in paths or p.startswith((SDK+'INCLUDE/', E80))}
    if executable is not None:
        # A separate batch has already verified the compiler dependencies.
        # Boot a clean guest with its output and no installed E80.
        manifest = {p: f for p, f in manifest.items() if p in ('/PROGRAMS/RUN.BIN', '/LIB/MSGBOX.K64')}
        manifest['/TEST.BIN'] = executable
    else:
        # No preinstalled E80, helper binary or external ROM on the test disk.
        required = set()
        source = ROOT/'user/e80/upstream'
        for file in source.rglob('*'):
            if file.is_file():
                relative = file.relative_to(source)
                prefix = 'ORIGINAL/' if relative.as_posix()=='z80/macros.c' else ''
                path = E80+prefix+str(relative).upper()
                assert Path(manifest[path]).read_bytes()==file.read_bytes(), path
                reference = ROOT.parent/'kolibrios/programs/emulator/e80'/relative
                if reference.is_file():
                    assert reference.read_bytes()==file.read_bytes(), relative
                required.add(path.encode())
        assert len(required)==13
    program = fixture(work)
    manifest.update({'/KEYS.SNA': work/'keys.sna', '/BAD.SNA': work/'bad.sna'})
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work/'vm'
    with setup['machine'](art, bin_dir, disk, memory=256):
        ui, run, line, binary = ktcc['compiler_session'](art, disk, timeout=60)
        def read(path):
            return ktcc['Fat32'](disk.read_bytes(), long_names=True).read(path)

        if executable is None:
            run('tcc @'+SDK.lower()+'build/e80.rsp -MD -o /test.bin')
            line('TCC: /test.bin')
            line('[Program exited] Status 0')
            ui.key('esc')

            deps = set(read('/TEST.D').upper().split())
            required.add((E80+'Z80/MACROS.C').encode())
            assert required<=deps, required-deps
            assert binary().startswith(b'K64APP01')
            print('PASS guest KTCC E80 original frontend, key map, MsgBox, ROM and Z80 decoder tables')

        def caption(frame):
            return runtime['caption_at'](frame,TITLE,250,168)

        def color(label, expected):
            ui.wait(label, lambda f: caption(f) and
                    setup['DESKTOP']['pixels'](f, [(252,205)])==(expected,), timeout=30)

        def confirm(key, action='ret'):
            ui.key(key)
            dialog = lambda f: runtime['caption_at'](f,TITLE,370,351)
            ui.wait('E80 confirmation '+key, dialog)
            ui.key(action)
            ui.wait('returned to E80', lambda f: not dialog(f) and caption(f))

        def close():
            ui.click(769,176)
            ui.wait('closed E80', lambda f: not caption(f))

        run('/test.bin /keys.sna')
        color('48K snapshot entry point', RED)
        for key, rgb in [('a', (0,0,255)), ('comma', (0,255,0))]:
            runtime['monitor'](art, 'sendkey '+key+' 1500')
            color('Z80 matrix press '+key, rgb)
            color('Z80 matrix release '+key, RED)
        print('PASS diagnostic IN A,(C) detects A and Symbol Shift+N, including releases')
        confirm('f12','esc')
        color('cancel reset', RED)
        confirm('f2')
        confirm('f4')
        confirm('f12')
        color('ROM reset', GREY)
        confirm('f3')
        color('reloaded saved state', RED)
        sna, scr = read('/BACKUP.SNA'), read('/SCREEN.SCR')
        assert len(sna)==27+49152 and len(scr)==6912
        assert scr==sna[27:27+6912] and scr[0]==255 and scr[6144]==0x42
        assert scr[1:3]==bytes([0xa5,0xf3]), scr[1:3]
        assert sna[-1]==0xa5
        assert sna[27+0x4000:27+0x4000+len(program)]==program
        sp, = struct.unpack_from('<H',sna,23)
        assert sp==0xfffc and 0x8000<=struct.unpack_from('<H',sna,27+sp-0x4000)[0]<0x8000+len(program)
        close()
        print('PASS MsgBox cancel, F2/F3 49179-byte SNA round trip, F4 SCR and IX/IY wrap and F12 ROM reset')
        run('/test.bin /bad.sna')
        ui.wait('bad stack', lambda f: runtime['caption_at'](f,'e80',370,351))
        ui.key('ret')
        color('invalid SNA falls back to the ROM', GREY)
        close()
        run('/test.bin')
        color('no-argument ROM startup', GREY)
        close()
        print('PASS bad SNA stack rejected, ROM boot without arguments and title close')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-e80.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
