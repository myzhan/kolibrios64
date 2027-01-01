#!/usr/bin/env python3
"""Exercise K64 UTF-8 literals and the newlib units in both link modes."""
import argparse
from datetime import date, timedelta
from pathlib import Path
import runpy
import struct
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


UNITS = {
    'locale.o': {'setlocale','localeconv'},
    'widetime.o': {'wcsftime'},
    'widescan.o': set('fwscanf wscanf swscanf vfwscanf vwscanf vswscanf'.split()),
    'wideprint.o': set('fwprintf wprintf swprintf vfwprintf vwprintf vswprintf'.split()),
    'widestdio.o': set('fwide fgetwc getwc getwchar fputwc putwc putwchar ungetwc fgetws fputws'.split()),
    'widestr.o': WIDE,
    'multibyte.o': MB,
    'widectype.o': set('''iswalnum iswalpha iswblank iswcntrl iswctype iswdigit iswgraph
        iswlower iswprint iswpunct iswspace iswupper iswxdigit towctrans towlower towupper
        wctrans wctype wcscasecmp wcsncasecmp'''.split()),
    'widewidth.o': {'wcwidth', 'wcswidth'},
    'wideint.o': {'wcstol', 'wcstoul', 'wcstoll', 'wcstoull'},
    'widefloat.o': {'wcstof', 'wcstod', 'wcstold'},
}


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
    # Pull in only the floating conversions at first. The linker must go
    # back for their UTF-8 conversion and wide whitespace dependencies.
    number = work/'number.c'
    number.write_text('''#include <wchar.h>
int main(void) {
    wchar_t *tail;
    return wcstod(L"　42.0元",&tail)==42 && *tail==L'元' ? 42 : 1;
}
''')
    extra['/NUMBER.C'] = number
    # A single swprintf reference must pull in wide string operations,
    # stream orientation and multibyte conversion in the right order.
    single = work/'single.c'
    single.write_text('''#include <wchar.h>
int main(void) {
    wchar_t buf[5];
    return swprintf(buf,5,L"%ls%d",L"例",42)==3 && buf[0]==L'例' && buf[2]=='2' && !buf[3] ? 42 : 1;
}
''')
    extra['/SINGLE.C'] = single
    onlyscan = work/'scan.c'
    onlyscan.write_text('''#include <wchar.h>
int main(void) {
    int n;
    long v;
    return swscanf(L"　0x10000002a字",L"%li%n",&v,&n)==1 && v==4294967338L && n==12 ? 42 : 1;
}
''')
    extra['/SCAN.C'] = onlyscan
    # Independent reference for the ISO week boundaries and March 1 of
    # each year in one full Gregorian cycle. Avoid platform strftime.
    reference = work/'calendar.bin'
    epoch = date(1970,1,1)
    with reference.open('wb') as stream:
        for year in range(1800,2200):
            first = date(year,1,1)
            for day in [first+timedelta(days=delta) for delta in range(-4,4)]+[date(year,3,1)]:
                y,w,d = day.isocalendar()
                stamp = (day-epoch).days*86400
                ordinal = (day-date(day.year,1,1)).days+1
                expected = f'{day} {y}-W{w:02}-{d} {ordinal:03} {stamp}'
                assert len(expected)<48
                stream.write(struct.pack('<q48s',stamp,expected.encode('ascii')))
    extra['/CALENDAR.BIN'] = reference
    onlydate = work/'date.c'
    onlydate.write_text('''#include <time.h>
#include <wchar.h>
#include <stdio.h>
int main(void) {
    struct tm t={0,0,0,29,1,124,4,59,0};
    wchar_t buf[48];
    if (wcsftime(buf,16,L"%F %a",&t)!=14 || buf[9]!='9' || buf[11]!='T' || buf[14]) return 1;
    FILE *fp=fopen("/calendar.bin","rb");
    if (!fp) return 2;
    for (int i=0;i<3600;++i) {
        time_t stamp;
        char expected[48];
        if (fread(&stamp,8,1,fp)!=1 || fread(expected,48,1,fp)!=1 || !gmtime_r(&stamp,&t)) return 3;
        size_t n=wcsftime(buf,48,L"%F %G-W%V-%u %j %s",&t);
        if (!n || n>=48 || buf[n] || expected[n]) return 4;
        for (size_t j=0;j<n;++j) {
            if (buf[j]!=expected[j]) {
                printf("calendar row %d expected %s got %ls",i,expected,buf);
                return 5;
            }
        }
    }
    return fgetc(fp)==EOF && feof(fp) && !fclose(fp) ? 42 : 6;
}
''')
    extra['/DATE.C'] = onlydate
    _, index = inspect(Path(files[LIB+'LIBC.A']).read_bytes())
    providers = dict(index)
    for unit, exports in UNITS.items():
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
        '-Werror -c /number.c -o /number.o',
        '/number.o -o /number',
        '!/number',
        '-nostdlib /crt.o /number.o -lc -o /numlib',
        '!/numlib',
        '-Werror -c /single.c -o /single.o',
        '/single.o -o /single',
        '!/single',
        '-nostdlib /crt.o /single.o -lc -o /onlylib',
        '!/onlylib',
        '-Werror -c /scan.c -o /scan.o',
        '/scan.o -o /scanner',
        '!/scanner',
        '-nostdlib /crt.o /scan.o -lc -o /scanlib',
        '!/scanlib',
        '-Werror -c /date.c -o /date.o',
        '/date.o -o /dates',
        '!/dates',
        '-nostdlib /crt.o /date.o -lc -o /datelib',
        '!/datelib',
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
        status = 42 if cmd in ('!/number','!/numlib','!/single','!/onlylib','!/scanner','!/scanlib','!/dates','!/datelib') else int(i in errors)
        assert rc == status and marker in out, (cmd,rc,out[-480:])
    disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    assert disk.read('/WORDS') == "Aé中🚀\0尾\n末".encode()
    assert disk.read('/LONGUTF') == ("字"*341+"🚀").encode()
    assert disk.read('/OUTUTF') == "🚀结果42 中".encode()
    assert disk.read('/FMTUTF') == ("你好🚀1.5\0尾"+"z"*500+"\n").encode()
    obj = disk.read('/WIDE.O')
    assert obj == disk.read('/AGAIN.O')
    table = symbols(obj)
    used = {n for n,(_,section,_,_) in table.items() if not section}
    expected = set.union(*UNITS.values())
    assert len(expected)==94 and expected <= used, expected-used
    for wrapper in ('wcstoimax', 'wcstoumax'):
        bind,section,_,_ = table[wrapper]
        assert bind==0 and section, (wrapper,table[wrapper])
    print('PASS 3600 Gregorian cycle samples, ISO weeks, ordinal days and signed UTC timestamps in both link modes')
    print('PASS 94 runtime symbols, 2 local intmax helpers and standalone wcstod, swprintf, swscanf and wcsftime dependencies')
    print('PASS all 96 locale, wide and UTF-8 calls, automatic CRT, libc.a, guest-built KTCC and libtcc')
    print('PASS byte-identical AMD64 objects, invalid literal diagnostics and output preservation')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-wide.', dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
