#!/usr/bin/env python3
"""Batch-convert mixed-size AMD64 archive members and run dependent KTCC clients."""
import argparse
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
wide = runpy.run_path(str(HERE/'check-objconv-bigobj.py'))
archive = runpy.run_path(str(HERE/'check-ar.py'))
ROOT, CONV, suite = (wide[k] for k in ('ROOT', 'CONV', 'suite'))
member, MAGIC = archive['member'], archive['MAGIC']
clink = wide['legacy']['clink']
# -lib sorts additions by member name. Place the definition before its
# dependent so the KTCC link also exercises a backward archive reference.
LONG = 'a_very_long_defined_data'
DEFS = {'source', 'absolute', 'common', 'realabs', 'realcom'}
NATIVE = '!/KOLIBRIOS/DEVELOP/UTILS/OBJCONV '
PATHS = ['a/unit.obj', './b/sub dir/unit.obj', 'shadow/unit.obj']
LIMIT = 'p/'+'x'*249+'.obj'


def bridge():
    # A normal COFF object refers to the second 64-bit integer in the
    # preceding BigObj. Keep the odd-size padding outside the payload.
    sym = clink['SYM']
    return clink['standard'](struct.pack('<Q', 8), [
        sym.pack(b'bridge', 0, 1, 0, 2, 0), sym.pack(b'source', 0, 0, 0, 2, 0)
    ], [(0, 1, 1)])+b'\0'


def windows(data):
    # Check both the BE address map and the sorted LE linker member.
    pos, records, maps, table = 8, {}, [], b''
    assert data[:8]==MAGIC
    while pos<len(data):
        raw = data[pos:pos+60]
        assert pos%2==0 and raw[58:]==b'\x60\n'
        key, size = raw[:16].decode().strip(), int(raw[48:58])
        item = data[pos+60:pos+60+size]
        assert len(item)==size
        if key=='/':
            maps.append(item)
        elif key=='//':
            assert not table
            table = item
        else:
            if key.startswith('/'):
                off = int(key[1:])
                assert off==0 or table[off-1]==0
                key = table[off:table.index(b'\0', off)].decode()
            else:
                assert key.endswith('/')
                key = key[:-1]
            records[pos]=(key, item)
        pos+=60+size
        if size&1:
            assert data[pos:pos+1]==b'\n'
            pos+=1
    assert pos==len(data) and len(maps)==2
    first, second = maps
    n, = struct.unpack_from('>I', first)
    names = first[4+4*n:].split(b'\0')
    assert len(names)==n+1 and names[-1]==b''
    offsets = struct.unpack_from(f'>{n}I', first, 4)
    unsorted = [(name.decode(), records[off][0]) for name, off in zip(names[:-1], offsets, strict=True)]
    m, = struct.unpack_from('<I', second)
    assert m==len(records) and struct.unpack_from(f'<{m}I', second, 4)==tuple(records)
    assert struct.unpack_from('<I', second, 4+4*m)==(n,)
    owners = struct.unpack_from(f'<{n}H', second, 8+4*m)
    assert all(1<=i<=m for i in owners)
    names = second[8+4*m+2*n:].split(b'\0')
    assert len(names)==n+1 and names[-1]==b''
    files = list(records.values())
    pairs = [(name.decode(), files[i-1][0]) for name, i in zip(names[:-1], owners, strict=True)]
    assert pairs==sorted(unsorted, key=lambda pair: pair[0])
    return files, pairs


def bsd(owner_delta=0, order='>'):
    # The ranlib offset points to the member header, before the padded
    # inline name. Its string table includes alignment bytes.
    name = b'__.SYMDEF_64 SORTED\0'
    inline = b'folder/'+LONG.encode()+b'.obj\0\0'
    pos = 8+60+len(name)+40
    table = struct.pack(order+'QQQQ8s', 16, 0, pos+owner_delta, 8, b'bridge')
    return (MAGIC+member('#1/'+str(len(name)), name+table)
            +member('#1/'+str(len(inline)), inline+bridge()))


def paths(inputs, cases):
    # Aligned, no-argument AMD64 functions are suitable for both ABIs.
    # The first provider references an earlier member, while the second
    # definition is dormant. A wrong index changes the final machine code.
    def obj(name, ref=None, value=42):
        sym = clink['SYM']
        symbols = [sym.pack(name, 0, 1, 32, 2, 0)]
        if ref:
            symbols.append(sym.pack(ref, 0, 0, 32, 2, 0))
            code = b'\xe8'+bytes(4)+b'\xc3'
        else:
            code = b'\xb8'+struct.pack('<I', value)+b'\xc3'
        return clink['standard'](code.ljust(16, b'\x90'), symbols, [(1, 1, 4)] if ref else [],
                                 b'.text', clink['CODE'])

    leaf, need = obj(b'leaf'), obj(b'need', b'leaf')
    a, b, c = PATHS
    inputs.update({
        a: leaf, b[2:]: need, c: obj(b'need', value=0), 'unit.obj': b'untouched',
        'root.obj': obj(b'start', b'need'),
        'caller.c': b'extern int need(void); int main(void){return need();}',
        'repeat.lib': MAGIC+member('dup/x.obj/', leaf)+member('dup/x.obj/', need),
        'dotted.lib': MAGIC+member('v1.2/x.y.obj/', leaf)+member('v1.2/query/', need),
        'limit.lib': MAGIC+member('//', LIMIT.encode()+b'/\n\n')+member('/0', leaf),
        'bsdle.lib': bsd(order='<'),
    })
    link = '!/SYS/DEVELOP/CLINK -v --no-undefined /root.obj '
    cases.extend([
        (f'!/SYS/DEVELOP/AR rPc /chain.lib {a} "{b}" {c}', 0),
        ('!/SYS/DEVELOP/OBJCOPY --redefine-sym leaf=base /chain.lib /path.lib', 0),
        (NATIVE+'-felf64 /path.lib /path.a', 0),
        (NATIVE+'-fcoff64 /path.a /round.lib', 0),
        (NATIVE+'-felf64 /round.lib /back.a', 0),
        ('/caller.c /back.a -o /caller.bin', 0),
        (link+'/round.lib -o /merged.obj', 0),
        (NATIVE+'-dh /round.lib', 0),
        (NATIVE+f'"-lx:{b}:/selected.obj" /round.lib', 0),
        (NATIVE+f'-ld:{c} /round.lib /less.lib', 0),
        (NATIVE+'-la:/root.obj:new/root.obj /less.lib /added.lib', 0),
        (NATIVE+'-lx /round.lib', None),
        (NATIVE+'-lx:a/unit.obj:/some/../ROUND.LIB /round.lib', None),
        (NATIVE+'-lx:a/unit.obj:/guard.a -lx:shadow/unit.obj:/./GUARD.A /round.lib', None),
        (NATIVE+'-felf64 /repeat.lib /rep.a', 0),
        (NATIVE+'-fcoff64 /rep.a /rep.lib', 0),
        (link+'/rep.lib -o /twice.obj', 0),
        (NATIVE+'-felf64 /dotted.lib /dotted.a', 0),
        (NATIVE+'-lx:v1.2/query /dotted.lib', 0),
        (NATIVE+'-felf64 /limit.lib /limit.a', 0),
        (NATIVE+'-fcoff64 /limit.a /long.lib', 0),
        (NATIVE+'-felf64 /bsdle.lib /bsdle.a', 0),
        (NATIVE+'-la:/root.obj:../invalid.obj /less.lib /guard.a', None),
    ])


def verify_paths(work, read, llvm, logs):
    for path in ('/path.a', '/round.lib', '/back.a'):
        data = read(path)
        coff = path.endswith('.lib')
        files, pairs = (windows if coff else archive['inspect'])(data)
        names = PATHS if coff else [f[:-2] for f in PATHS]
        assert [f for f, _ in files] == names
        assert pairs == list(zip(['base', 'need', 'need'], names))
        if coff:
            assert read('/selected.obj') == files[1][1]
            assert all(('Member '+n).encode() in logs[NATIVE+'-dh /round.lib'] for n in names)
            assert (PATHS[1]+' and '+PATHS[2]).encode() in logs[NATIVE+'-fcoff64 /path.a /round.lib']
        if llvm:
            out = work/path[1:]
            out.write_bytes(data)
            assert subprocess.check_output([llvm/'llvm-ar', 't', out]).decode().splitlines() == names
            armap = subprocess.check_output([llvm/'llvm-nm', '--print-armap', out])
            for sym, name in pairs:
                assert f'{sym} in {name}'.encode() in armap
    for path, expected in (('/less.lib', PATHS[:2]), ('/added.lib', PATHS[:2]+['new/root.obj']),
                           ('/rep.lib', ['dup/x.obj']*2)):
        files, _ = windows(read(path))
        assert [name for name, _ in files] == expected
    assert read('/caller.bin').startswith(b'K64APP01')
    assert b'member v1.2/query to file query\n' in logs[NATIVE+'-lx:v1.2/query /dotted.lib']
    assert windows(read('/long.lib'))[1] == [('leaf', LIMIT)]
    assert read('/unit.obj') == b'untouched' and read('/query') == read('/b/sub dir/unit.obj')
    for path, names in (('/rep.a', ['dup/x.o']*2), ('/dotted.a', ['v1.2/x.y.o', 'v1.2/query.o'])):
        files, _ = archive['inspect'](read(path))
        assert [n for n, _ in files] == names
    print('PASS AR P, OBJCOPY, ELF64/COFF archive round trips, KTCC and CLINK, exact member editing')


def thin_cases(work, inputs, cases, llvm):
    proxy = clink['thin_fixture']
    a, b, c = (n.removeprefix('./') for n in PATHS)
    refs = [('../'+n, '') for n in (a, b, c)]
    # Ignore the stale file sizes and index spellings. Check offsets
    # against the thin headers, then index the current object bytes.
    inputs['libs/wide.a'] = proxy(refs, [('old', 1)], wide=True)
    inputs['self.a'] = proxy([('./sELf.a', '')])
    inputs['malformed.obj'] = bytes(80)
    link = '!/SYS/DEVELOP/CLINK --no-undefined /root.obj '
    ar = '!/SYS/DEVELOP/AR '
    cases.extend([
        (ar+f'rcsTP /libs/coff.a {a} "{b}" {c}', 0),
        (NATIVE+'-dh /libs/coff.a', 0),
        (NATIVE+'-felf64 -nr:leaf:base /libs/coff.a /fromthin.a', 0),
        ('/caller.c /fromthin.a -o /stand.bin', 0),
        (NATIVE+'-fcoff64 /fromthin.a /fromthin.lib', 0),
        (link+'/fromthin.lib -o /fromthin.obj', 0),
        (NATIVE+'-felf64 /libs/wide.a /oldmap.a', 0),
        (NATIVE+f'-felf64 /{a} /a/unit.o', 0),
        (NATIVE+f'-felf64 "/{b}" "/b/sub dir/unit.o"', 0),
        (ar+'rcSTP /libs/elf.a /a/unit.o "b/sub dir/unit.o"', 0),
        (NATIVE+'-fcoff64 /libs/elf.a /converted.lib', 0),
        (link+'/converted.lib -o /thinelf.obj', 0),
        (ar+'rcTP /libs/nested.a /path.a', 0),
        (NATIVE+'-fcoff64 /libs/nested.a /inner.lib', 0),
        (link+'/inner.lib -o /nested.obj', 0),
        (ar+'qcTP /libs/dup.a /repeat.lib', 0),
        (NATIVE+'-felf64 /libs/dup.a /thindup.a', 0),
        (ar+'rcTP /libs/wrapped.a /direct.lib', 0),
        (NATIVE+'-felf64 -nr:linkptr:exposed /libs/wrapped.a /thinhigh.a', 0),
        (NATIVE+'-lx:a/unit.obj:/direct.obj /libs/coff.a', 0),
        (NATIVE+'-lx /libs/coff.a', None),
        (NATIVE+'-lx:a/unit.obj:/guard.a -lx:shadow/unit.obj:/a/./UNIT.OBJ /libs/coff.a', None),
        (NATIVE+'-felf64 /libs/coff.a /libs/../SHADOW/unit.obj', None),
        (NATIVE+'-felf64 /libs/coff.a /libs/./COFF.A', None),
        (NATIVE+'-fcoff64 /libs/nested.a /./PATH.A', None),
        (NATIVE+'-felf64 /self.a /guard.a', None),
    ])
    if llvm:
        (work/'libs').mkdir()
        for name in (a, b, c):
            source = work/name
            source.parent.mkdir(parents=True, exist_ok=True)
            source.write_bytes(inputs[name])
        subprocess.run([llvm/'llvm-ar', '--format=gnu', 'rcsT', 'libs/host.a', a, b, c],
                       cwd=work, check=True)
        host = (work/'libs/host.a').read_bytes()
        assert host.startswith(b'!<thin>\n') and b'../a/unit.obj/\n' in host
        inputs['libs/host.a'] = host
        cases.append((NATIVE+'-felf64 /libs/host.a /host.a', 0))
    invalid = [
        proxy([(a, ''), ('absent.obj', '')]), proxy([('malformed.obj', '')]),
        proxy([('a/unit.obj', ':8')]), proxy([('path.a', ':8')]),
        proxy([('path.a', ':70')]), proxy([('libs/nested.a', ':8')]),
        proxy([('path.a', ':9')]), proxy([('path.a', ':')]),
        proxy([(a, '')], [('leaf', 2)]), proxy([('../above.obj', '')]),
        proxy([(a, '')]).replace(b'/0 ', b'/1 '), proxy([(a, '')])[:-1],
        b'!<thin>\n'+member('inline.obj/', inputs[a]),
    ]
    for i, raw in enumerate(invalid):
        inputs[f'proxy{i}.a'] = raw
        cases.append((NATIVE+f'-felf64 /proxy{i}.a /guard.a', None))


def verify_thin(work, inputs, read, llvm, logs):
    labels = [n.removeprefix('./') for n in PATHS]
    dump = logs[NATIVE+'-dh /libs/coff.a']
    assert b'GNU thin archive: /libs/coff.a' in dump and b'Symbol index 1, "/"' in dump
    for name in labels:
        assert read('/'+name) == inputs[name]
        assert ('Member '+name).encode() in dump
    assert read('/direct.obj') == inputs[labels[0]]
    assert read('/libs/coff.a').startswith(b'!<thin>\n')
    assert read('/stand.bin').startswith(b'K64APP01')
    for path, base in (('/fromthin.a', 'base'), ('/oldmap.a', 'leaf'), ('/host.a', 'leaf')):
        if path=='/host.a' and not llvm:
            continue
        files, symbols = archive['inspect'](read(path))
        names = [n[:-2] for n in labels]
        assert [n for n, _ in files] == names
        assert symbols == list(zip([base, 'need', 'need'], names)), symbols
    for path, names, keys in (('/fromthin.lib', labels, ['base','need','need']),
                              ('/converted.lib', labels[:2], ['leaf','need']),
                              ('/inner.lib', PATHS, ['base','need','need'])):
        files, pairs = windows(read(path))
        assert [n for n, _ in files] == names and pairs == list(zip(keys, names))
    assert archive['inspect'](read('/thinhigh.a')) == archive['inspect'](read('/lib/libone.a'))
    assert archive['inspect'](read('/thindup.a')) == archive['inspect'](read('/rep.a'))
    if llvm and (llvm/'lld-link').is_file():
        clink['compare_text'](work, read, ('merged', 'twice', 'fromthin', 'thinelf', 'nested'),
                              llvm/'lld-link')
    print('PASS thin AMD64/ELF64 materialization, nested archives, changed sizes and protected external files')


def broken():
    obj = bridge()
    record = member('bridge.obj/', obj)
    tail = MAGIC+record
    yield tail[:-1]
    yield tail[:-1]+b'!'
    yield tail[:66]+b'??'+tail[68:]
    yield tail[:56]+b'9999999999'+tail[66:]
    yield tail+member('short.obj/', b'bad')
    yield tail+member('imp.obj/', wide['coff']['short'](b'imported'))
    yield tail+member('index.obj/', bytes.fromhex('0000ffff02006486')+bytes(36)+struct.pack('<III', 65536, 0, 0))
    yield MAGIC+member('//', b'bad_name.obj')+member('/0', obj)
    yield MAGIC+member('//', b'one.obj/\n')+member('/1', obj)
    yield MAGIC+member('#1/999', obj)
    yield bsd(owner_delta=1)
    yield bsd(owner_delta=1 << 32, order='<')
    for name in (b'/absolute', b'a//b', b'a/../b', b'a/.', b'k:/x', b'a\\b', b'a/\x7f',
                 b'./hidden./a', b'bad /file', b'a/' + b'x'*254):
        yield MAGIC+member('#1/'+str(len(name)), name+obj)
    # Unused names and offsets into padding must also be rejected.
    yield MAGIC+member('//', b'ok/a/\n../bad/\n')+member('/0', obj)
    yield MAGIC+member('//', b'ok/a/\n\n')+member('/6', obj)
    # The input name fits but the .o suffix would exceed the 255 byte limit.
    yield MAGIC+member('//', b'a/'+b'x'*253+b'/\n')+member('/0', obj)
    yield MAGIC+member('/', struct.pack('>II', 1, 9)+b'code\0')+record
    # The second linker member names a nonexistent member number.
    first = member('/', struct.pack('>I', 0))
    bad = struct.pack('<IIIH', 1, 8+len(first)+60+16, 1, 2)+b'a\0'
    yield MAGIC+first+member('/', bad)+record
    bad = bytearray(wide['synthetic'](32768))
    struct.pack_into('<I', bad, 56+40*32768+48+4, 1)  # relocation targets AUX record
    yield tail+member('late.obj/', bad)


def verify(work, read, llvm, source):
    files, pairs = windows(read('/direct.lib'))
    assert files==[(LONG+'.obj', source), ('bridge.obj', bridge())]
    assert pairs==sorted([(k, LONG+'.obj') for k in DEFS|{'linkptr'}]+[('bridge', 'bridge.obj')])
    for name in ('map64', 'bsd', 'bsdle'):
        files, pairs = archive['inspect'](read('/'+name+'.a'))
        prefix = '' if name=='map64' else 'folder/'
        assert len(files)==1 and pairs==[('bridge', prefix+LONG+'.o')]
    for name in ('lib/libone.a', 'two.lib', 'lib/libthree.a'):
        data = read('/'+name)
        coff = name.endswith('lib')
        suffix = '.obj' if coff else '.o'
        files, pairs = (windows if coff else archive['inspect'])(data)
        assert [key for key, _ in files]==[LONG+suffix, 'bridge'+suffix]
        assert sorted(pairs)==sorted([(k, LONG+suffix) for k in DEFS|{'exposed'}]+[('bridge', 'bridge'+suffix)]), pairs
        if coff:
            assert wide['BIG'].unpack_from(files[0][1])[6]==65537
        else:
            sections, _, symbols, rels = wide['inspect'](files[0][1])
            assert symbols['exposed'][1]==sections['.refs'][0]>65535
            assert rels['.rela.refs'][0]==(0, 'source', 1, 8)
        if llvm:
            path = work/Path(name).name
            path.write_bytes(data)
            listing = subprocess.check_output([llvm/'llvm-ar', 't', path]).decode().splitlines()
            assert listing==[item[0] for item in files]
            result = subprocess.run([llvm/'llvm-nm', '--print-armap', '--extern-only', path],
                                    capture_output=True, check=True)
            assert not result.stderr and ('source in '+LONG+suffix).encode() in result.stdout
            assert ('bridge in bridge'+suffix).encode() in result.stdout
    if llvm:
        print('PASS LLVM archive listings and public symbol indices for GNU and COFF')
    print('PASS BigObj and ordinary COFF members, byte-exact insertion, long names and both Windows indexes')


def check(work, bin_dir, require):
    llvm = runpy.run_path(str(HERE/'check-objcopy-bsd.py'))['llvm_tools']()
    if require and not llvm:
        raise RuntimeError('LLVM tools not found')
    manifest = fixture_manifest(suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {'/PROGRAMS/OBJCONV.BIN': manifest['/PROGRAMS/OBJCONV.BIN']}
    for path in ('/KOLIBRIOS/DEVELOP/UTILS/OBJCONV', '/SYS/DEVELOP/AR',
                 '/SYS/DEVELOP/OBJCOPY', '/SYS/DEVELOP/CLINK'):
        extra[path] = manifest[path]
    source = wide['synthetic'](65537)
    label = (LONG+'.obj').encode()
    longtable = member('//', label+b'/\n')
    address = 8+60+24+len(longtable)
    directory = member('/SYM64/', struct.pack('>QQ', 1, address)+b'bridge\0\0')
    inputs = {LONG+'.obj': source, 'bridge.obj': bridge(), 'guard.a': b'original',
              'map64.lib': MAGIC+directory+longtable+member('/0', bridge()),
              'bsd.lib': bsd(),
              'main.c': b'extern long long *bridge; int main(void){return *bridge;}'}
    cases = [
        (CONV+f'-fcoff64 -lib /direct.lib /{LONG}.obj /bridge.obj', 0),
        (CONV+'-felf64 -nr:linkptr:exposed /direct.lib /lib/libone.a', 0),
        ('/main.c -L/lib -lone -o /first.bin', 0), ('!/first.bin', 42),
        (CONV+'-fcoff64 /lib/libone.a /two.lib', 0),
        (CONV+'-felf64 /two.lib /lib/libthree.a', 0),
        ('/main.c -L/lib -lthree -o /third.bin', 0), ('!/third.bin', 42),
        (CONV+'-felf64 /map64.lib /map64.a', 0),
        (CONV+'-felf64 /bsd.lib /bsd.a', 0),
    ]
    paths(inputs, cases)
    thin_cases(work, inputs, cases, llvm)
    for i, bad in enumerate(broken()):
        inputs[f'bad{i}.lib'] = bad
        cases.append((CONV+f'-felf64 /bad{i}.lib /guard.a', None))
    for i, (name, data) in enumerate(inputs.items()):
        path = work/f'source-{i}'
        path.write_bytes(data)
        extra['/'+name] = path
    extra['/LIB/KEEP'] = extra['/guard.a']
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _ in cases], memory=512, disk_mib=96)
    for (cmd, expected), (status, log) in zip(cases, results, strict=True):
        ok = status and b'Error ' in log if expected is None else status==expected
        assert ok, (cmd, status, log[:400])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert read('/guard.a')==b'original' and read('/'+LONG+'.obj')==source
    logs = {cmd: log for (cmd, _), (_, log) in zip(cases, results, strict=True)}
    verify_paths(work, read, llvm, logs)
    verify_thin(work, inputs, read, llvm, logs)
    print('PASS Objconv LIB to GNU ar to LIB to GNU ar, KTCC lazy cross-member links and execution')
    print(f'PASS {sum(expected is None for _, expected in cases)} invalid archives and operations rejected without replacing output')
    verify(work, read, llvm, source)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-objconv-archive.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.require_llvm)
