#!/usr/bin/env python3
"""Expand libiberty-style @files in objcopy and strip on a writable K64 guest disk."""
import argparse
from pathlib import Path
import runpy
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
group = runpy.run_path(str(HERE/'check-objcopy-group.py'))
Object = group['Object']
COPY = '!/programs/objcopy.bin '
STRIP = '!/programs/strip.bin '


def check(work, kernel, llvm):
    manifest = suite['fixture_manifest'](suite['builder'], suite['ROOT']/'user/desktop-manifest.json')
    extra = {name: manifest[name] for name in ('/PROGRAMS/OBJCOPY.BIN', '/PROGRAMS/STRIP.BIN')}
    unit = group['suite']['symbols']['fixture']()
    # Set up writable response files and destinations. Alias checks must
    # reject these even when the guest would permit the individual writes.
    writable = {
        'guard': b'original', 'safe.o': unit,
        'self.rsp': b'-I binary -O binary /note /./SELF.RSP',
        'dump.rsp': b'--dump-section .data=0:/DUMP.RSP /source.o /guard',
        'later.rsp': b'-s /safe.o /./later.rsp',
        'outer.rsp': b'@/inner.rsp /source.o /INNER.RSP',
        'inner.rsp': b'--extract-symbol',
    }
    sources = {
        'source.o': unit, 'note': b'resource', '@absent': b'file whose name starts with @',
        'text file': b'embedded text',
        'code.c': b'int origin(void){return 42;}',
        'main.c': b'int answer(void); int main(void){return answer();}',
        'build.rsp': b'@/empty @/./long @"/more args"\r\n@/empty /base.o',
        'empty': b' \t\r\n\f\v',
        'long': b'--prefix-sections .old\n'*256+b"--prefix-sections ''",
        'more args': b"--redefine-sym 'origin=an'swer",
        'embed': b'-I binary -O elf64-x86-64 /text\\ file "/data file.o"',
        'unpack': b'-j .data -O binary -- \'/data file.o\' /out',
        'multi': b"-s /first.o @/second",
        'second': b'/second.o',
        'print': b'--dump-section ".data=/data dump" /source.o',
        'literal': b'@absent /lit',
        'cycle': b'@/again', 'again': b'@0:/./CYCLE',
        'bad': b'"open quote', 'escape': b'item\\',
        'nul': b'/source.o\0discarded', 'many': b'-D '*2049,
        'huge': b' '*1048577, 'overlong': b'a'*4096,
        **{f'd{i}': f'@/d{i+1}'.encode() for i in range(32)}, 'd32': b'--help',
    }
    sources.update({'in'+str(i): data for i, data in enumerate(writable.values())})
    for i, (name, data) in enumerate(sources.items()):
        extra['/'+name] = work/f'file-{i}'
        extra['/'+name].write_bytes(data)
    failures = {
        COPY+'@/self.rsp': b'would replace response',
        COPY+'@/outer.rsp': b'would replace response',
        COPY+'@/dump.rsp': b'would replace response',
        STRIP+'@/later.rsp': b'would replace response',
        STRIP+'-o /guard /source.o @/cycle': b'recursive response',
        COPY+'/source.o /guard @/bad': b'invalid response',
        COPY+'/source.o /guard @/escape': b'dangling response',
        STRIP+'-o /guard /source.o @/nul': b'NUL in response',
        COPY+'/source.o /guard @/many': b'too many arguments',
        COPY+'/source.o /guard @/huge': b'oversized response',
        COPY+'/source.o /guard @/overlong': b'invalid response',
        COPY+'/source.o /guard @/d0': b'too many response',
    }
    cases = [(COPY+f'-I binary -O binary /in{i} /{name}', 0)
             for i, name in enumerate(writable)]
    cases += [
        ('-c /code.c -o /base.o', 0),
        (COPY+'@/build.rsp /dest.o', 0),
        (COPY+'--redefine-sym origin=answer /base.o /direct.o', 0),
        ('/main.c /dest.o -o /test.bin', 0), ('!/test.bin', 42),
        (COPY+'@/embed', 0), (COPY+'@/unpack', 0),
        (COPY+'@/print', 0), (COPY+'-I binary -O binary -- @/literal', 0),
        (COPY+'/source.o /first.o', 0), (COPY+'/source.o /second.o', 0),
        (STRIP+'@/multi', 0), (STRIP+'-s -o /direct.s /source.o', 0),
        (COPY+'@/d1', 0),
        *((cmd, 1) for cmd in failures),
    ]
    results = suite['run_batch'](work, kernel, extra, [cmd for cmd, _ in cases])
    for (cmd, code), (status, log) in zip(cases, results, strict=True):
        assert status == code, (cmd, status, log[:320])
        if cmd in failures:
            assert failures[cmd] in log, (cmd, log[:320])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert read('/dest.o') == read('/direct.o')
    assert 'answer' in [s[0] for s in Object(read('/dest.o')).syms]
    assert read('/first.o') == read('/second.o') == read('/direct.s')
    assert not Object(read('/first.o')).syms
    assert read('/out') == sources['text file'] and read('/data dump') == bytes(48)
    assert read('/lit') == sources['@absent']
    for name, data in writable.items():
        assert read('/'+name) == data, name
    print(f'PASS {len(cases)} commands, nested and long response files, KTCC link, multi-input strip')
    print('PASS quoting, empty arguments, absent @file, recursion limits and writable output guards')
    if llvm:
        (work/'source.o').write_bytes(unit)
        (work/'strip.rsp').write_bytes(b'-s -o stripped.o source.o')
        subprocess.run([llvm/'llvm-strip', '@strip.rsp'], cwd=work, check=True)
        assert not Object((work/'stripped.o').read_bytes()).syms
        (work/'dest.o').write_bytes(read('/dest.o'))
        names = subprocess.check_output([llvm/'llvm-nm', work/'dest.o'])
        assert b'answer' in names and b'origin' not in names
        print('PASS LLVM strip response-file behavior and guest object symbols')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=suite['ROOT']/'build/fasm2')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    tools = group['suite']['llvm_tools']()
    if tools and not (tools/'llvm-strip').is_file():
        tools = None
    if args.require_llvm and not tools:
        parser.error('set LLVM_BIN to a directory containing llvm-strip, llvm-nm and llvm-ar')
    with tempfile.TemporaryDirectory(prefix='k64-objcopy-rsp.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), tools)
