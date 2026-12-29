#!/usr/bin/env python3
"""Check native objcopy/strip -p on separate FAT access and modification dates."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE / 'check-ktcc-upstream.py'))
bsd = runpy.run_path(str(HERE / 'check-objcopy-bsd.py'))
archive = bsd['suite']
ROOT, member, inspect, sections = (archive[k] for k in ('ROOT', 'member', 'inspect', 'sections'))
COPY = '!/programs/objcopy.bin '
STRIP = '!/programs/strip.bin '


def fat_date(year, month, day):
    return (year-1980) << 9 | month << 5 | day


def check(work, kernel, private, llvm):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {}
    for name in ('objcopy.bin', 'strip.bin'):
        guest = '/PROGRAMS/'+name.upper()
        extra[guest] = private/name if private else files[guest]

    unit = subprocess.check_output([os.environ.get('CLANG', 'clang'), '-target', 'x86_64-unknown-linux-gnu',
        '-g', '-O1', '-ffreestanding', '-fno-addrsig', '-fno-asynchronous-unwind-tables',
        '-x', 'c', '-c', '-', '-o', '-'], input=b'int answer(void){return 42;}')
    # The archive header timestamp is unrelated to the containing file's dates.
    record = member('unit.o/', unit)
    special = b'1234        12    34    100755  '
    index = member('/', struct.pack('>II', 1, 82)+b'stale\0')
    library = archive['MAGIC']+index+record[:16]+special+record[48:]
    first = fat_date(1991, 6, 2), fat_date(2000, 2, 29) << 16 | 12 << 11 | 35 << 5 | 14
    second = fat_date(1980, 1, 1), fat_date(2107, 12, 31) << 16 | 23 << 11 | 59 << 5 | 29
    third = fat_date(2100, 3, 1), fat_date(2008, 11, 5) << 16 | 2
    created = fat_date(1988, 1, 15) << 16
    dates = {'one.o': first, 'two.o': second, 'lib.a': third, 'three.o': third,
             'safe': second, 'input.o': first}
    setter = '#include <kolibri.h>\nint main(void){unsigned info[4];\n'+''.join(
        f'info[0]=34; info[1]={created}U; info[2]={a}U; info[3]={m}U;\n'
        f'if(k64_call(11,12,(long)"/{name}",(long)info,15))return {i};\n'
        for i, (name, (a, m)) in enumerate(dates.items(), 1))+'return 0;}\n'
    for name, data in {'seed.o': unit, 'seed.a': library, 'set.c': setter.encode(),
                       'main.c': b'int answer(void); int main(void){return answer();}',
                       'note': b'original', 'bad.o': unit[:62]}.items():
        extra['/'+name] = work/name
        (work/name).write_bytes(data)
    cases = [(COPY+'/seed.o /'+name, 0) for name in ('input.o', 'one.o', 'two.o', 'three.o')]
    cases += [
        (COPY+'/seed.a /lib.a', 0), (COPY+'-I binary -O binary /note /safe', 0),
        ('/set.c -o /set.bin', 0), ('!/set.bin', 0),
        (COPY+'-pg /input.o /slim.o', 0),
        (COPY+'--preserve-dates --rename-section .text=.code /one.o', 0),
        (STRIP+'-pS /two.o /three.o', 0),
        (STRIP+'--preserve-dates -S -o /out.o /input.o', 0),
        (COPY+'-pD -g /lib.a /norm.a', 0), (STRIP+'-SpU -o /keep.a /lib.a', 0),
        (COPY+'-p -O binary -j .text /input.o /text', 0),
        (COPY+'-p --dump-section .text=/dump /input.o', 0),
        (COPY+'-p --dump-section .text=/dump2 /input.o /copy.o', 0),
        (COPY+'-g /input.o /plain.o', 0),
        ('/main.c /slim.o -o /slim.bin', 0), ('!/slim.bin', 42),
        ('/main.c /norm.a -o /norm.bin', 0), ('!/norm.bin', 42),
        (COPY+'--preserve-dates /absent /safe', 1), (COPY+'-p /bad.o /safe', 1),
        (COPY+'--preserve-dates=yes /lib.a /safe', 1),
        (STRIP+'-p -o /safe /bad.o', 1), (STRIP+'-p -o /safe /two.o /three.o', 1),
    ]
    results = suite['run_batch'](work, kernel, extra, [cmd for cmd, _ in cases], disk_mib=64)
    for (cmd, expected), (status, log) in zip(cases, results, strict=True):
        assert status == expected, (cmd, status, log[:500])
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    read = fs.read
    expected = dict(dates)
    for name in ('slim.o', 'out.o', 'text', 'copy.o'):
        expected[name] = first
    for name in ('norm.a', 'keep.a'):
        expected[name] = third
    for name, stamp in expected.items():
        entry = fs.resolve('/'+name)
        assert (entry.accessed, entry.modified) == stamp, (name, stamp, entry.accessed, entry.modified)
        if name not in dates:
            assert entry.created != created and not entry.attr & 2, name
    for name in ('plain.o', 'dump', 'dump2'):
        assert fs.resolve('/'+name).modified != first[1], name
    assert read('/safe') == b'original'
    assert read('/text') == read('/dump') == read('/dump2') == sections(unit)['.text']
    assert read('/copy.o') == read('/input.o') and '.debug_info' in sections(read('/input.o'))
    assert '.code' in sections(read('/one.o')) and '.text' not in sections(read('/one.o'))
    for path in ('/two.o', '/three.o', '/slim.o', '/out.o'):
        assert '.debug_info' not in sections(read(path)), path
    for path, date in (('/norm.a', 0), ('/keep.a', 1234)):
        raw = read(path)
        entries, index = inspect(raw)
        start = raw.index(b'unit.o/')
        assert int(raw[start+16:start+28]) == date
        assert index == [('answer', 'unit.o')] and '.debug_info' not in sections(entries[0][1])
    print(f'PASS {len(cases)} guest commands, separate access/modify dates, archive headers and KTCC links')
    if llvm:
        # Check the reference tool with two distinct times, then check the
        # actual guest outputs independently via the LLVM object readers.
        times = (675820800, 951827728)
        os.utime(work/'seed.o', times)
        subprocess.run([llvm/'llvm-objcopy', '-pg', work/'seed.o', work/'ref.o'], check=True)
        stat = (work/'ref.o').stat()
        assert (stat.st_atime, stat.st_mtime) == times
        (work/'slim.o').write_bytes(read('/slim.o'))
        (work/'norm.a').write_bytes(read('/norm.a'))
        for name in ('slim.o', 'ref.o'):
            headers = subprocess.check_output([llvm/'llvm-readelf', '-WS', work/name])
            assert b'.text' in headers and b'.debug_info' not in headers
        symbols = subprocess.check_output([llvm/'llvm-nm', '--print-armap', work/'norm.a'])
        assert b'answer in unit.o' in symbols
        print('PASS LLVM objcopy dates, readelf sections and archive symbol map')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--tool-dir', type=Path, help='directory with private objcopy.bin and strip.bin')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    tools = bsd['llvm_tools']()
    if tools and not all((tools/n).is_file() for n in ('llvm-objcopy', 'llvm-readelf')):
        tools = None
    if args.require_llvm and not tools:
        parser.error('set LLVM_BIN to the LLVM tools directory')
    with tempfile.TemporaryDirectory(prefix='k64-obj-dates.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.tool_dir and args.tool_dir.resolve(), tools)
