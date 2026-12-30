#!/usr/bin/env python3
"""Insert COFF symbols in K64 and link the resulting SDK libsound alias with LLD."""
import argparse
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
sound = runpy.run_path(str(HERE/'check-objcopy-sound.py'))
suite, ROOT, AR, COPY, STRIP, bsd, ar, coff = (
    sound[k] for k in ('suite', 'ROOT', 'AR', 'COPY', 'STRIP', 'bsd', 'ar', 'coff'))
obj = coff['coff']


def records(data):
    """Return real table positions, including auxiliary slots in the numbering."""
    big = data[:4] == b'\0\0\xff\xff'
    fmt = struct.Struct('<8sIIHBB' if big else '<8sIHHBB')
    at, count = struct.unpack_from('<II', data, 48 if big else 8)
    strings = data[at+count*fmt.size:]
    assert struct.unpack_from('<I', strings)[0] == len(strings)
    i, result = 0, {}
    while i < count:
        pos = at+i*fmt.size
        name, value, sec, kind, storage, aux = fmt.unpack_from(data, pos)
        if name[:4] == bytes(4):
            off, = struct.unpack_from('<I', name, 4)
            assert 4 <= off < len(strings)
            name = strings[off:strings.index(0, off)]
        result[name.rstrip(b'\0').decode()] = (i, value, sec, kind, storage,
                                               data[pos+fmt.size:pos+fmt.size*(1+aux)])
        i += 1+aux
    assert i == count
    return result


def linked_text(llvm, work, symbol, library):
    sound['assemble'](work, 'client.obj', f"""format MS COFF
section '.text' code readable executable align 16
public _start
extrn {symbol}
_start: call {symbol}
ret
""")
    subprocess.run([llvm/'lld-link', '/machine:x86', '/entry:start', '/subsystem:console',
                    '/nodefaultlib', '/safeseh:no', '/fixed', '/out:client.exe',
                    'client.obj', 'init.o', library], cwd=work, check=True)
    data = (work/'client.exe').read_bytes()
    header = struct.unpack_from('<I', data, 60)[0]+4
    _, n, _, _, _, opt, _ = coff['HEADER'].unpack_from(data, header)
    for i in range(n):
        name, size, _, _, at, *_ = obj['SECTION'].unpack_from(data, header+20+opt+i*40)
        if name.rstrip(b'\0') == b'.text':
            assert size
            return data[at:at+size]
    raise AssertionError('missing linked .text')


def check(work, bin_dir, llvm, upstream, tools):
    manifest = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {k: manifest[k] for k in ('/PROGRAMS/OBJCOPY.BIN', '/PROGRAMS/STRIP.BIN', '/PROGRAMS/AR.BIN')}
    if tools:
        for name in ('objcopy.bin', 'strip.bin'):
            extra['/PROGRAMS/'+name.upper()] = tools/name
    _, sources = sound['sound'](work, upstream)
    offset = records(sources['setbuf.o'])['_PlayBuffer@8'][1]
    alias = f'--add-symbol _play_alias=.text:{offset},global,function,before=_PlayBuffer@8 '
    signed = coff['sign_object']()
    big = obj['obj'](65537, True)
    inputs = {'init.o': sources['init.o'], 'setbuf.o': sources['setbuf.o'],
              'big64.obj': big, 'big32.obj': ar['i386'](big), 'small.obj': obj['obj'](5, False),
              'sign.obj': signed[:118]+b'\x00\x7f\x01'+signed[121:],
              'pe.exe': obj['pe'](2, False), 'keep': b'unchanged',
              'imp.obj': ar['i386'](ar['coff']['short'](b'_copy@4', mode=3))}
    for name, data in inputs.items():
        path = work/name
        path.write_bytes(data)
        extra['/'+name] = path
    cases = [
        (AR+'--target=pe-i386 rcs /sdk.lib /setbuf.o', 0),
        (COPY+alias+'/sdk.lib /out.lib', 0),
        (COPY+f'--add-symbol _maybe=.text:{offset},weak,function /setbuf.o /weak.obj', 0),
        (AR+'rcs /sdk.a /init.o /setbuf.o', 0),
        (COPY+'--add-symbol _shared=.text:0,global,function --add-symbol tmp=.text:1,local /sdk.a /out.a', 0),
        (COPY+'--add-symbol marker=1,before=_first /sign.obj /sign2.obj', 0),
        (COPY+'--long-section-names=disable --rename-section .data=.longname --add-symbol end=.longnam:8 /small.obj /short.obj', 0),
        (STRIP+'-s -o /bare.obj /setbuf.o', 0),
        (COPY+'--add-symbol min=-2147483648 --add-symbol max=0xffffffff /bare.obj /abs.obj', 0),
        (AR+'--target=pe-i386 rcs /imp.lib /setbuf.o /imp.obj', 0),
    ]
    for key in ('small', 'big32', 'big64'):
        cases.append((COPY+'-g --prefix-symbols p_ --rename-section .data=.longname --prefix-sections a '
                      '--add-symbol alias=a.longname:2,weak,object,before=weak '
                      f'--add-symbol fixed=3,global,before=.file /{key}.obj /{key}.out', 0))
    bad = ['x=0x100000000', 'x=-2147483649', 'x=0xffffffffffffffff', 'x=.data:9', 'x=.fill:0',
           'x=.missing:0', 'x=1,before=missing', 'answer=0', '.data=0', 'x=0 --redefine-sym answer=x',
           'x=0,weak --add-symbol .weak.x=1', 'x=.data:0 -R .data', 'x=0 -O binary']
    cases.extend((COPY+'--add-symbol '+spec+' /small.obj /keep', 1) for spec in bad)
    cases.extend((COPY+'--add-symbol label=0 /'+name+' /keep', 1) for name in ('pe.exe', 'imp.lib'))
    cases.append((COPY+'--add-symbol x=0,before=_InitSound@4 /sdk.a /keep', 1))
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _ in cases], memory=256, disk_mib=64)
    for (cmd, expected), (status, log) in zip(cases, results, strict=True):
        assert status == expected, (cmd, expected, status, log[:500])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert read('/keep') == b'unchanged'
    for key, sec in [('small', 4), ('big32', 65536), ('big64', 65536)]:
        data = read('/'+key+'.out')
        head = 20 if key == 'small' else 56
        r = records(data)
        assert r['fixed'] == (0, 3, 0xffff if head == 20 else 0xffffffff, 0, 2, b'')
        assert r['alias'][:5] == (5, 0, 0, 0, 105)
        assert struct.unpack_from('<II', r['alias'][-1]) == (7, 3)
        assert r['.weak.alias'] == (7, 2, sec, 0, 3, b'')
        assert r['p_weak'][0] == 8 and struct.unpack_from('<II', r['p_weak'][-1]) == (10, 3)
        assert r['p_answer'][0] == 10
        meta = obj['SECTION'].unpack_from(data, head)
        assert struct.unpack_from('<IIH', data, meta[5]) == (0, 10, 1)
        aux = r['p_.meta'][-1]
        assert struct.unpack_from('<HBBH', aux, 12) == (sec & 65535, 5, 0, sec >> 16)
    assert records(read('/short.obj'))['end'][1:3] == (8, 5)
    flat = records(read('/abs.obj'))
    assert flat == {'min': (0, 0x80000000, 65535, 0, 2, b''), 'max': (1, 0xffffffff, 65535, 0, 2, b'')}
    sections, symbols, refs, sig = coff['decode'](read('/sign2.obj'))
    assert sections['.llvm_addrsig'] == b'\x01\x80\x01\x02'
    assert sig == ['_first', 'local', 'local'] and symbols[130] == '_last'
    assert refs['.text'] == [(7, 15, '_last')]
    print('PASS i386 and AMD64 COFF/BigObj definitions, COMDAT, weak aliases and growing ULEB128 references')
    members, exports = ar['inspect'](read('/out.a'))
    assert [name for sym, name in exports if sym == '_shared'] == ['init.o', 'setbuf.o']
    assert all(sym != 'tmp' for sym, name in exports)
    for name, data in members:
        assert records(data)['tmp'][1:5] == (1, 1, 0, 3)
        assert coff['decode'](data)[2] == coff['decode'](inputs[name])[2]
    members, exports = ar['windows'](read('/out.lib'))
    assert ('_play_alias', 'setbuf.o') in exports
    play = records(dict(members)['setbuf.o'])
    assert play['_play_alias'][1:] == (offset, 1, 0x20, 2, b'')
    assert play['_play_alias'][0]+1 == play['_PlayBuffer@8'][0]
    print(f'PASS GNU and Windows archive indices and {len(bad)+3} rejected edits with intact destination')
    if llvm:
        for name in ('out.lib', 'weak.obj', 'big32.out', 'big64.out', 'sign2.obj'):
            (work/name).write_bytes(read('/'+name))
            result = subprocess.run([llvm/'llvm-readobj', '--symbols', '--relocations', name],
                                    cwd=work, check=True, capture_output=True)
            assert not result.stderr, result.stderr[:300]
        expected = linked_text(llvm, work, '_PlayBuffer@8', 'setbuf.o')
        assert linked_text(llvm, work, '_play_alias', 'out.lib') == expected
        assert linked_text(llvm, work, '_maybe', 'weak.obj') == expected
        print('PASS LLD emits identical .text for original SDK entry, indexed alias and weak fallback')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--tools', type=Path, help='directory containing private objcopy.bin and strip.bin')
    parser.add_argument('--require-upstream', action='store_true')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    llvm = bsd['llvm_tools']()
    if llvm and not all((llvm/k).is_file() for k in ('llvm-readobj', 'lld-link')):
        llvm = None
    if args.require_llvm and not llvm:
        parser.error('llvm-readobj and lld-link required')
    with tempfile.TemporaryDirectory(prefix='k64-objcopy-coff-symbol.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), llvm, args.require_upstream,
              args.tools.resolve() if args.tools else None)
