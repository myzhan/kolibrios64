#!/usr/bin/env python3
"""Round-trip real T_Edit syntax tables and edit one in the guest."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
SETUP = runpy.run_path(str(HERE/'check-setup.py'))
ROOT = SETUP['ROOT']
APP = ROOT/'user/te_syntax'
INFO = '/KOLIBRIOS/UTILS/TEDIT/INFO/'
INI = '/KOLIBRIOS/UTILS/TEDIT/T_EDIT.INI'
MODEL = runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))


def host(work):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    exe = work/'probe'
    subprocess.run([os.environ.get('CLANG', 'clang'), '-O2', APP/'probe.c', '-o', exe], check=True)
    src, out = work/'roundtrip.asm', work/'roundtrip.syn'
    tables = sorted((ROOT/'user/t_edit/info').glob('*.syn'))
    assert len(tables) >= 9
    for table in tables:
        data = table.read_bytes()
        src.write_bytes(subprocess.check_output([exe], input=data))
        subprocess.run([assembler, "-iInclude 'fasm2.inc'", src, out],
                       env=dict(os.environ, INCLUDE=str(fork/'include')),
                       stdout=subprocess.DEVNULL, check=True)
        assert out.read_bytes() == data, table
    ini = (ROOT/'user/t_edit/info/ini.syn').read_bytes()
    # Invalid counts, color indexes, and dangling or unterminated F1 text.
    first = 32+4*struct.unpack_from('<I', ini)[0]
    for offset, value in ((0,0), (4,0xffffffff), (first+44,0xff000000), (first+40,1)):
        bad = bytearray(ini)
        struct.pack_into('<I', bad, offset, value)
        for sample in (bad, bad+b'no terminator'):
            result = subprocess.run([exe], input=sample, stdout=subprocess.PIPE)
            assert result.returncode == 1 and not result.stdout, offset
    # T_EDIT.INI in the deployed tree can have no last newline. Inserting
    # a pair keeps its convention, including a lone CR in older files.
    for nl in (b'\n',b'\r',b'\r\n'):
        for final in (b'',nl):
            before = nl.join([b'[Window]',b't=20',b'[Options]',b'syntax_0=ini.syn',b'ext_0=INI'])
            wanted = before+nl+b'syntax_1=CUSTOM.SYN'+nl+b'ext_1=cfg'+final
            assert subprocess.check_output([exe,'cfg'], input=before+final) == wanted
    for bad in (b'[Options]\next_0=cfg',b'[Options]\next_0=cfg\next_0=asm',
                b'[Options]\n[OPTIONS]\n',b'[Options]\n'+b';'*4085):
        result = subprocess.run([exe,'cfg'],input=bad,stdout=subprocess.PIPE)
        assert result.returncode == 1 and not result.stdout
    print('PASS TE_Syntax INI slots, size, CR, LF, CRLF and final newline preservation')
    print(f'PASS TE_Syntax host round-trip of {len(tables)} tables and malformed input checks')


def guest(work, bin_dir):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest = {p: v for p,v in files.items()
                if p.startswith((INFO, '/FASM/')) or p in
                (INI, '/PROGRAMS/T_EDIT.BIN','/PROGRAMS/CEDIT.BIN','/PROGRAMS/RUN.BIN',
                 '/PROGRAMS/FASM.BIN','/PROGRAMS/TE_SYNTAX.BIN','/FASM')}
    ini = Path(manifest[INFO+'INI.SYN']).read_bytes()
    pack = runpy.run_path(str(HERE/'check-kpck-exec.py'))['pack']
    for name, data in [('BAD.SYN',ini[:39]),('PACKED.SYN',pack(ini))]:
        path = work/name
        path.write_bytes(data)
        manifest[INFO+name] = path
    # Include a partially occupied slot and a following section. Both must
    # survive exact-byte comparisons after adding and changing mappings.
    original = Path(manifest[INI]).read_bytes().replace(b'\r\n',b'\n').rstrip(b'\n')
    original = original.replace(b'syntax_1=cpp_dar.syn',b'  Syntax_1 = cpp_dar.syn  ')
    original = b'\xef\xbb\xbf'+original.replace(b'\n',b'\r\n')
    tail = b'[Extras]\r\n; leave this alone\r\nkeep=123'
    original += b'\r\next_9=reserved\r\n# custom notes\r\n' + tail
    config = work/'T_EDIT.INI'
    config.write_bytes(original)
    manifest[INI] = config
    sample = work/'sample.cfg'
    sample.write_bytes(b' [Options]\r\n')
    manifest['/SAMPLE.CFG'] = sample
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, data_reserve_bytes=2<<20)[0])
    def read(path):
        return MODEL['Fat32'](disk.read_bytes(),long_names=True).read(path)
    with SETUP['machine'](work/'editor',bin_dir,disk) as ui:
        def status(label):
            ui.wait(label,lambda frame: SETUP['MATCH'](frame,20,465,label,
                     bytes.fromhex('121212'),bytes.fromhex('d4d4d4')))
        def keys(*seq):
            for key in seq:
                ui.key(key)
        SETUP['AC97SND']['run_command'](ui,'/programs/te_syntax.bin')
        ui.move(900,550)
        status('Select a SYN file')
        keys('b','f6')
        status('Cannot map an invalid SYN file')
        ui.key('ret')
        status('Cannot load this SYN file')
        ui.key('p')
        ui.click(50,277)
        ui.move(900,550)
        status('Source ready')
        keys('down','down','end','backspace','1','ctrl-z')
        status('Undo')
        ui.key('ctrl-y')
        status('Redo')
        ui.key('f4')
        status('Discard edits and load?')
        keys('esc','f2')
        status('ASM saved')
        source = read(INFO+'CUSTOM.ASM')
        assert b'color_cursor dd 0xf1fcd1\n' in source, source[:512]
        assert b"wo <'true'>,0,3,0,5" in source
        ui.key('f9')
        status('Replace existing output?')
        ui.key('ret')
        def built(_):
            try:
                return read(INFO+'CUSTOM.SYN')
            except MODEL['Fat32Error']:
                return None
        result = ui.wait('guest FASM created CUSTOM.SYN',built,timeout=60)
        changed = bytearray(ini)
        changed[8] = 0xd1
        assert result == changed, result[:64]
        ui.key('esc')
        status('ASM saved. See FASM')
        keys('f5','c','c','c','c','ret')
        status('Source ready')
        # Edit the output field independently and save the reloaded table.
        ui.click(358,76)
        keys('ctrl-a','slash','t','e','dot','a','s','m','ret','f2')
        status('ASM saved')
        assert read('/te.asm') == source
        assert read(INFO+'INI.SYN') == ini
        assert read(INI) == original
        # Click Map selected, then cancel the reviewed changes.
        ui.click(68,436)
        ui.move(900,550)
        status('Enter extension')
        keys('c','f','g','ret')
        status('Confirm mapping')
        ui.click(530,329)
        ui.move(900,550)
        status('Mapping canceled')
        assert read(INI) == original
        # Add the generated table in slot 8. Slot 9 is reserved.
        keys('f6','c','f','g','ret','ret')
        status('Mapping saved')
        mapped = original.replace(tail,b'syntax_8=CUSTOM.SYN\r\next_8=cfg\r\n'+tail)
        assert read(INI) == mapped, read(INI)
        keys('f6','t','x','t','ret')
        status('No free slots')
        keys('esc','f6','c','f','g','ret')
        status('This mapping already exists')
        keys('esc','f6','i','n','i','ret')
        status('Extension occurs in multiple slots')
        keys('esc','f6','c','p','p','ret')
        status('Confirm mapping')
        assert read(INI) == mapped
        ui.key('ret')
        status('Mapping saved')
        assert read(INI) == mapped.replace(b'cpp_dar.syn',b'CUSTOM.SYN',1)
        ui.key('esc')
        te = runpy.run_path(str(HERE/'check-t-edit.py'))
        te['launch'](ui,'t_edit /sample.cfg')
        te['glyphs'](ui,1,'[Options]','00ff00','1c1c1c')
        ui.key('esc')
    print('PASS TE_Syntax file list, KPCK, editing, confirmation, guest FASM, reload and T_Edit associations')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--host-only', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-te-syntax.',dir='/tmp') as tmp:
        work = Path(tmp)
        host(work)
        if not args.host_only:
            guest(work, args.bin_dir.resolve())
