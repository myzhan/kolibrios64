#!/usr/bin/env python3
"""Link and run KTCC clayer archive and native module clients in one SMP guest."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
TCC = '/KOLIBRIOS/DEVELOP/TCC/'
LIB = TCC + 'LIB/'
MODULES = {
    '/LIB/PROC_LIB.K64': 'OpenDialog_set_file_ext',
    '/LIB/LIBINI.K64': 'ini_get_int',
    '/LIB/RASTERWORKS.K64': 'cntUTF-8',
    '/LIB/MSGBOX.K64': 'mb_reinit',
}
DEFS = ('DIALOG.DEF', 'LIBINI.DEF', 'RASTERWORKS.DEF', 'MSGBOX.DEF')
ARCHIVES = (
    ('b', 'box', 'box_lib', 'KTCC BoxLib archive OK'),
    ('i', 'img', 'img', 'Libimg archive OK'),
)

# Use the native declarations directly. Including the inline clayer wrappers
# would resolve these functions at run time and bypass the linker's .def path.
CLIENT = r'''
#include <stdio.h>
#include <string.h>
#include <clayer/proc_lib.h>

extern int ini_get_int(const char *, const char *, const char *, int);
extern unsigned cntUTF_8(const char *, int);
extern int mb_reinit(unsigned char *, unsigned);

static int (*volatile set_extension)(open_dialog *, const char *) = OpenDialog_set_file_ext;
static open_dialog dialog;

int main(void)
{
    strcpy(dialog.filename_area, "test.photo.jpg");
    if (!set_extension(&dialog, ".png") || strcmp(dialog.filename_area, "test.photo.png"))
        return 1;
    if (set_extension(&dialog, "/bad") || strcmp(dialog.filename_area, "test.photo.png"))
        return 2;
    if (ini_get_int("/x.ini", "clayer", "width", -1) != 256 ||
        ini_get_int("/x.ini", "clayer", "missing", -7) != -7)
        return 3;
    const char text[] = "A\xe4\xb8\xad\xf0\x9f\x8d\x8b";
    if (cntUTF_8(text, -1) != 3 || cntUTF_8(text, 5) != 2)
        return 4;
    /* A valid record cannot replace a dialog without a live worker. */
    unsigned char record[] = "\0\0Caption\0Text\0OK\0";
    if (mb_reinit(record, sizeof(record)) != -1) return 5;
    puts("KTCC clayer imports OK");
    return 0;
}
'''


def check_modules(image):
    magic, header, entry, flags, deps, count, end, reserved = struct.unpack_from(
        '<8sIIQIIII', image)
    assert (magic, header, flags, reserved) == (b'K64APP01', 40, 3, 0)
    assert deps == count == len(MODULES), (deps, count)
    records = header + deps * 4
    strings = records + count * 12
    assert strings < end <= min(entry, 4096)

    def string(rva):
        assert strings <= rva < end
        return image[rva:image.index(b'\0', rva, end)].decode('ascii')

    paths = [string(p).upper() for p in struct.unpack_from(f'<{deps}I', image, header)]
    actual = {}
    for i in range(count):
        patch, index, symbol = struct.unpack_from('<III', image, records + i * 12)
        assert index < deps and patch % 8 == 0 and end <= patch <= len(image) - 8
        assert image[patch:patch + 8] == bytes(8)
        actual[paths[index]] = string(symbol)
    assert actual == MODULES, actual


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = {'/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN',
             '/LIB/BOXLIB.K64', '/LIB/CNV_PNG.K64', *MODULES}
    paths.update(LIB + name for name in DEFS)
    paths.update(LIB + f'LIB{name.upper()}.A' for _, _, name, _ in ARCHIVES)
    runtime = ('LIBCONSOLE.A', 'LIBM.A', 'LIBC.A')
    paths.update(LIB + name for name in runtime)
    manifest = {p: files[p] for p in paths}
    manifest.update((p, f) for p, f in files.items() if p.startswith(TCC + 'INCLUDE/'))
    manifest['/LOGO.PNG'] = files[TCC + 'SAMPLES/CLAYER/LOGO.PNG']
    for stem, source, _, _ in ARCHIVES:
        manifest[f'/{stem.upper()}.C'] = HERE / f'ktcc-{source}-archive.c'
    (work / 'd.c').write_text(CLIENT)
    (work / 'x.ini').write_bytes(b'[clayer]\r\nwidth=256\r\n')
    manifest['/D.C'] = work / 'd.c'
    manifest['/X.INI'] = work / 'x.ini'
    manifest['/T.C'] = HERE / 'ktcc-console-archive.c'
    manifest['/CRT.O'] = files[LIB+'CRT0.O']
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    with setup['machine'](work / 'vm', bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](work / 'vm', disk)

        def execute(command, expected, status=0):
            run(command)
            if expected:
                line(expected)
            line(f'[Program exited] Status {status}')
            ui.key('esc')

        def dependencies(stem, libraries):
            volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
            rule = volume.read(f'/{stem}.D'.upper()).upper().split()
            assert rule[0] == f'/{stem}.BIN:'.upper().encode(), rule
            for library in libraries:
                assert (LIB + library).encode() in rule, (library, rule)
            return volume

        for stem, _, name, output in ARCHIVES:
            # Without the archive, the exact same C client must fail to link.
            # This catches accidental fallback to header-only implementations.
            command = f'tcc -Werror -MD -o /{stem}.bin /{stem}.c'
            execute(command, None, 1)
            execute(command + ' -l' + name, f'TCC: /{stem}.bin')
            dependencies(stem, [f'LIB{name.upper()}.A'])
            execute(f'term --exec /{stem}.bin', output)
            print(f'PASS guest KTCC -l{name} archive linkage and execution')

        execute('tcc -Werror -MD -o /d.bin /d.c -ldialog -lini -lrasterworks -lmsgbox',
                'TCC: /d.bin')
        volume = dependencies('d', DEFS)
        check_modules(volume.read('/D.BIN'))
        execute('term --exec /d.bin', 'KTCC clayer imports OK')
        print('PASS guest KTCC dialog, INI, RasterWorks and MsgBox native imports')

        sdk = runpy.run_path(str(HERE/'check-ktcc-sdk-exports.py'))
        for library, options, inputs in (
                ('console', '/t.c -lconsole -lm -lc', runtime),
                ('libc', '-nostdlib -DLIBC_ONLY /crt.o /t.c -lc', ('LIBC.A',))):
            # libc.def includes con_init_opt where console.def has con_get_input.
            execute('tcc -Werror -MD -o /t.bin '+options, 'TCC: /t.bin')
            dependencies('t', inputs)
            run('term --exec /t.bin')
            line('KTCC archives 5 ready')
            ui.key('q')
            line('KTCC cursor OK')
            line('KTCC poll OK')
            ui.key('a')
            if library=='console':
                ui.key('left')
            for key in ('o', 'k', 'ret'):
                ui.key(key)
            line('[Program exited] Status 0')
            fs = ktcc['Fat32'](disk.read_bytes(), long_names=True)
            called = set(fs.read('/CONSOLE.LOG').decode().splitlines())
            expected = {name for name in sdk['names'](sdk['ORIGINAL']/(library+'.def'))
                        if name.startswith('con_')}
            assert len(expected)==20 and expected==called, (expected-called, called-expected)
            print('PASS', library, len(called), 'console exports called from the linked archive')
            ui.key('esc')
    print('PASS guest KTCC console, math, CRT archives and non-consuming key poll')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-clibs.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
