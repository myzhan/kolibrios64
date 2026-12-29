#!/usr/bin/env python3
"""Read DEF files via fdopen(dup(fd), "rb") as used by TinyCC tccpe.c."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE / 'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']


def function(text, marker):
    start = text.index(marker)
    return text[start:text.index('\n}', start)+2] + '\n'


def check(work, bin_dir, require_upstream):
    files = suite['fixture_manifest'](suite['builder'], ROOT / 'user/desktop-manifest.json')
    folder = suite['REFERENCE'] / 'source'
    original = (folder / 'tccpe.c').is_file()
    if require_upstream or original:
        pe = (folder / 'tccpe.c').read_text()
        start = pe.index('#ifndef _WIN32\n#define stricmp')
        parser = pe[start:pe.index('#endif', start)+6] + '\n'
        parser += function(pe, 'static int pe_load_def(')
    else:
        folder = ROOT / 'user/ktcc/source'
        # Standalone checkouts omit the PE backend. Exercise the same
        # descriptor and string operations with the supplied SDK helpers.
        parser = r"""
static int pe_load_def(TCCState *s,int fd) {
    FILE *f=fdopen(dup(fd),"rb");
    char line[400],name[80];
    int state=0,dll=0;
    if(!f) return -1;
    while(fgets(line,sizeof line,f)) {
        char *p=trimfront(trimback(line,strchr(line,0)));
        if(!*p || *p==';') continue;
        if(!state && !strncasecmp(p,"LIBRARY",7)) {
            pstrcpy(name,sizeof name,trimfront(p+7));
            state=1;
        } else if(state==1 && !strcasecmp(p,"EXPORTS")) {
            dll=add_dllref(s,name);
            state=2;
        } else if(state==2) {
            char *x=strchr(p,' ');
            if(x) *x++=0;
            pe_putimport(s,dll,p,x && *x=='@'?atoi(x+1):0);
        } else { state=-1; break; }
    }
    fclose(f);
    return state==2?0:-1;
}
"""
    pp = (folder / 'tccpp.c').read_text()
    helpers = function((folder / 'libtcc.c').read_text(), 'PUB_FUNC char *pstrcpy(')
    for name in ('trimfront', 'trimback'):
        helpers += function(pp, 'ST_FUNC char *' + name + '(')
    (work / 'parser.h').write_text(helpers + parser)
    (work / 'other.def').write_bytes(
        b'xxxx; comment\r\n LiBrArY mixed.dll\r\n exPORTs \r\n test\r\n hello @21\r\n')
    (work / 'bad.def').write_bytes(b'not a DEF file\n')
    extra = {SDK + 'LIB/LIBC.A': files[SDK + 'LIB/LIBC.A'], '/CRT.O': files[SDK + 'LIB/CRT0.O'],
             '/LIBIMG.DEF': files[SDK + 'LIB/LIBIMG.DEF'], '/OTHER.DEF': work / 'other.def',
             '/BAD.DEF': work / 'bad.def', '/PARSER.H': work / 'parser.h', '/D.C': HERE / 'ktcc-dup.c'}
    commands = ['-Werror -c /d.c -o /d.o', '-o /d.bin /d.o', '!/d.bin',
                '-nostdlib /crt.o /d.o -lc -o /a.bin', '!/a.bin']
    results = suite['run_batch'](work, bin_dir, extra, commands)
    for cmd, (status, output) in zip(commands, results, strict=True):
        assert status == 0, (cmd, status, output[:600])
        if cmd.startswith('!'):
            assert b'dup OK' in output, output
    fs = suite['fat']['Fat32']((work / 'disk.img').read_bytes(), long_names=True)
    assert fs.read('/SHARED') == b'old-new!+'
    assert not any(e.name.upper().endswith('.TMP') for e in fs.readdir('/'))
    print('PASS KTCC', 'original pe_load_def' if original else 'SDK DEF reader',
          'dup, shared seeks, buffering, reopen, tmpfile ownership and both libc modes')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--require-upstream', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='ktcc-dup-') as folder:
        check(Path(folder), args.bin_dir.resolve(), args.require_upstream)
