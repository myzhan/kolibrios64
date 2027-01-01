#!/usr/bin/env python3
"""Link all original dialog and MsgBox imports with typed C declarations in KTCC."""
import argparse
from collections import Counter
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
sdk = runpy.run_path(str(HERE/'check-ktcc-sdk-exports.py'))
ROOT, LIB = sdk['ROOT'], sdk['SDK']+'LIB/'
setup, ktcc, builder = (sdk['suite'][k] for k in ('setup', 'ktcc', 'builder'))
MODULES = {'dialog': '/LIB/PROC_LIB.K64', 'msgbox': '/LIB/MSGBOX.K64'}
VERSIONS = {'Version_OpenDialog', 'Version_ColorDialog'}


def imports(image, expected):
    magic, header, entry, flags, modules, count, end, reserved = struct.unpack_from('<8sIIQIIII', image)
    assert (magic, header, flags, reserved) == (b'K64APP01', 40, 3, 0)
    assert modules == 2 and count == 11
    records = header + 4*modules
    strings = records + 12*count
    assert strings < end <= min(4096, entry)

    def name(rva):
        assert strings <= rva < end
        return image[rva:image.index(b'\0', rva, end)].decode('ascii')

    paths = [name(p).upper() for p in struct.unpack_from('<2I', image, header)]
    assert set(paths) == expected.keys(), paths
    patches = set()
    actual = {path: set() for path in paths}
    for i in range(count):
        patch, module, ref = struct.unpack_from('<III', image, records + 12*i)
        assert module < modules and end <= patch <= len(image)-8 and not patch % 8
        assert patch not in patches and image[patch:patch+8] == bytes(8)
        patches.add(patch)
        actual[paths[module]].add(name(ref))
    assert actual == expected, actual


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN',
             '/SYS/File Managers/OPENDIAL', '/SYS/COLRDIAL', '/LIB/SORT.K64')
    manifest = {p: files[p] for p in paths}
    manifest.update((p, f) for p, f in files.items() if p.startswith(sdk['SDK']+'INCLUDE/'))
    manifest['/D.C'] = HERE/'ktcc-dialog-imports.c'
    manifest['/TEST/Example File.txt'] = manifest['/TEST/A.BIN'] = manifest['/D.C']
    expected = {}
    for library, module in MODULES.items():
        original = sdk['ORIGINAL']/(library+'.def')
        symbols = set(sdk['names'](original))  # OpenDialog_start appears twice upstream.
        installed = LIB+library.upper()+'.DEF'
        assert len(symbols) == (8 if library == 'dialog' else 3)
        assert symbols <= set(sdk['names'](Path(files[installed])))
        manifest[installed] = files[installed]
        manifest['/'+library.upper()+'.DEF'] = original
        manifest[module] = files[module]
        expected[module] = symbols
    assert VERSIONS <= expected[MODULES['dialog']]
    # Test both lookup paths, including the upstream .obj names. Omitting
    # either library must leave the same C source with unresolved imports.
    for short, options in [('a', '-lmsgbox'), ('b', '-ldialog'),
                           ('c', '/dialog.def /msgbox.def'), ('x', '-ldialog -lmsgbox')]:
        response = work/(short+'.rsp')
        response.write_text('\n'.join(('-Werror', '-MD', '-o', '/'+short+'.bin',
                                       '/d.c', *options.split()))+'\n')
        manifest['/'+short.upper()+'.RSP'] = response
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    with setup['machine'](work/'vm', bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](work/'vm', disk)
        for stem in 'abcx':
            run('tcc @/'+stem+'.rsp')
            success = stem in 'cx'
            line('TCC: /'+stem+'.bin' if success else 'tcc: error: undefined symbol')
            line('[Program exited] Status '+('0' if success else '1'))
            ui.key('esc')
        fs = ktcc['Fat32'](disk.read_bytes(), long_names=True)
        assert not {'A.BIN', 'B.BIN'} & {e.name.upper() for e in fs.root()}
        for stem in ('C', 'X'):
            imports(fs.read('/'+stem+'.BIN'), expected)
            deps = fs.read('/'+stem+'.D').upper().split()
            prefix = '/' if stem == 'C' else LIB
            for library in MODULES:
                assert (prefix+library.upper()+'.DEF').encode() in deps, deps
        print('PASS KTCC rejects each missing library and links all 11 original and installed exports')

        caption = setup['RUNTIME']['caption_at']

        def picker(title):
            ui.wait(title, lambda f: any(caption(f, title, x, y)
                                         for x, y in ((200, 204), (328, 324), (328, 320))))

        def color():
            ui.wait('ColorDialog', lambda f:
                    setup['DESKTOP']['pixels'](f, [(215, 204)]) == ((255, 0, 0),))

        # WINDOW_ATTACH is unavailable to console-attached workers.
        # Run as a GUI application and collect results from the test disk.
        run('/x.bin')
        picker('Open file')
        ui.key('kp_enter')
        color()
        ui.key('tab')
        for key in '12abff':
            ui.key(key)
        ui.key('ret')
        picker('Save file')
        ui.key('ret')
        color()
        ui.key('esc')
        picker('Choose folder')
        ui.key('f4')
        picker('Open file')
        ui.key('esc')
        ui.wait('replacement and sparse callbacks', lambda f: caption(f, 'Replacement', 370, 346))
        ui.key('right')
        ui.key('ret')
        ui.wait('reopen without callbacks', lambda f: caption(f, 'Second pick', 370, 346))
        ui.key('ret')
        ui.wait('close without selection', lambda f: caption(f, 'Original', 370, 351))
        ui.key('esc')

        def completed(_):
            volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
            names = {e.name.upper() for e in volume.root()}
            assert 'FAILED.LOG' not in names, volume.read('/FAILED.LOG')
            return 'CALLS.LOG' in names

        ui.wait('MsgBox results and callback counts', completed)

    fs = ktcc['Fat32'](disk.read_bytes(), long_names=True)
    assert {e.name.upper() for e in fs.readdir('/TEST')} == {'EXAMPLE FILE.TXT', 'A.BIN'}
    events = Counter(fs.read('/CALLS.LOG').decode('ascii').splitlines())
    required = {('DATA ' if s in VERSIONS else 'CALL ')+s
                for symbols in expected.values() for s in symbols}
    assert events.keys() == required, (events, required)
    assert events['CALL OpenDialog_start'] == 6 and events['CALL ColorDialog_start'] == 3
    assert events['CALL mb_create'] == 6 and events['CALL mb_reinit'] == 3
    print('PASS guest KTCC dialog 6 functions and 2 DWORDs, MsgBox 3 functions,',
          sum(events.values()), 'checked calls and data reads')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-kdialogs.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
