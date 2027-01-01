#!/usr/bin/env python3
"""Exercise K64 UTF-8 literals and the two newlib units in both link modes."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
symbols = runpy.run_path(str(HERE/'check-ktcc-options.py'))['symbols']
inspect = runpy.run_path(str(HERE/'check-ar.py'))['inspect']
ROOT, SDK = suite['ROOT'], suite['SDK']
LIB = SDK+'LIB/'
WIDE = set('''wcscat wcschr wcscmp wcscoll wcscpy wcscspn wcsdup wcslcat wcslcpy
wcslen wcsncat wcsncmp wcsncpy wcsnlen wcspbrk wcsrchr wcsspn wcsstr wcstok
wcsxfrm wmemchr wmemcmp wmemcpy wmemmove wmemset'''.split())
MB = set('''mbrtowc mbrlen mbsinit wcrtomb btowc wctob mbsnrtowcs wcsnrtombs
mbsrtowcs wcsrtombs mblen mbtowc wctomb mbstowcs wcstombs'''.split())


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p:f for p,f in files.items() if p.upper().startswith(SDK+'SOURCE') or
             p in (SDK+'BOOT.TXT', LIB+'LIBC.A', LIB+'LIBTCC.A')}
    extra['/CRT.O'] = files[LIB+'CRT0.O']
    extra['/WIDE.C'] = HERE/'ktcc-wchar.c'
    # Use the SDK's embedded compiler to build another native executable
    # from the same untranslated UTF-8 input, including the wide literals.
    client = work/'client.c'
    client.write_text('''#include <libtcc.h>
int main(void) {
    TCCState *s=tcc_new();
    if (!s) return 1;
    int rc=tcc_set_output_type(s,TCC_OUTPUT_EXE) ||
        tcc_add_file(s,"/wide.c",TCC_FILETYPE_C) || tcc_output_file(s,"/embedded");
    tcc_delete(s);
    return rc;
}
''')
    extra['/CLIENT.C'] = client
    _, index = inspect(Path(files[LIB+'LIBC.A']).read_bytes())
    providers = dict(index)
    for unit, exports in [('widestr.o', WIDE), ('multibyte.o', MB)]:
        assert all(providers[n] == unit for n in exports), unit
    commands = [
        '-Werror -c /wide.c -o /wide.o',
        '/wide.o -o /direct',
        '!/direct',
        '-nostdlib /crt.o /wide.o -lc -o /archive',
        '!/archive',
        '@'+SDK.lower()+'boot.txt -o /cc',
        '!/cc -Werror -c /wide.c -o /again.o',
        '!/cc /again.o -o /again',
        '!/again',
        '-Wl,--whole-archive -ltcc -run /client.c',
        '!/embedded',
    ]
    errors = {}
    for i, value in enumerate((br'\u123', br'\U00110000', br'\ud800',
                               b'\xc0\x80', b'\xed\xa0\x80', b'\xf0\x80\x80\x80', b'\xe4\xb8')):
        name = '/BAD%d.C' % i
        path = work/name[1:]
        path.write_bytes(b'int *bad = L"'+value+b'";\n')
        extra[name] = path
        errors[len(commands)] = b'invalid universal' if i<3 else b'invalid UTF-8'
        commands.append('-c '+name+' -o /wide.o')
    results = suite['run_batch'](work, bin_dir, extra, commands, memory=384)
    for i, (cmd,(rc,out)) in enumerate(zip(commands,results,strict=True)):
        marker = b'wide UTF-8 OK' if cmd in ('!/direct','!/archive','!/again','!/embedded') else errors.get(i,b'')
        assert rc == int(i in errors) and marker in out, (cmd,rc,out[-480:])
    disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    obj = disk.read('/WIDE.O')
    assert obj == disk.read('/AGAIN.O')
    used = {n for n,(_,section,_,_) in symbols(obj).items() if not section}
    assert WIDE|MB <= used, (WIDE|MB)-used
    print('PASS all 40 wide and UTF-8 calls, automatic CRT, libc.a, guest-built KTCC and libtcc')
    print('PASS byte-identical AMD64 objects, invalid literal diagnostics and output preservation')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-wide.', dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
