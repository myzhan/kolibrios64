#!/usr/bin/env python3
"""Link every distinct original KTCC libc.def export inside KolibriOS64."""
import argparse
import os
from pathlib import Path
import runpy
import tempfile
from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
TCC = '/KOLIBRIOS/DEVELOP/TCC/'

EXPORTS = """
clearerr debug_printf fclose feof ferror fflush fgetc fgetpos fgets fopen fprintf vfprintf
fputc fputs fread freopen fscanf fseek fsetpos ftell fwrite getchar gets perror printf puts
remove rename rewind scanf setbuf setvbuf snprintf sprintf sscanf tmpfile tmpnam vfscanf
vprintf vsprintf vsnprintf vsscanf ungetc abs atoi atol atoll atof calloc atexit exit _exit
abort free itoa labs llabs malloc realloc strtol srand rand qsort strtof strtod strtold
__assert_fail memccpy memchr memcmp memcpy strncat strchr strcat strcmp strcoll strcpy
strcspn strdup strerror strlen strncmp strncpy strrchr strrev strspn strstr strtok strxfrm
__errno closedir opendir readdir rewinddir seekdir telldir getcwd mkdir rmdir setcwd socket
close bind listen connect accept send recv setsockopt socketpair acosh asinh atanh frexp
hypot ldexp cosh sinh tanh acos asin atan atan2 ceil cos sin tan sqrt exp fabs floor fmod
log log2 log10 round modf modfl pow pow2 pow10 longjmp setjmp __is tolower toupper
con_set_title con_init con_init_opt con_write_asciiz con_write_string con_printf con_exit
con_get_flags con_set_flags con_kbhit con_getch con_getch2 con_gets con_gets2
con_get_font_height con_get_cursor_height con_set_cursor_height con_cls con_get_cursor_pos
con_set_cursor_pos clock mktime time localtime asctime strftime difftime basename dirname
""".split()

CLIENT = r'''
#include <errno.h>
#include <stdio.h>
#include <string.h>
extern int resolve_all(void);
extern char *basename(char *), *dirname(char *);
#define CHECK(x) do { if (!(x)) { printf("libc failed line %d\n", __LINE__); return 1; } } while (0)
int main(void) {
    char a[]="?????", b[]="/home/file///", c[]="/home//file/";
    CHECK(resolve_all());
    CHECK(&errno == &__errno);
    __errno=17;
    CHECK(errno==17);
    CHECK(memccpy(a, "ABC", 'B', 3)==a+2 && !strcmp(a,"AB???"));
    CHECK(!memccpy(a, "XYZ", 0, 3) && !strcmp(a,"XYZ??"));
    CHECK(strcoll("A","a")<0 && strcoll("a","a")==0);
    CHECK(strxfrm(NULL,"abcd",0)==4 && strxfrm(a,"abcd",3)==4);
    CHECK(!strcmp(a,"ab") && a[3]=='?');
    CHECK(strxfrm(a,"abcd",5)==4 && !strcmp(a,"abcd"));
    CHECK(strrev(a)==a && !strcmp(a,"dcba") && strrev(a+4)==a+4);
    CHECK(!strcmp(basename(b),"file") && !strcmp(dirname(c),"/home"));
    puts("KTCC libc 175 symbols and C runtime OK");
    return 0;
}
'''


def check(work, bin_dir):
    # Take addresses in a separate unit to exercise external relocations,
    # including functions also provided as inline definitions by headers.
    assert len(set(EXPORTS)) == len(EXPORTS) == 175
    reference = Path(os.environ.get('K64_KTCC_REFERENCE', ROOT.parent/'kolibrios/programs/develop/ktcc'))
    original = reference / 'bin/lib/libc.def'
    if original.is_file():
        lines = original.read_text().split('EXPORTS', 1)[1].splitlines()
        upstream = {line.split(';', 1)[0].strip() for line in lines}
        assert set(EXPORTS) == upstream - {''}
    names = ''.join('extern char ' + name + '[];\n' for name in EXPORTS)
    names += 'void *refs[]={' + ','.join(EXPORTS) + '};\n'
    names += 'int resolve_all(void){for(int i=0;i<175;i++) if(!refs[i]) return 0;return 1;}\n'
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = {'/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN'}
    manifest = {p: f for p, f in files.items() if p in paths or p.startswith((TCC+'INCLUDE/', TCC+'LIB/'))}
    for name, data in {'/NAMES.C': names, '/CLIENT.C': CLIENT}.items():
        source = work / name[1:]
        source.write_text(data)
        manifest[name] = source
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    with setup['machine'](work / 'vm', bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](work / 'vm', disk)
        run('tcc -Werror /names.c /client.c -o /abi.bin -lconsole -lm -lc')
        line('TCC: /abi.bin')
        line('[Program exited] Status 0')
        ui.key('esc')
        run('term --exec /abi.bin')
        line('KTCC libc 175 symbols and C runtime OK')
        line('[Program exited] Status 0')
        print('PASS KTCC libc 175 symbols and C runtime')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-libc.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
