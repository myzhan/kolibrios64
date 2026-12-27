#!/usr/bin/env python3
"""Run MRI librarian scripts and interactive ar -M on a private FAT32 disk."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

shared = runpy.run_path(str(Path(__file__).with_name('check-ar.py')))
ROOT, builder, setup, ktcc = (shared[key] for key in ('ROOT', 'builder', 'setup', 'ktcc'))
inspect, member, MAGIC = (shared[key] for key in ('inspect', 'member', 'MAGIC'))


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/AR.BIN')}
    sdk = Path(files['/KOLIBRIOS/DEVELOP/TCC/LIB/LIBC.A']).read_bytes()
    sdk_members, sdk_index = inspect(sdk)
    named = {name for _, name in sdk_index}
    chosen = [(name, data) for name, data in sdk_members if name in named][:2]
    first, second = (name for name, _ in chosen)
    selected_index = [(symbol, name) for symbol, name in sdk_index if name in (first, second)]
    parts = [('alpha.txt', b'one'), ('beta.txt', b'two'), ('alpha.txt', b'three')]
    source = MAGIC + b''.join(member(name+'/', data) for name, data in parts)
    note = ('very long note name.txt', b'long name\n')
    info = ('info.txt', b'first\n')
    replacement = ('info.txt', b'new\n')
    extra = ('extra.txt', b'append\n')
    script = f'''* Build a library using two independent archive inputs.
cReAtE /bundle.a
ADDMOD "/alt/{note[0]}", +
    /alt/info.txt ; commas and line continuation
ADDLIB /parts.a
ADDLIB /sdk.a ({first}, {second})
LIST
SAVE
VERBOSE
DIRECTORY /bundle.a /members.txt
OPEN /bundle.a
DELETE alpha.txt
REPLACE /doc/info.txt /extra.txt
EXTRACT info.txt
SAVE
DIRECTORY /parts.a (alpha.txt, beta.txt) /selected.txt
CREATE /filtered.a
ADDMOD /alt/info.txt
CLEAR
ADDLIB /parts.a (beta.txt alpha.txt)
SAVE
OPEN /filtered.a
CLEAR
END
SAVE
'''.replace('\n', '\r\n').encode()
    failures = {
        '/E1': (b'open /parts.a\nclear\naddlib /sdk.a (absent.o)\nsave\n', 'ar: no such member'),
        '/E2': (b'create /parts.a\naddmod /bad.o\nsave\n', 'ar: invalid ELF64 object'),
        '/E3': (b'open /parts.a\ndelete alpha.txt\naddlib /sdk.a (foo\nsave\n', 'ar: invalid MRI syntax'),
        '/E4': (b'directory /parts.a /parts.a\n', 'ar: unsafe directory output'),
        '/E5': (b'addmod /extra.txt\nsave\n', 'ar: no open archive'),
        '/E6': (b'create /e6\nsave\n', 'ar: would replace script'),
    }
    inputs = {
        '/LIB.MRI': script,
        '/SDK.A': sdk,
        '/PARTS.A': source,
        '/ALT/'+note[0].upper(): note[1],
        '/ALT/INFO.TXT': info[1],
        '/DOC/INFO.TXT': replacement[1],
        '/EXTRA.TXT': extra[1],
        '/BAD.O': b'\x7fELF\x02',
        '/DROP': b'open /parts.a\nclear\naddmod /extra.txt',
        **{name: data for name, (data, _) in failures.items()},
    }
    for i, (name, data) in enumerate(inputs.items()):
        path = work / f'file-{i}'
        path.write_bytes(data)
        manifest[name] = path
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False,
                                            writable_paths=('/PARTS.A', '/E6'))[0])

    def volume():
        return ktcc['Fat32'](disk.read_bytes(), long_names=True)

    with setup['machine'](work/'vm', bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](work/'vm', disk)
        run('ar -M /lib.mri')
        line('Current open archive is /bundle.a')
        line('[Program exited] Status 0')
        ui.key('esc')
        fs = volume()
        initial = chosen + parts[::-1] + [note, info]
        assert fs.read('/MEMBERS.TXT') == b''.join(name.encode()+b'\n' for name, _ in initial)
        assert fs.read('/SELECTED.TXT') == b'beta.txt\nalpha.txt\nalpha.txt\n'
        assert inspect(fs.read('/BUNDLE.A')) == (chosen + [parts[1], note, replacement, extra], selected_index)
        assert inspect(fs.read('/FILTERED.A')) == ([parts[1], parts[2], parts[0]], [])
        assert fs.read('/INFO.TXT') == replacement[1]
        assert fs.read('/LIB.MRI') == script and fs.read('/SDK.A') == sdk
        print('PASS MRI CREATE, OPEN, ADDMOD, ADDLIB, replacement, deletion, listing, extraction and ELF index')

        # Exercise the ordinary reader against both kinds of MRI output.
        run('ar xN 2 /filtered.a alpha.txt')
        line('[Program exited] Status 0')
        ui.key('esc')
        assert volume().read('/ALPHA.TXT') == parts[0][1]
        run('ar m /bundle.a '+first)
        line('[Program exited] Status 0')
        ui.key('esc')
        moved = [chosen[1], parts[1], note, replacement, extra, chosen[0]]
        reordered = [entry for obj in (second, first) for entry in selected_index if entry[1] == obj]
        assert inspect(volume().read('/BUNDLE.A')) == (moved, reordered)
        print('PASS conventional ar extraction and index rebuild on MRI output')

        run('ar -M')
        line('AR >')
        keys = {' ': 'spc', '/': 'slash', '.': 'dot', '\n': 'ret', '\b': 'backspace'}
        for ch in 'create /tty.a\naddmod /doc/info.txt\nsavx\be\nend\n':
            ui.key(keys.get(ch, ch))
        line('[Program exited] Status 0')
        ui.key('esc')
        assert inspect(volume().read('/TTY.A')) == ([replacement], [])
        print('PASS interactive MRI console input, editing, SAVE and END')

        run('ar -M /drop')
        line('[Program exited] Status 0')
        ui.key('esc')
        assert volume().read('/PARTS.A') == source
        for name, (data, diagnostic) in failures.items():
            run('ar -M '+name.lower())
            line(diagnostic)
            line('[Program exited] Status 1')
            ui.key('esc')
            fs = volume()
            assert fs.read('/PARTS.A') == source and fs.read(name) == data
        print('PASS MRI unsaved changes, syntax errors, missing input, malformed ELF and output protection')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ar-mri.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
