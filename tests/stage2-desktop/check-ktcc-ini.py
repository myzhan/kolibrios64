#!/usr/bin/env python3
"""Compile and execute a KTCC -lini client against a writable FAT32 volume."""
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
DEFINITION = TCC + 'LIB/INI.DEF'
HEADER = TCC + 'INCLUDE/CLAYER/INI.H'
EXPORTS = {b'ini_enum_sections', b'ini_enum_keys', b'ini_get_str', b'ini_get_int',
           b'ini_get_color', b'ini_set_str', b'ini_set_int', b'ini_set_color',
           b'ini_get_shortcut', b'ini_del_section'}

CLIENT = r'''
#include <clayer/ini.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

#define CHECK(c) do { if (!(c)) { printf("failed line %d\n", __LINE__); return 1; } } while (0)
static const char path[] = "/prefs.ini";
static int sections, keys, bad;
static char large[4096];

static int section_cb(const char *file, const char *section)
{
    if (strcmp(file, path) ||
        strcmp(section, sections ? "obsolete" : "general")) bad = 1;
    return ++sections < 2;
}

static int key_cb(const char *file, const char *section,
                  const char *key, const char *value)
{
    if (strcmp(file, path) || strcmp(section, "general") ||
        ini_get_int(file, section, "n", 0) != -42) bad = 1;
    if (strcmp(key, keys ? "n" : "name") ||
        strcmp(value, keys ? "-42" : "alpha beta")) bad = 1;
    ++keys;
    return 1;
}

int main(void)
{
    char b[16];
    unsigned flags;
    CHECK(!ini_enum_sections(path, section_cb) && sections == 2 && !bad);
    CHECK(!ini_enum_keys(path, "general", key_cb) && keys == 2 && !bad);
    CHECK(ini_enum_keys(path, "unknown", key_cb) == -1 && keys == 2);
    memset(b, '!', sizeof b);
    CHECK(!ini_get_str(path, "general", "name", b, 7, "missing"));
    CHECK(!strcmp(b, "alpha") && b[7] == '!');
    CHECK(!ini_get_str(path, "general", "name", b, 1, 0) && !b[0]);
    CHECK(ini_get_str(path, "general", "absent", b, 4, "default") == -1);
    CHECK(!strcmp(b, "def") && b[4] == 'a');
    CHECK(ini_get_str(path, "general", "n", b, 0, 0) == -1 && b[0] == 'd');
    CHECK(ini_get_int(path, "GENERAL", "n", 91) == 91);
    CHECK(ini_get_color(path, "general", "missing", 0x123456) == 0x123456);
    CHECK(ini_get_shortcut(path, "keys", "symbol", -1, &flags) == 2 && flags == 1);
    CHECK(ini_get_shortcut(path, "keys", "plain", -1, &flags) == 0x1a && flags == 0x10);
    CHECK(ini_get_shortcut(path, "keys", "mixed", -1, &flags) == 0x58 && flags == 0x432);
    CHECK(ini_get_shortcut(path, "keys", "named", -1, 0) == 0x53);
    CHECK(ini_get_shortcut(path, "keys", "extended", -1, 0) == 0x64);
    flags = 1234;
    CHECK(ini_get_shortcut(path, "keys", "invalid", -7, &flags) == -7 && flags == 1234);
    puts("INI reads OK");

    CHECK(!ini_set_str(path, "general", "name", "new suffix", 3));
    CHECK(!ini_set_int(path, "general", "n", INT_MIN));
    CHECK(ini_get_int(path, "general", "n", 0) == INT_MIN);
    CHECK(!ini_set_color(path, "general", "bg", 0x0f23c8));
    CHECK(ini_get_color(path, "general", "bg", 0) == 0x0f23c8);
    CHECK(!ini_del_section(path, "obsolete"));
    CHECK(ini_del_section(path, "obsolete") == 1);
    CHECK(ini_del_section("/absent.ini", "obsolete") == -1);
    CHECK(!ini_set_str("/new.ini", "test", "created", "yes", 3));
    CHECK(ini_set_str(path, "general", "name", "bad\n", 4) == -1);
    memset(large, 'a', sizeof large);
    CHECK(!ini_set_str(path, "long", "k", large, 4091));
    CHECK(ini_set_str(path, "long", "k", large, 4092) == -1);
    CHECK(!ini_get_str(path, "long", "k", large, sizeof large, 0));
    CHECK(strlen(large) == 4091);
    puts("INI edits OK");
    return 0;
}
'''


def check_imports(image):
    magic, header, _, flags, deps, count, end, _ = struct.unpack_from('<8sIIQIIII', image)
    assert (magic, header, flags, deps, count) == (b'K64APP01', 40, 3, 1, len(EXPORTS))

    def text(offset):
        return image[offset:image.index(b'\0', offset, end)]

    assert text(struct.unpack_from('<I', image, header)[0]).upper() == b'/LIB/LIBINI.K64'
    names = set()
    for i in range(count):
        patch, module, name = struct.unpack_from('<III', image, header + 4 + 12*i)
        assert module == 0 and end <= patch <= len(image) - 8
        names.add(text(name))
    assert names == EXPORTS, names


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = {'/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN',
             '/LIB/LIBINI.K64', DEFINITION, TCC + 'LIB/LIBINI.DEF', HEADER}
    paths.update(p for p in files if p.startswith(TCC + 'INCLUDE/'))
    manifest = {p: files[p] for p in paths}
    prefix = b'\xef\xbb\xbf; example\r\n[ general ]\r\n name =  '
    shortcuts = (b'[keys]\r\nsymbol=Shift+?\r\nplain=Ctrl+[\r\n'
                 b'mixed=LShift+RShift+LCtrl+LCtrl+RAlt+f12\r\n'
                 b'named=DelETe\r\nextended=F24\r\ninvalid=F0\r\n')
    config = (prefix + b'alpha beta \t\r\nn=-42\r\n[obsolete]\r\nremove=yes\r\n'
              + shortcuts + b'[long]\r\nk = t\r\n')
    # Only two planes are present, so the kernel keeps the stock desktop
    # layout. A shifted '?' on scan 2 proves LibINI consulted the file.
    keymap = bytearray((ROOT / files['/SETTINGS/KEYMAP.KEY']).read_bytes()[:256])
    keymap[130], keymap[181] = keymap[181], keymap[130]
    assert keymap[130] == ord('?')
    for name, data in (('/T.C', CLIENT.encode()), ('/PREFS.INI', config),
                       ('/SETTINGS/KEYMAP.KEY', keymap)):
        source = work / Path(name).name
        source.write_bytes(data)
        manifest[name] = source
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False,
                                             writable_paths=('/PREFS.INI',))[0])
    with setup['machine'](work / 'vm', bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](work / 'vm', disk)
        run('tcc -Werror -MD -o /t.bin /t.c -lini')
        line('TCC: /t.bin')
        line('[Program exited] Status 0')
        ui.key('esc')
        fs = ktcc['Fat32'](disk.read_bytes(), long_names=True)
        deps = fs.read('/T.D').upper().split()
        assert HEADER.encode() in deps and DEFINITION.encode() in deps, deps
        check_imports(fs.read('/T.BIN'))
        print('PASS KTCC -lini links all ten LibINI imports')
        run('term --exec /t.bin')
        line('INI reads OK')
        line('INI edits OK')
        line('[Program exited] Status 0')
    fs = ktcc['Fat32'](disk.read_bytes(), long_names=True)
    expected = (prefix + b'new \t\r\nn=-2147483648\r\nbg=15,35,200\r\n'
                + shortcuts + b'[long]\r\nk = ' + b'a'*4091 + b'\r\n')
    assert fs.read('/PREFS.INI') == expected
    assert fs.read('/NEW.INI') == b'[test]\r\ncreated=yes\r\n'
    print('PASS LibINI callbacks, bounded strings, KEYMAP.KEY shortcuts and FAT32 edits')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-ini.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
