#!/usr/bin/env python3
"""Compile the original Backy on K64 and compare disk output with /SYS/DEVELOP/BACKY."""
import argparse
from datetime import datetime
from pathlib import Path
import re
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']
SDK = suite['SDK']
SOURCE = SDK+'BACKY/'
RECIPE = SDK+'BUILD/BACKY.RSP'
APP = '/SYS/DEVELOP/BACKY'
STOCK = '/TOOLS/BACKY'
DOC = '/Documents for Backy/Deeply nested source directory/项目 Notes.bin'
DATA = bytes(range(256))*257+b'\0END\xff'


def read_backups(fs, directory, expected):
    entries = [item.name for item in fs.readdir(directory) if item.name.lower().endswith('.bak')]
    assert len(entries) == len(expected), (directory, entries)
    dates = []
    for name, content in expected.items():
        pattern = re.escape(name)+r'_(20\d\d\.\d\d\.\d\d_\d\d\.\d\d\.\d\d)\.bak'
        matches = [(e, m) for e in entries if (m := re.fullmatch(pattern, e, re.I))]
        assert len(matches) == 1, (directory, name, entries)
        filename, match = matches[0]
        dates.append(datetime.strptime(match[1], '%Y.%m.%d_%H.%M.%S'))
        assert fs.read(directory.rstrip('/')+'/'+filename) == content, filename
    return dates


def check(work, bin_dir):
    manifest = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    manifest = {p.upper(): v for p, v in manifest.items()}
    extra = {p: manifest[p] for p in (RECIPE, APP, SOURCE+'K64.H')}
    for name in ('Backy.c', 'Backy_lang.h', 'Backy_lib.h'):
        key = SOURCE+name.upper()
        extra[key] = manifest[key]
        assert Path(extra[key]).read_bytes() == (ROOT/'user/backy/upstream'/name).read_bytes()
    # No BACKY.BIN alias. Relative input uses the actual executable's
    # directory in stock Backy. Keep a distinct file of the same name at /.
    samples = {DOC: DATA, '/TOOLS/test.c': b'int main(void) {return 7;}\n',
               '/test.c': b'root\n', '/ROOT.BIN': DATA, '/EMPTY.DAT': b'',
               '/My Copies/KEEP': b'keep', '/OUT/KEEP': b'keep'}
    for i, (path, data) in enumerate(samples.items()):
        src = work/f'input{i}'
        src.write_bytes(data)
        extra[path] = src

    usage = b'Usage: backy <path1> <-o path2>'
    cases = [
        ('@'+RECIPE.lower()+' -MD -o '+STOCK.lower(), 0, b'TCC: /tools/backy'),
        ('!'+STOCK, 0, usage),
        ('!'+STOCK+' test.c', 0, b''),
        ('!'+STOCK+' /root.bin', 0, b''),
        ('!'+STOCK+' /empty.dat -o /out', 0, b''),
        ('!'+STOCK+f' "{DOC}" -o "/My Copies/"', 0, b''),
        ('!'+STOCK+' /missing.txt', 13, b"The file isn\'t found!"),
        ('!'+STOCK+' /test.c -o /missing', 5, b"File isn\'t found!"),
        ('!'+STOCK+' /test.c -o', 1, usage),
        ('!'+APP, 1, usage),
        ('!'+APP+' /test.c', 0, b''),
        ('!'+APP+' /empty.dat', 0, b''),
        ('!'+APP+f' "{DOC}" -o /out', 0, b''),
        ('!'+APP+' /missing.txt', 13, b'Could not create backup.'),
    ]
    results = suite['run_batch'](work, bin_dir, extra, [c for c, _, _ in cases], memory=256)
    for (cmd, expected, marker), (status, log) in zip(cases, results, strict=True):
        assert status == expected and marker in log, (cmd, status, log[-800:])
        if marker == usage:
            assert b'2020.05.27' in log and b'backy test.c -o /tmp0/1/' in log
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    assert fs.read(STOCK).startswith(b'K64APP01') and fs.read(STOCK) != fs.read(APP)
    deps = fs.read(STOCK+'.D').upper()
    for name in ('K64.H', 'BACKY.C', 'BACKY_LANG.H', 'BACKY_LIB.H'):
        assert (SOURCE+name).encode() in deps, (name, deps)
    print('PASS guest KTCC @backy.rsp, original C dependencies, usage and error statuses')
    for path, data in samples.items():
        assert fs.read(path) == data, path
    dates = read_backups(fs, '/TOOLS', {'test.c': samples['/TOOLS/test.c']})
    dates += read_backups(fs, '/', {'root.bin': DATA, 'test.c': samples['/test.c'], 'empty.dat': b''})
    dates += read_backups(fs, '/My Copies', {'项目 notes.bin': DATA})
    dates += read_backups(fs, '/OUT', {'项目 notes.bin': DATA, 'empty.dat': b''})
    read_backups(fs, DOC.rsplit('/', 1)[0], {})
    # Compare the BCD clock decoded by stock C with the native strftime path.
    assert (max(dates)-min(dates)).total_seconds() < 600, dates
    print('PASS', APP, 'and guest Backy, seven timestamped backups,',
          'relative path, UTF-8, quoted -o, empty files and', len(DATA), 'binary bytes')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-backy.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
