#!/usr/bin/env python3
"""Index original KolibriOS Clink objects, i386 BigObj and import libraries."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
ran = runpy.run_path(str(HERE/'check-ranlib.py'))
suite, bsd, ROOT, AR, RANLIB, MAGIC, member, inspect = (
    ran[k] for k in ('suite', 'bsd', 'ROOT', 'AR', 'RANLIB', 'MAGIC', 'member', 'inspect'))
coff = runpy.run_path(str(HERE/'check-ar-coff.py'))
windows = runpy.run_path(str(HERE/'check-ar-windows.py'))['inspect']
REFERENCE = Path(os.environ.get('K64_KTCC_REFERENCE', ROOT.parent/'kolibrios/programs/develop/ktcc'))
UPSTREAM = REFERENCE.resolve().parent/'clink/test'
LEGACY = ('a.obj', 'b.obj', 'rel.obj')


def i386(data):
    return data[:6] + struct.pack('<H', 0x14c) + data[8:]


def clang(source):
    return subprocess.check_output([os.environ.get('CLANG', 'clang'), '--target=i386-pc-windows-msvc',
        '-ffreestanding', '-fcommon', '-g', '-gcodeview', '-x', 'c', '-c', '-o', '-', '-'],
        input=source)


def relocation(kind, width, index=0):
    # A fixup at the final possible byte proves its architecture-specific
    # width. Make the symbol follow the relocation in file order.
    offset = 8-width
    return (coff['HEADER'].pack(0x14c, 1, 0, 78, 1, 0, 0x100)
            + coff['SECTION'].pack(b'.data', 0, 0, 8, 60, 68, 0, 1, 0, 0xc0300040)
            + bytes(8) + struct.pack('<IIH', offset, index, kind)
            + coff['SYMBOL'].pack(b'_word', 0, 1, 0, 2, 0) + struct.pack('<I', 4))


def fragile():
    for kind, width in ((1, 2), (6, 4), (10, 2), (12, 4), (13, 1), (15, 1), (19, 2), (20, 4)):
        yield relocation(kind, width-1)
    yield relocation(4, 4)  # AMD64 REL32 has no i386 meaning
    yield relocation(20, 4, 1)
    yield relocation(6, 4, 0xffffffff)
    yield relocation(15, 1, 1)
    yield relocation(6, 4)[:19]
    yield i386(coff['bigobj']())[:52]
    yield i386(coff['short'](b'_api'))[:-1]


def original(require):
    if all((UPSTREAM/name).is_file() for name in LEGACY):
        return {name: (UPSTREAM/name).read_bytes() for name in LEGACY}
    if require:
        raise FileNotFoundError(UPSTREAM)
    return {name: clang(code) for name, code in zip(LEGACY, [
        b'int f(void){return 42;}',
        b'int f(void); int main(void){return f();}',
        b'int a=1; static int b=41; int f(void){return a+b;} int main(void){return f();}'])}


def check(work, kernel, tools, require):
    manifest = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {key: manifest[key] for key in ('/PROGRAMS/AR.BIN', '/PROGRAMS/RANLIB.BIN')}
    legacy = original(require)
    assert all(coff['HEADER'].unpack_from(data)[0] == 0x14c for data in legacy.values())
    exports = [(name, key) for key, data in legacy.items() for name in coff['definitions'](data)]
    assert sorted(name for name, _ in exports) == ['_a', '_f', '_f', '_main', '_main']
    generated = clang(b'int common32; extern int dependency(int); '
                      b'int __stdcall copy(int i,int j){return dependency(i+j+common32);}')
    assert sorted(coff['definitions'](generated)) == ['_common32', '_copy@8']
    fixed = {f'r{kind}.obj': relocation(kind, size) for kind, size in [
        (1, 2), (2, 2), (6, 4), (7, 4), (9, 2), (10, 2), (11, 4), (12, 4), (13, 1),
        (15, 1), (16, 2), (17, 4), (18, 1), (19, 2), (20, 4)]}
    fixed['abs.obj'] = relocation(20, 4, 0xffffffff)
    bad = list(fragile())
    corrupt = MAGIC+member('bad.obj/', bad[0])
    seed = {'bad.a': corrupt}
    if tools:
        (work/'api.def').write_text('LIBRARY api.dll\nEXPORTS\napi\nvalue DATA\nordinal @37 NONAME\n')
        subprocess.run([tools/'llvm-dlltool', '-m', 'i386', '-d', 'api.def', '-l', 'host.lib'],
                       cwd=work, check=True)
        seed['api.lib'] = (work/'host.lib').read_bytes()
    objects = {**legacy, **fixed, 'clang.obj': generated,
               'big.obj': i386(coff['bigobj'](65536)), 'imp.obj': i386(coff['short'](b'_copy@8', mode=3)),
               'seed.a': MAGIC+b''.join(member(k+'/', v) for k, v in seed.items()),
               'answer.c': b'int answer(void){return 42;}',
               'main.c': b'int answer(void); int main(void){return answer();}',
               **{f'bad{i}.obj': data for i, data in enumerate(bad)}}
    for name, data in objects.items():
        path = work/name
        path.write_bytes(data)
        extra['/'+name] = path
    cases = [
        (AR+'x /seed.a', 0),
        (AR+'rcs /keep.a /a.obj /b.obj /rel.obj', 0),
        *((AR+f'r /keep.a /bad{i}.obj', 1) for i in range(len(bad))),
        (RANLIB+'/bad.a', 1),
        (AR+'rcs /width.a '+' '.join('/'+key for key in fixed), 0),
        (AR+'rcS /wide.a /big.obj /imp.obj /clang.obj', 0), (RANLIB+'/wide.a', 0),
        (AR+'--target=pe-i386 rcs /win.lib /a.obj /b.obj /clang.obj', 0),
        (AR+'s --target pe-i386 /win.lib', 0), (RANLIB+'/win.lib', 0),
        ('-c /answer.c -o /answer.o', 0), (AR+'rcs /both.a /a.obj /answer.o /b.obj', 0),
        (RANLIB+'/both.a', 0), ('/main.c /both.a -o /client.bin', 0), ('!/client.bin', 42),
    ]
    if tools:
        cases.append((RANLIB+'/api.lib', 0))
    results = suite['run_batch'](work, kernel, extra, [cmd for cmd, _ in cases])
    for (cmd, expected), (status, log) in zip(cases, results, strict=True):
        assert status == expected, (cmd, status, log[:250])
        if expected == 1:
            assert b'invalid i386 COFF' in log, (cmd, log[:250])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert read('/bad.a') == corrupt
    assert inspect(read('/keep.a')) == (list(legacy.items()), exports)
    assert inspect(read('/width.a')) == (list(fixed.items()), [('_word', key) for key in fixed])
    wide, labels = inspect(read('/wide.a'))
    assert wide == [(key, objects[key]) for key in ('big.obj', 'imp.obj', 'clang.obj')]
    assert labels == [(s, 'big.obj') for s in ('big_entry', 'high', 'upper', 'absval', 'common')] + [
        ('__imp__copy@8', 'imp.obj'), ('_copy@8', 'imp.obj')] + [
        (s, 'clang.obj') for s in coff['definitions'](generated)]
    records, labels = windows(read('/win.lib'))
    assert records == [(key, objects[key]) for key in ('a.obj', 'b.obj', 'clang.obj')]
    assert sorted(labels) == sorted((s, key) for key, data in records for s in coff['definitions'](data))
    assert inspect(read('/both.a'))[1] == [('_f', 'a.obj'), ('answer', 'answer.o'), ('_main', 'b.obj')]
    print(f'PASS {len(cases)} guest commands, i386 COFF symbols, relocation widths, BigObj and import names')
    print('PASS Clink fixtures, Windows maps, mixed ELF64 KTCC link and execution, invalid input guards')
    if tools:
        subprocess.run([tools/'llvm-ar', '--format=gnu', 'rcs', 'ref.a', *LEGACY], cwd=work, check=True)
        assert coff['archive_map'](read('/keep.a')) == coff['archive_map']((work/'ref.a').read_bytes())
        assert coff['archive_map'](seed['api.lib']) == coff['archive_map'](read('/api.lib'))
        (work/'win.lib').write_bytes(read('/win.lib'))
        (work/'api.lib').write_bytes(read('/api.lib'))
        (work/'call.obj').write_bytes(clang(b'__declspec(dllimport) int api(int); '
                                              b'int start(void){return api(42);}'))
        for entry, files in [('main', ['win.lib']), ('start', ['call.obj', 'api.lib'])]:
            subprocess.run([tools/'lld-link', '/machine:x86', '/nodefaultlib', '/entry:'+entry,
                            '/subsystem:console', '/out:'+entry+'.exe', *files], cwd=work, check=True)
            image = (work/(entry+'.exe')).read_bytes()
            pe, = struct.unpack_from('<I', image, 60)
            assert image[pe:pe+6] == b'PE\0\0L\1'
        assert b'api.dll\0' in image and b'api\0' in image
        print('PASS LLVM ar and dlltool maps, lld-link resolved both 32-bit PE clients')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--require-upstream', action='store_true')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    tools = bsd['llvm_tools']()
    if tools and not all((tools/name).is_file() for name in ('llvm-dlltool', 'lld-link')):
        tools = None
    if args.require_llvm and not tools:
        parser.error('LLVM_BIN must contain llvm-ar, llvm-nm, llvm-dlltool and lld-link')
    with tempfile.TemporaryDirectory(prefix='k64-ar-i386.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), tools, args.require_upstream)
