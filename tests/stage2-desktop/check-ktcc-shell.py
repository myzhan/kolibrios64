#!/usr/bin/env python3
"""Build stock Shell with guest KTCC and exercise scripts, files and console input."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']
SOURCE = suite['SDK']+'SHELL/'
RECIPE = suite['SDK']+'BUILD/SHELL.RSP'
SCRIPT = b"""#SHS
# Builtins and a nested script
about
ver kernel
ver cpu
help
help echo
date
uptime
free
lsmod
ps
mkdir /work
mkdir /empty
rmdir /empty
cd /work
pwd
mkdir temp
rmdir temp
alias greet=echo "hello > guest"
greet
alias
echo first > lines.txt
echo "second > marker" >> lines.txt
cp lines.txt clone.txt
ren clone.txt final.txt
touch empty.txt
touch unused.txt
rm unused.txt
ls -1 /work
/sub.shs
/missing.shs
/invalid.shs
/long.shs
/child.bin with arguments
exit
"""
DATA = bytes(range(256))*4097+b'END'
CHILD = b"""
#include <stdio.h>
int main(int argc,char **argv) {
    if (argc!=3) return 1;
    FILE *out=fopen("/child.txt","wb");
    if (!out) return 2;
    fprintf(out,"%s:%s",argv[1],argv[2]);
    return fclose(out);
}
"""


def check(work, bin_dir):
    manifest = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p.upper(): v for p, v in manifest.items() if p.upper().startswith(SOURCE) or p.upper()==RECIPE}
    inputs = [SOURCE+str(f.relative_to(ROOT/'user/shell/upstream')).upper()
              for f in (ROOT/'user/shell/upstream').rglob('*.c')]
    assert len(inputs) == 39 and set(inputs).issubset(extra)
    for name, data in [('run.shs', SCRIPT.replace(b'\n',b'\r\n')),
                       ('sub.shs', b'#SHS\necho nested-script\ncp /data.bin copied.bin\n'),
                       ('invalid.shs', b'echo bad-script\n'), ('data.bin', DATA),
                       ('long.shs', b'#SHS\necho overflow > /bad.txt\n'+b'x'*256+b'\n'),
                       ('child.c', CHILD), ('ru.shs', b'#SHS\nhelp echo\nexit\n'),
                       ('.shell', b'#SHS\necho auto-start\n')]:
        src = work/name
        src.write_bytes(data)
        extra['/'+name.upper()] = src
    commands = ['@'+RECIPE.lower()+' -MD -o /shell.bin', '/child.c -o /child.bin',
                '!/shell.bin /run.shs', '!/shell.bin',
                '@'+RECIPE.lower()+' -DLANG_RUS=1 -o /rus.bin', '!/rus.bin /ru.shs']
    keyboard = b'echo liveX\x08\rver\rhistory\rexit\r'
    results = suite['run_batch'](work, bin_dir, extra, commands, memory=256, stdin=[b'', b'', b'exit\r', keyboard, b'', b'exit\r'])
    for command, (status, log) in zip(commands, results, strict=True):
        assert status == 0, (command, status, log[-1800:])
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    image = fs.read('/SHELL.BIN')
    assert image.startswith(b'K64APP01')
    deps = fs.read('/SHELL.D').upper()
    for path in inputs+[SOURCE+'SHELL64.C']:
        assert path.encode() in deps, path
    print('PASS KTCC @shell.rsp, original Shell, 31 commands, 7 modules,', len(image), 'bytes')
    log = results[2][1]
    for marker in (b'Shell 0.8.4', b'kernel ABI', b'AuthenticAMD', b'31 commands available',
                   b'Echoes the data', b'Date [dd.mm.yy]', b'Uptime:', b'Total [kB', b'Class Instances',
                   b'NAME RAM KB', b'line longer than 255', b"'/child.bin' started. PID =",
                   b'/work/', b'hello > guest', b'greet=echo', b'final.txt', b'nested-script',
                   b"File '/missing.shs' not found", b'script must start with #SHS'):
        assert marker.lower() in log.lower(), (marker, log)
    assert b'bad-script' not in log and b'Error!' not in log, log
    assert fs.read('/WORK/LINES.TXT') == fs.read('/WORK/FINAL.TXT') == b'first\n\rsecond > marker\n\r'
    assert fs.read('/WORK/COPIED.BIN') == DATA and fs.read('/WORK/EMPTY.TXT') == b''
    assert fs.read('/CHILD.TXT') == b'with:arguments'
    assert not {'EMPTY', 'BAD.TXT'} & {e.name.upper() for e in fs.readdir('/')}
    assert not {'CLONE.TXT', 'UNUSED.TXT', 'TEMP'} & {e.name.upper() for e in fs.readdir('/WORK')}
    print('PASS nested #SHS, aliases, redirection, directory and file commands, multi-block copy')
    live = results[3][1].replace(b'\r',b'')
    for marker in (b'auto-start', b'\nlive\n', b'Shell v0.8.4', b'echo live\nver\nhistory\n'):
        assert marker in live, (marker, live)
    assert 'Выводит данные на экран'.encode('cp866') in results[5][1], results[5]
    print('PASS adjacent .shell, editing, history, external arguments, script limits and Russian help')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-shell.') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
