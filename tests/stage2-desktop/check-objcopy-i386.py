#!/usr/bin/env python3
"""Edit original i386 Clink COFF objects and rebuild both Windows linker members."""
import argparse
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
ar = runpy.run_path(str(HERE/'check-ar-i386.py'))
suite, bsd, ROOT, AR, RANLIB, windows = (ar[k] for k in ('suite', 'bsd', 'ROOT', 'AR', 'RANLIB', 'windows'))
coff = runpy.run_path(str(HERE/'check-objcopy-coff.py'))
COPY, STRIP, HEADER, SECTION = (coff[k] for k in ('COPY', 'STRIP', 'HEADER', 'SECTION'))
SYMBOL = ar['coff']['SYMBOL']
NEW = '_renamed_i386_function'


def sign_object():
    # Symbol zero is valid in COFF. Strip 128 intervening local names so
    # symbol 129 becomes 1 in both an R_RELBYTE and the ULEB128 table.
    text = SECTION.pack(b'.text', 0, 0, 8, 100, 108, 0, 1, 0, 0x60500020)
    sig = SECTION.pack(b'/4', 0, 0, 3, 118, 0, 0, 0, 0, 0x100800)
    data = bytes(8)+struct.pack('<IIH', 7, 129, 15)+b'\0\x81\x01'
    names = b'.llvm_addrsig\0'
    return (HEADER.pack(0x14c, 2, 0, 121, 130, 0, 0)+text+sig+data
            + SYMBOL.pack(b'_first', 0, 1, 0, 2, 0)
            + SYMBOL.pack(b'local', 0, 1, 0, 3, 0)*128
            + SYMBOL.pack(b'_last', 4, 1, 0, 2, 0)+struct.pack('<I', len(names)+4)+names)


def decode(data):
    cpu, n, _, pos, count, _, _ = HEADER.unpack_from(data)
    assert cpu == 0x14c
    strings = data[pos+18*count:]

    def name(raw):
        if raw.startswith(b'/'):
            off = int(raw[1:].rstrip(b'\0'))
        elif raw[:4] == bytes(4):
            off, = struct.unpack_from('<I', raw, 4)
        else:
            return raw.rstrip(b'\0').decode()
        return strings[off:strings.index(0, off)].decode()

    records, refs, sections, sig = {}, {}, {}, []
    i = 0
    while i < count:
        label, value, sec, _, kind, aux = SYMBOL.unpack_from(data, pos+18*i)
        records[i] = name(label)
        i += 1+aux
    assert i == count
    for i in range(n):
        s = SECTION.unpack_from(data, 20+40*i)
        title = name(s[0])
        payload = data[s[4]:s[4]+s[3]] if s[4] else b''
        sections[title] = payload
        if title == '.llvm_addrsig':
            k = shift = 0
            for b in payload:
                k |= (b & 127) << shift
                if b & 128:
                    shift += 7
                else:
                    sig.append(records[k])
                    shift = k = 0
            assert not shift
        if s[4] and s[7]:
            refs[title] = [(off, kind, records[k]) for off, k, kind in
                           struct.iter_unpack('<IIH', data[s[5]:s[5]+10*s[7]])]
    return sections, records, refs, sig


def check(work, kernel, llvm, upstream):
    manifest = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {key: manifest[key] for key in ('/PROGRAMS/OBJCOPY.BIN', '/PROGRAMS/STRIP.BIN',
                                           '/PROGRAMS/AR.BIN', '/PROGRAMS/RANLIB.BIN')}
    original = ar['original'](upstream)
    big = ar['i386'](coff['obj'](65537, True))
    broken = list(ar['fragile']())
    signed = sign_object()
    broken.extend([signed[:119]+v+signed[121:] for v in (b'\x82\x01', b'\x81\x80')])
    # An address-significance entry targeting a section auxiliary is invalid.
    bad = bytearray(original['b.obj'])
    for i in range(HEADER.unpack_from(bad)[1]):
        s = SECTION.unpack_from(bad, 20+40*i)
        if s[0].startswith(b'/') and s[3] == 1:
            bad[s[4]] = 1
            broken.append(bytes(bad))
            break
    inputs = {**original, 'wide.obj': big, 'sign.obj': signed,
              'abs.obj': ar['relocation'](20, 4, 0xffffffff),
              'flag': b'guard', 'pe.exe': coff['pe'](2, False),
              'native.obj': coff['obj'](4, False),
              'clang.obj': ar['clang'](b'int global32=2; int __stdcall copy(int a){return global32+a;}'),
              'imp.obj': ar['i386'](ar['coff']['short'](b'_copy@4', mode=3)),
              **{f'bad{i}.obj': data for i, data in enumerate(broken)}}
    if llvm:
        (work/'api.def').write_text('LIBRARY api.dll\nEXPORTS\napi\nvalue DATA\n')
        subprocess.run([llvm/'llvm-dlltool', '-m', 'i386', '-d', 'api.def', '-l', 'api.lib'],
                       cwd=work, check=True)
        inputs['api.lib'] = (work/'api.lib').read_bytes()
    for name, data in inputs.items():
        path = work/name
        path.write_bytes(data)
        extra['/'+name] = path
    cases = [
        (COPY+'--info', 0), (STRIP+'--info', 0), (COPY+'-F binary /flag /guard', 0),
        (COPY+'-F pe-i386 -R .data --rename-section .text=.code /b.obj /out.obj', 0),
        (STRIP+'-x -g -o /rel2.obj /rel.obj', 0),
        (STRIP+'-x -o /sig.obj /sign.obj', 0),
        (COPY+'-I pe-i386 -O binary -j .code /out.obj /bytes', 0),
        (COPY+'--target=pe-i386 /abs.obj /abs2.obj', 0),
        (STRIP+'-gFpe-i386 -o /slim.obj /wide.obj', 0),
        (STRIP+'-g -o /clean.obj /clang.obj', 0),
        (STRIP+'-s -o /bare.obj /rel.obj', 0),
        (AR+'--target=pe-i386 rcs /clink.lib /a.obj /b.obj /imp.obj', 0),
        (COPY+f'-F pe-i386 --redefine-sym _f={NEW} /clink.lib /edit.lib', 0),
        (STRIP+'-g -R .data --target pe-i386 -o /clean.lib /edit.lib', 0),
        (COPY+'/clean.lib /again.lib', 0), (RANLIB+'/again.lib', 0),
        (AR+'rcs /mix.a /b.obj /native.obj', 0),
        (COPY+f'-g --redefine-sym _f={NEW} /mix.a /out.a', 0),
        (COPY+'-Fpe-i386 /mix.a /guard', 1), (COPY+'-Fpe-x86-64 /a.obj /guard', 1),
        (COPY+'-Fpei-i386 /a.obj /guard', 1), (COPY+'-Fpe-i386 /pe.exe /guard', 1),
        (COPY+'-O pe-i386 /native.obj /guard', 1),
        (STRIP+'-N _f -o /guard /b.obj', 1),
        (COPY+'--redefine-sym _copy@4=_copy /clink.lib /guard', 1),
        *((STRIP+f'-g -o /guard /bad{i}.obj', 1) for i in range(len(broken))),
    ]
    if llvm:
        cases.append((STRIP+'-g -o /api2.lib /api.lib', 0))
    results = suite['run_batch'](work, kernel, extra, [cmd for cmd, _ in cases])
    for (cmd, expected), (status, log) in zip(cases, results, strict=True):
        assert status == expected and (status != 1 or log), (cmd, status, log[:250])
        if '--info' in cmd:
            assert b'pe-i386' in log
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert read('/guard') == inputs['flag']
    assert all(read('/'+name) == data for name, data in original.items())
    sections, _, refs, sig = decode(read('/out.obj'))
    base, _, prior, old_sig = decode(original['b.obj'])
    assert '.data' not in sections and sections['.code'] == base['.text'] == read('/bytes')
    assert refs['.code'] == prior['.text'] and sig == old_sig
    # The original Clink sample has no debug sections. The Clang-built
    # CI equivalent has CodeView relocations which -g must discard.
    before, _, relocations, significance = decode(original['rel.obj'])
    after, _, surviving, names = decode(read('/rel2.obj'))
    assert not any(name.startswith('.debug') for name in after)
    assert after['.text'] == before['.text'] and after['.data'] == before['.data']
    assert surviving == {k: v for k, v in relocations.items() if not k.startswith('.debug')}
    assert names == significance
    assert decode(read('/bare.obj'))[1:] == ({}, {}, [])
    sigbytes, records, rel, symbols = decode(read('/sig.obj'))
    assert sigbytes['.llvm_addrsig'] == b'\0\1' and symbols == ['_first', '_last']
    assert rel['.text'] == [(7, 15, '_last')] and records == {0: '_first', 1: '_last'}
    direct = read('/abs2.obj')
    at, = struct.unpack_from('<I', direct, 44)
    assert struct.unpack_from('<IIH', direct, at) == (4, 0xffffffff, 20)
    assert read('/slim.obj')[6:8] == b'L\1'
    coff['verify'](read('/slim.obj'), 65536, True, b'.data')
    sections, symbols, refs, sig = decode(read('/clean.obj'))
    assert not any(s.startswith('.debug') for s in sections)
    assert '_copy@4' in symbols.values() and refs['.text'][0][2] == '_global32'
    members, pairs = windows(read('/clean.lib'))
    assert windows(read('/again.lib')) == (members, pairs)
    assert sorted(pairs) == sorted([(NEW, 'a.obj'), ('_main', 'b.obj'),
                                    ('_copy@4', 'imp.obj'), ('__imp__copy@4', 'imp.obj')])
    assert dict(members)['imp.obj'] == inputs['imp.obj']
    _, _, refs, sig = decode(dict(members)['b.obj'])
    assert refs['.text'] == [(off, kind, NEW) for off, kind, _ in prior['.text']]
    assert sig == [NEW if s == '_f' else s for s in old_sig]
    mixed, labels = ar['inspect'](read('/out.a'))
    assert ('_main', 'b.obj') in labels and ('answer', 'native.obj') in labels
    assert decode(mixed[0][1])[2]['.text'] == refs['.text']
    assert mixed[1][1][:2] == b'd\x86'
    print(f'PASS {len(cases)} guest commands, i386 Clink, BigObj, CodeView, byte fixups and .llvm_addrsig')
    print('PASS Windows and mixed maps, archive imports, symbol renaming and failed update protection')
    if llvm:
        for name in ('out.obj', 'rel2.obj', 'clean.obj', 'clean.lib', 'api2.lib'):
            (work/name).write_bytes(read('/'+name))
            result = subprocess.run([llvm/'llvm-readobj', '--sections', '--symbols', '--relocations', name],
                                    cwd=work, capture_output=True, check=True)
            assert not result.stderr, result.stderr
        subprocess.run([llvm/'llvm-strip', '-g', '-o', 'ref.obj', 'clang.obj'], cwd=work, check=True)
        reports = [subprocess.check_output([llvm/'llvm-nm', '-g', name], cwd=work)
                   for name in ('ref.obj', 'clean.obj')]
        assert reports[0] == reports[1]
        (work/'call.obj').write_bytes(ar['clang'](
            b'__declspec(dllimport) int api(int); int start(void){return api(42);}'))
        for entry, files in [('main', ['clean.lib']), ('start', ['call.obj', 'api2.lib'])]:
            subprocess.run([llvm/'lld-link', '/machine:x86', '/nodefaultlib', '/entry:'+entry,
                            '/subsystem:console', '/out:'+entry+'.exe', *files], cwd=work, check=True)
            assert (work/(entry+'.exe')).read_bytes()[:2] == b'MZ'
        print('PASS LLVM readobj, strip, nm, lld-link static and import-library interoperability')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--require-upstream', action='store_true')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    tools = bsd['llvm_tools']()
    if tools and not all((tools/name).is_file() for name in ('llvm-readobj', 'llvm-strip', 'llvm-dlltool', 'lld-link')):
        tools = None
    if not tools and args.require_llvm:
        parser.error('set LLVM_BIN to a directory with the LLVM tools and lld-link')
    with tempfile.TemporaryDirectory(prefix='k64-objcopy-i386.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve(), tools, args.require_upstream)
