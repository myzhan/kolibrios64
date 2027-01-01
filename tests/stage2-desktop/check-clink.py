#!/usr/bin/env python3
"""Exercise Clink's AMD64 standard and BigObj links on a private guest disk."""
import argparse
import os
from pathlib import Path
import runpy
import shutil
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
coff = runpy.run_path(str(HERE/'check-ar-coff.py'))
ROOT = suite['ROOT']
HEADER, SECTION, SYM, BIG, UUID = (coff[k] for k in ('HEADER', 'SECTION', 'SYMBOL', 'BIG_SYMBOL', 'BIG_UUID'))
DATA = 0xc0100040
CODE = 0x60100020
SIZE = 9*1024*1024+17
LINK = '!/programs/clink.bin '


def standard(payload, symbols, relocations=(), section=b'.data', flags=DATA):
    rel = b''.join(struct.pack('<IIH', *r) for r in relocations)
    h = HEADER.pack(0x8664, 1, 41, 60+len(payload)+len(rel), len(symbols), 0, 0)
    sec = SECTION.pack(section, 0, 0, len(payload), 60, 60+len(payload) if rel else 0,
                       0, len(relocations), 0, flags)
    return h+sec+payload+rel+b''.join(symbols)+struct.pack('<I', 4)


def large():
    # Force both the pre-link and post-link relocation target above 65535.
    records = [SYM.pack(b'private', 0, 1, 0, 3, 0)]
    records.extend(SYM.pack(f's{i:06x}'.encode(), i, 1, 0, 2, 0) for i in range(1, 65537))
    data = b'first'+bytes(SIZE-9)+b'last'
    return standard(data, records, [(8, 65536, 1), (24, 0, 1)])


def bigobj(with_lines=False):
    # A surviving 32-bit associative COMDAT edge and a forward weak alias.
    count = 65536
    first = 56+40*count
    records = [
        BIG.pack(b'.meta', 0, 1, 0, 3, 1), struct.pack('<12xHBBH2x', 0, 5, 0, 1),
        BIG.pack(b'weakref', 0, 0, 0, 105, 1), struct.pack('<II12x', 6, 3),
        BIG.pack(b'.text', 0, count, 0, 3, 1), struct.pack('<I8xHBBH2x', 1, 0, 2, 0, 1),
        BIG.pack(b'high', 0, count, 32, 2, 0), BIG.pack(b'abs', 17, -1, 0, 2, 0),
    ]
    lines = struct.pack('<IHIH', 6, 0, 0, 42) if with_lines else b''
    if lines:
        records[5] = struct.pack('<I2xH4xHBBH2x', 1, 2, 0, 2, 0, 1)
    h = struct.pack('<HHHHI16s16xIII', 0, 65535, 2, 0x8664, 72, UUID,
                    count, first+2+len(lines), len(records))
    sections = [SECTION.pack(b'.meta', 0, 0, 1, first, 0, 0, 0, 0, DATA|0x1000)]
    sections.extend(SECTION.pack(f'.p${i:05x}'.encode(), 0, 0, 0, 0, 0, 0, 0, 0, DATA)
                    for i in range(1, count-1))
    sections.append(SECTION.pack(b'.text', 0, 0, 1, first+1, 0, first+2 if lines else 0,
                                 0, len(lines)//6, CODE|0x1000))
    return h+b''.join(sections)+b'A\xc3'+lines+b''.join(records)+struct.pack('<I', 4)


def verify_large(obj, original):
    machine, sections, stamp, sym, count, _, _ = HEADER.unpack_from(obj)
    assert (machine, sections, stamp, count) == (0x8664, 1, 41, 65538)
    sec = SECTION.unpack_from(obj, 20)
    assert sec[3] == SIZE+16 and sec[7] == 4
    assert obj[sec[4]:sec[4]+16] == bytes(16)
    assert obj[sec[4]+16:sec[4]+16+SIZE] == original[60:60+SIZE]
    assert list(struct.iter_unpack('<IIH', obj[sec[5]:sec[5]+40])) == [
        (0, 65537, 1), (8, 0, 1), (24, 65537, 1), (40, 1, 1)]
    assert SYM.unpack_from(obj, sym+65537*18)[0:3] == (b's010000\0', 65536+16, 1)
    table = sym+18*count
    assert table+struct.unpack_from('<I', obj, table)[0] == len(obj)
    for i, (name, offset) in enumerate(((b'private@/start.obj', 0), (b'private@/huge.obj', 16))):
        raw, value, sec, _, storage, _ = SYM.unpack_from(obj, sym+18*i)
        pos = table+struct.unpack_from('<I', raw, 4)[0]
        assert obj[pos:obj.index(0, pos)] == name
        assert (value, sec, storage) == (offset, 1, 3)


def verify_big(obj):
    head = struct.unpack_from('<HHHHI16s16xIII', obj)
    assert head[:7] == (0, 65535, 2, 0x8664, 72, UUID, 65537)
    sym, count = head[7:]
    assert (count, len(obj)) == (9, sym+9*20+4)
    data = SECTION.unpack_from(obj, 56)
    assert data[7] == 2
    assert list(struct.iter_unpack('<IIH', obj[data[5]:data[5]+20])) == [(0, 6, 1), (8, 7, 1)]
    assert BIG.unpack_from(obj, sym+20)[2] == 2
    assert struct.unpack_from('<HBBH', obj, sym+2*20+12) == (1, 5, 0, 1)
    assert struct.unpack_from('<HBBH', obj, sym+4*20+12) == (1, 2, 0, 1)
    assert BIG.unpack_from(obj, sym+5*20)[0:3] == (b'high\0\0\0\0', 0, 65537)
    assert BIG.unpack_from(obj, sym+6*20)[0:3] == (b'abs\0\0\0\0\0', 17, -1)
    assert BIG.unpack_from(obj, sym+7*20)[4:] == (105, 1)
    assert struct.unpack_from('<II', obj, sym+8*20) == (5, 3)
    text = SECTION.unpack_from(obj, 56+40*65536)
    assert obj[text[4]] == 0xc3 and text[9] & 0x1000
    assert text[8] == 2 and struct.unpack_from('<IHIH', obj, text[6]) == (5, 0, 0, 42)
    assert struct.unpack_from('<H', obj, sym+4*20+6)[0] == 2


def llvm_tool(name):
    paths = [Path(os.environ['LLVM_BIN'])] if 'LLVM_BIN' in os.environ else []
    if shutil.which(name):
        paths.append(Path(shutil.which(name)).parent)
    paths.extend(Path('/opt/homebrew/opt').glob('llvm*/bin'))
    return next((p/name for p in paths if (p/name).is_file()), None)


def thin_fixture(refs, exports=(), wide=False):
    """Construct proxy headers with deliberately outdated odd file sizes."""
    member = coff['member']
    table = body = b''
    for name, suffix in refs:
        body += member('/'+str(len(table))+suffix, b'x')[:60]
        table += name.encode()+b'/\n'
    names = member('//', table)
    directory = b''
    if exports:
        word = struct.Struct('>Q' if wide else '>I')
        label = '/SYM64/' if wide else '/'
        symbols = b''.join(name.encode()+b'\0' for name, _ in exports)
        start = 8+len(names)+len(member(label, bytes((len(exports)+1)*word.size)+symbols))
        positions = b''.join(word.pack(start+i*60) for _, i in exports)
        directory = member(label, word.pack(len(exports))+positions+symbols)
    return b'!<thin>\n'+directory+names+body


def path_cases(sources, work):
    # Use the same parser-independent archive writers as the other Clink
    # tests. Physical order deliberately opposes the order of extraction.
    archives = runpy.run_path(str(HERE/'check-clink-archive.py'))
    member, magic, bsd = (archives[k] for k in ('member', 'MAGIC', 'bsd_archive'))

    def function(name, target=None, answer=42):
        records = [SYM.pack(name, 0, 1, 32, 2, 0), SYM.pack(b'tmp', 0, 1, 0, 3, 0)]
        if target:
            records.append(SYM.pack(target, 0, 0, 32, 2, 0))
            return standard(b'\xe8'+bytes(4)+b'\xc3', records, [(1, 2, 4)], b'.text', CODE)
        return standard(b'\xb8'+struct.pack('<I', answer)+b'\xc3', records, section=b'.text', flags=CODE)

    a, b, c = 'a/unit.obj', './b/sub dir/unit.obj', 'unused/unit.obj'
    leaf, need, shadow = function(b'leaf'), function(b'need', b'leaf'), function(b'need', answer=0)
    entries = [(a, leaf), (b, need), (c, shadow)]
    maximum = 'p/'+'x'*253
    indexed = bsd(entries, '__.SYMDEF_64 SORTED', '>')
    names = member('//', (a+'/\n'+b+'/\n').encode())
    first = member('/0', leaf)
    second = member('/'+str(len(a)+2), need)
    exports = b'leaf\0need\0'
    start = len(magic)+len(member('/SYM64/', bytes(24)+exports))+len(names)
    wide = member('/SYM64/', struct.pack('>QQQ', 2, start, start+len(first))+exports)
    sources.update({
        '/root.obj': function(b'start', b'need'), '/'+a: leaf, '/'+b[2:]: need, '/'+c: shadow,
        '/bsd.a': indexed, '/scan.a': bsd(entries, None),
        '/gnu64.a': magic+wide+names+first+second,
        '/ms.lib': archives['win']([(a, leaf, ['leaf']), (b, need, ['need'])]),
        '/inline.a': magic+member(a+'/', leaf)+member('b/unit.obj/', need),
        '/limit.a': magic+member('//', maximum.encode()+b'/\n\n')+member('/0', need)+member(a+'/', leaf),
        # Identical full names must not collapse different member offsets.
        '/repeat.a': bsd([(a, leaf), (a, need)]),
    })
    link = '!/SYS/DEVELOP/CLINK -v --no-undefined /root.obj '
    ar = '!/SYS/DEVELOP/AR '
    cases = []
    outputs = {}

    def success(cmd):
        cases.append((cmd, None))

    def join(name, library, selected=(b, a), search=None, target='leaf'):
        outputs[name] = (len(cases), library, selected, target)
        success(link+(search or library)+' -o /'+name+'.obj')

    success(ar+f'rPcS /libchain.a {a} "{b}" {c}')
    join('plain', '/libchain.a')
    success('!/SYS/DEVELOP/RANLIB -D /libchain.a')
    join('indexed', '/libchain.a', search='-L/ -lchain')
    success('!/SYS/DEVELOP/OBJCOPY --redefine-sym leaf=next /libchain.a /edit.a')
    success('!/SYS/DEVELOP/STRIP -S -o /release.a /edit.a')
    join('renamed', '/release.a', search='-L/ -l:release.a', target='next')
    join('gnu64', '/gnu64.a')
    join('darwin', '/bsd.a')
    success('!/SYS/DEVELOP/OBJCOPY --redefine-sym leaf=next /bsd.a /changed.a')
    join('changed', '/changed.a', target='next')
    join('unmapped', '/scan.a')
    join('windows', '/ms.lib')
    join('short', '/inline.a', ('b/unit.obj', a))
    join('maximum', '/limit.a', (maximum, a))
    join('repeat', '/repeat.a', (a, a))

    def reject(data, message):
        path = f'/fail{len(cases)}.a'
        sources[path] = data
        # Repeat a valid output path to catch any publication on failure.
        cases.append((link+path+' -o /indexed.obj', message.replace('{}', path).encode()))

    sources['/libs/keep'] = b'x'
    relative = ('../'+b[2:], '../'+a)
    success(ar+f'rcsTP /libs/libthin.a {a} "{b}" {c}')
    join('thin', '/libs/libthin.a', relative, search='-L/libs -lthin')
    # More external definitions than the proxy header bytes could fit.
    sources['/many.obj'] = standard(bytes(4), [SYM.pack(f's{i}'.encode(), 0, 1, 0, 2, 0)
                                             for i in range(257)])
    success(ar+f'rcSTP /libs/raw.a {a} "{b}" many.obj')
    join('rawthin', '/libs/raw.a', relative)
    success('!/SYS/DEVELOP/RANLIB -D /libs/raw.a')
    join('reindex', '/libs/raw.a', relative)
    success(ar+f'rcTP /absolute.a /{a} "/{b[2:]}"')
    join('absolute', '/absolute.a', ('/'+b[2:], '/'+a))
    success(ar+'rcTP /nested.a /libchain.a')
    join('nested', '/nested.a', (f'/libchain.a({b})', f'/libchain.a({a})'))
    success(ar+'rcTP /nestedbsd.a /bsd.a')
    join('nestedbsd', '/nestedbsd.a', (f'/bsd.a({b})', f'/bsd.a({a})'))
    success(ar+'rcsT /bigthin.a /wide.obj')
    success('!/SYS/DEVELOP/CLINK --no-undefined /base.obj /bigthin.a -o /bigthin.obj')
    # A valid map makes the third file unnecessary. A different on-disk
    # size for the first two files must not change the proxy boundaries.
    refs = [(a, ''), (b, ''), ('absent.obj', '')]
    index = [('leaf', 0), ('need', 1), ('absent', 2)]
    sources['/thin64.a'] = thin_fixture(refs, index, wide=True)
    join('external', '/thin64.a')
    llvm_ar = llvm_tool('llvm-ar')
    if llvm_ar:
        (work/'libs').mkdir()
        for name, data in ((a, leaf), (b, need), ('absent.obj', function(b'absent'))):
            file = work/name
            file.parent.mkdir(parents=True, exist_ok=True)
            file.write_bytes(data)
        subprocess.run([llvm_ar, '--format=gnu', 'rcsT', 'libs/host.a', a, b[2:], 'absent.obj'],
                       cwd=work, check=True)
        host = (work/'libs/host.a').read_bytes()
        assert host.startswith(b'!<thin>\n') and b'../absent.obj/\n' in host
        sources['/libs/host.a'] = host
        join('llvmthin', '/libs/host.a', relative)

    # Reject aliasing even of dormant inputs and nested containers.
    for library, destination in (('/libs/libthin.a', '/libs/../UNUSED/UNIT.OBJ'),
                                 ('/libs/libthin.a', '/a/./UNIT.OBJ'),
                                 ('/nested.a', '/./LIBCHAIN.A'), ('/thin64.a', '/ABSENT.OBJ')):
        cases.append((link+library+' -o '+destination, b'would overwrite thin member'))
    reject(thin_fixture(refs), 'cannot read thin member: {}(absent.obj)')
    reject(thin_fixture(refs, [('need', 2)]), 'cannot read thin member: {}(absent.obj) for need')
    reject(thin_fixture(refs, [('need', 0)]), 'stale archive index: {}('+a+') for need')
    reject(thin_fixture(refs, [('need', 1), ('absent', 4)]), 'invalid archive index: {}')
    reject(thin_fixture([(f'./FAIL{len(cases)}.A', '')]), 'invalid thin reference: {}')
    reject(thin_fixture([('../above.obj', '')]), 'invalid thin reference: {}')
    reject(thin_fixture([('nested.a', ':8')]), 'invalid thin container: {}')
    reject(thin_fixture([('libchain.a', '')]), 'expected thin object: {}')
    for offset in (8, 10, 68):
        reject(thin_fixture([('libchain.a', ':'+str(offset))]), 'invalid thin member offset: {}')
    for suffix in (':', ':0', ':9', ':bad'):
        reject(thin_fixture([(a, suffix)]), 'invalid archive member offset: {}')
    reject(thin_fixture([(a, '')]).replace(b'/0 ', b'/1 '), 'invalid archive name offset: {}')
    reject(b'!<thin>\n'+member('inline.obj/', b''), 'invalid thin header: {}')
    reject(b'!<thin>\n'+member('//', b'a/unit.obj\0')+member('/0', b''), 'invalid archive name table: {}')

    # A stale index points at the correct header but the member no
    # longer provides its claimed symbol. Never try the shadow definition.
    reject(indexed.replace(need, function(b'lost', b'leaf')), 'stale archive index: {}('+b+') for need')
    reject(indexed.replace(need, bytes(len(need))), 'invalid archive member: {}('+b+') for need')
    bad = bytearray(indexed)
    # The first 64-bit ranlib record must point to a member header, not the index.
    struct.pack_into('>Q', bad, 68+int(indexed[11:24])+16, 8)
    reject(bad, 'invalid archive index: {}')
    bad = bytearray(sources['/gnu64.a'])
    struct.pack_into('>Q', bad, 68+16, start+len(first)+(1 << 32))
    reject(bad, 'invalid archive index: {}')
    reject(bsd([(b, need)], None), 'leaf referenced by {}('+b+')')
    reject(magic+member(a+'/', b'\x64\x86'), 'invalid archive member: {}('+a+')')
    duplicate = standard(b'\xc3', [SYM.pack(n, 0, 1, 32, 2, 0) for n in (b'start', b'need')],
                         section=b'.text', flags=CODE)
    reject(bsd([(b, duplicate)]), 'duplicate external definition: start in {}('+b+')')
    for label in (b'/absolute', b'a/../file', b'./..', b'a//b', b'bad/', b'a/.', b'x./z',
                  b'a /z', b'a/1:/b', b'a\\b', b'a/\x1b', b'a/\x7f', b'x'*256):
        # Unsafe names must fail even for unreferenced long-name entries.
        reject(magic+member('//', b'good/x/\n'+label+b'/\n')+member('/0', shadow),
               'invalid archive name table: {}')
    for label in (b'../bad', b'x/\0y', b'/bad'):
        reject(magic+member('#1/'+str(len(label)), label+shadow), 'invalid archive member name: {}')
    for offset in (2, 10):
        reject(magic+member('//', b'good/abc/\n\n')+member('/'+str(offset), shadow),
               'invalid archive name offset: {}')
    return cases, outputs


def verify_paths(read, cases, outputs, results, sources):
    for (cmd, error), (status, log) in zip(cases, results, strict=True):
        assert status == int(error is not None) and (not error or error in log), (cmd, status, log, error)
    for name, (i, library, members, target) in outputs.items():
        labels = [(library+'('+member+')').encode() for member in members]
        extracts = [line[8:] for line in results[i][1].splitlines() if line.startswith(b'Extract ')]
        assert extracts == labels, (name, extracts, labels)
        data = read('/'+name+'.obj')
        assert coff['definitions'](data) == ['start', 'need', target]
        for label in set(labels):
            assert data.count(b'tmp@'+label+b'\0') == labels.count(label), (name, label)
        cpu, sections, _, table, _, _, _ = HEADER.unpack_from(data)
        sec = SECTION.unpack_from(data, 20)
        assert (cpu, sections, sec[3], sec[7]) == (0x8664, 1, 18, 2)
        assert data[sec[4]:sec[4]+18] == (b'\xe8'+bytes(4)+b'\xc3')*2+b'\xb8\x2a\0\0\0\xc3'
        for j, symbol in enumerate((b'need', target.encode())):
            off, idx, kind = struct.unpack_from('<IIH', data, sec[5]+j*10)
            sym, address, section = SYM.unpack_from(data, table+idx*18)[:3]
            assert (off, kind, sym.rstrip(b'\0'), address, section) == (1+6*j, 4, symbol, 6+6*j, 1)
    for lib, target in (('/libchain.a', 'leaf'), ('/release.a', 'next')):
        entries, index = coff['inspect'](read(lib))
        assert [n for n, _ in entries] == ['a/unit.obj', './b/sub dir/unit.obj', 'unused/unit.obj']
        assert index == [(target, entries[0][0]), ('need', entries[1][0]), ('need', entries[2][0])]
    for name in ('/a/unit.obj', '/unused/unit.obj', '/b/sub dir/unit.obj', '/thin64.a', '/bsd.a'):
        assert read(name) == sources[name]
    assert read('/bigthin.obj') == read('/mix.obj')
    assert read('/libs/libthin.a').startswith(b'!<thin>\n')
    assert b'../unused/unit.obj/\n' in read('/libs/libthin.a')
    print('PASS AR thin references, lazy AMD64/BigObj loading, nested offsets, output conflicts')
    if 'llvmthin' in outputs:
        print('PASS llvm-ar thin archive with relative paths and an absent unselected object')
    print('PASS AMD64 AR P, RANLIB, OBJCOPY, STRIP and CLINK with relative paths and duplicate names')
    print('PASS GNU, BSD, Windows indexes, private labels, member diagnostics and protected output')


def line_object(name, target=None, *, big=False, tail=False, align=False, comdat=False):
    """Legacy six-byte lines with function, .bf, .lf and .ef symbols."""
    record = BIG if big else SYM
    raw = 96 if big else 60
    code = (b'\xe8'+bytes(4)+b'\xc3') if target else b'\xb8\x2a\0\0\0\xc3'
    if tail:
        code += b'\x90\xc3'
    rel = struct.pack('<IIH', 1, 0, 4) if target else b''
    base = raw+len(code)+len(rel)
    flags = (0x60300020 if align else CODE) | (0x1000 if comdat else 0)
    lines = bytearray()

    def aux(*fields):
        return struct.pack('<IIII', *fields).ljust(record.size, b'\0')

    # Put declarations first so the output marker, TagIndex and next
    # function cannot be copied without remapping.
    records = [record.pack(target, 0, 0, 32, 2, 0)] if target else []
    records += [record.pack(b'.text', 0, 1, 0, 3, 1),
                struct.pack('<IHH4xHB', len(code), bool(target), 6 if tail else 3,
                            1, 2 if comdat else 0).ljust(record.size, b'\0')]
    for off, size, label in [(0, 6, name)]+([(6, 2, b'tail')] if tail else []):
        idx = len(records)
        nxt = idx+7 if tail and not off else 0
        # GAS sometimes supplies a relative file pointer for a later
        # function. The first function may omit its pointer entirely.
        ptr = len(lines) if off else (0 if name == b'start' else base)
        lines += struct.pack('<IHIHIH', idx, 0, off, 1, off+size-1, 65535)
        records += [
            record.pack(label, off, 1, 32, 3 if off else 2, 1), aux(idx+2, size, ptr, nxt),
            record.pack(b'.bf', off, 1, 0, 101, 1), aux(0, 401+off, 0, nxt+2 if nxt else 0),
            record.pack(b'.lf', 3, 1, 0, 101, 0),
            record.pack(b'.ef', size, 1, 0, 101, 1), aux(0, 499+off, 0, 0),
        ]
    if big:
        head = struct.pack('<HHHHI16s16xIII', 0, 65535, 2, 0x8664, 1, UUID,
                           1, base+len(lines), len(records))
    else:
        head = HEADER.pack(0x8664, 1, 1, base+len(lines), len(records), 0, 0)
    sec = SECTION.pack(b'.text', 0, 0, len(code), raw, raw+len(code) if rel else 0,
                       base, len(rel)//10, len(lines)//6, flags)
    return head+sec+code+rel+lines+b''.join(records)+struct.pack('<I', 4)


def line_cases(sources, cases):
    link = '!/SYS/DEVELOP/CLINK --no-undefined '
    sample = line_object(b'leaf', tail=True)
    sources.update({
        '/line0.obj': line_object(b'start', b'need'),
        '/line1.obj': line_object(b'need', b'leaf'),
        '/aligned.obj': line_object(b'need', b'leaf', align=True),
        '/line2.obj': sample, '/lineB.obj': line_object(b'leaf', big=True, tail=True),
        '/choice.obj': line_object(b'pick', comdat=True),
    })
    # Maximum count is representable, but a second contribution must
    # never wrap the 16-bit output count or cause an overflow relocation.
    limit = struct.pack('<IH', 0, 0)+struct.pack('<IH', 0, 11)*65534
    sources['/limit.obj'] = (HEADER.pack(0x8664, 1, 0, 61+len(limit), 1, 0, 0)
        + SECTION.pack(b'.text', 0, 0, 1, 60, 0, 61, 0, 65535, CODE)
        + b'\xc3'+limit+SYM.pack(b'limit', 0, 1, 32, 2, 0)+struct.pack('<I', 4))
    cases.extend((link+args, None) for args in (
        '/line0.obj /line1.obj /line2.obj -o /lines.obj',
        '/line0.obj /aligned.obj /lineB.obj -o /linealign.obj',
        '/line0.obj /line1.obj /lineB.obj -o /lnbig.obj',
        '/lines.obj -o /reline.obj', '/lnbig.obj -o /relineB.obj',
        '/choice.obj /choice.obj -o /selected.obj', '/limit.obj -o /lnmax.obj',
    ))
    cases += [
        ('!/SYS/DEVELOP/AR rcsTP /libs/lines.a lineB.obj line1.obj', None),
        (link+'/line0.obj /libs/lines.a -o /lnthin.obj', None),
        ('!/SYS/DEVELOP/AR rcs /linelib.a /lines.obj', None),
    ]
    clang = llvm_tool('clang')
    if clang:
        sources['/caller.obj'] = subprocess.check_output([
            clang, '-target', 'x86_64-pc-windows-msvc', '-O2', '-ffreestanding',
            '-fno-asynchronous-unwind-tables', '-fno-addrsig', '-c', '-x', 'c', '-', '-o', '-'],
            input=b'int need(void); int start(void){return need();}\n')
        cases.append((link+'/caller.obj /libs/lines.a -o /lnclang.obj', None))
    cases.append((link+'/limit.obj /line2.obj -o /lines.obj', b'cannot merge objects'))
    # Every bad input targets the already verified real output.
    sec = SECTION.unpack_from(sample, 20)
    pos, sym = sec[6], HEADER.unpack_from(sample)[3]
    aux = sym+3*18
    for i, (offset, fmt, value) in enumerate((
        (48, 'I', 60), (48, 'I', sym), (48, 'I', len(sample)-5), (54, 'H', 0),
        (pos, 'I', 3), (pos, 'I', 0), (pos, 'I', 99), (pos+4, 'H', 1),
        (pos+6, 'I', 6), (pos+18, 'I', 2), (pos+24, 'I', 5), (pos+30, 'I', 8),
        (aux, 'I', 3), (aux, 'I', 7), (aux+4, 'I', 9), (aux+8, 'I', pos+6),
        (aux+12, 'I', 4), (aux+12, 'I', 2), (aux+2*18+12, 'I', 5),
    )):
        bad = bytearray(sample)
        struct.pack_into('<'+fmt, bad, offset, value)
        sources[f'/lnerr{i}.obj'] = bad
        cases.append((link+f'/lnerr{i}.obj -o /lines.obj', b'clink:'))


def verify_lines(read, sources):
    def verify(name, offsets, big=False):
        data = read('/'+name+'.obj')
        record = BIG if big else SYM
        head = 56 if big else 20
        table, count = struct.unpack_from('<II', data, head-8 if big else 8)
        sec = SECTION.unpack_from(data, head)
        assert sec[0].rstrip(b'\0') == b'.text' and sec[8] == len(offsets)*3
        assert sec[6]+sec[8]*6 == table
        lines = list(struct.iter_unpack('<IH', data[sec[6]:table]))
        refs = [lines[3*i][0] for i in range(len(offsets))]

        def symbol(i):
            assert 0 <= i < count
            return record.unpack_from(data, table+i*record.size)

        def aux(i):
            return struct.unpack_from('<IIII', data, table+(i+1)*record.size)

        for i, offset in enumerate(offsets):
            fn = refs[i]
            internal = len(offsets)>1 and i==len(offsets)-1
            size = 2 if internal else 6
            assert symbol(fn)[1:] == (offset, 1, 32, 3 if internal else 2, 1)
            assert lines[3*i:3*i+3] == [(fn, 0), (offset, 1), (offset+size-1, 65535)]
            nxt = refs[i+1] if i+1<len(refs) else 0
            assert aux(fn) == (fn+2, size, sec[6]+18*i, nxt if i==len(refs)-2 else 0)
            assert symbol(fn+2)[:3] == (b'.bf'.ljust(8,b'\0'), offset, 1)
            assert aux(fn+2) == (0, 407 if internal else 401, 0, nxt+2 if nxt else 0)
            assert symbol(fn+4)[:3] == (b'.lf'.ljust(8,b'\0'), 3, 1)
            assert symbol(fn+5)[:3] == (b'.ef'.ljust(8,b'\0'), size, 1)
            assert aux(fn+5)[1] == (505 if internal else 499)
            if not internal:
                assert struct.unpack_from('<IHH', data, table+(fn-1)*record.size) == (sec[3], sec[7], sec[8])
    for name in ('lines', 'reline', 'lnbig', 'relineB', 'lnthin'):
        verify(name, (0, 6, 12, 18), name not in ('lines', 'reline'))
    verify('linealign', (0, 8, 14, 20), True)
    verify('selected', (0,))
    maximum = read('/lnmax.obj')
    sec = SECTION.unpack_from(maximum, 20)
    assert sec[8] == 65535 and maximum[sec[6]:sec[6]+6*65535] == sources['/limit.obj'][61:61+6*65535]
    assert coff['inspect'](read('/linelib.a'))[1] == [(n, 'lines.obj') for n in ('start','need','leaf')]
    print('PASS AMD64/BigObj function lines, .bf chain, .ef/.lf, COMDAT, repeated links and 65535 limit')


def compare_text(work, read, outputs, linker, originals=('/root.obj', '/b/sub dir/unit.obj', '/a/unit.obj')):
    def link(inputs):
        exe = work/'linked.exe'
        subprocess.run([linker, '/machine:x64', '/nodefaultlib', '/entry:start', '/subsystem:console',
                        '/out:'+str(exe), *inputs], check=True)
        data = exe.read_bytes()
        pe, = struct.unpack_from('<I', data, 60)
        cpu, count, _, _, _, size, _ = HEADER.unpack_from(data, pe+4)
        assert cpu == 0x8664 and data[pe:pe+4] == b'PE\0\0'
        for i in range(count):
            section = SECTION.unpack_from(data, pe+24+size+40*i)
            if section[0].rstrip(b'\0') == b'.text':
                return data[section[4]:section[4]+section[1]]
        raise AssertionError('AMD64 link has no .text')

    inputs = []
    for i, source in enumerate(originals):
        obj = work/f'direct-{i}.obj'
        obj.write_bytes(read(source))
        inputs.append(obj)
    expected = link(inputs)
    for name in outputs:
        obj = work/(name+'.obj')
        obj.write_bytes(read('/'+obj.name))
        assert link([obj]) == expected, name
    print('PASS LLD links AMD64 partial outputs to the same .text as', ', '.join(originals))


def check(work, bin_dir):
    files = fixture_manifest(suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p: files[p] for p in ('/PROGRAMS/CLINK.BIN', '/PROGRAMS/AR.BIN')}
    for app in ('CLINK', 'AR', 'RANLIB', 'OBJCOPY', 'STRIP'):
        path = '/SYS/DEVELOP/'+app
        extra[path] = files[path]
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    asm = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    for name, flags in [('refs', []), ('defs', ['-iPROVIDER = 1'])]:
        path = work/(name+'.obj')
        subprocess.run([asm, "-iInclude 'fasm2.inc'", *flags, HERE/'clink-probe.asm', path],
                       env=dict(os.environ, INCLUDE=str(fork/'include')), check=True)
        extra['/'+path.name] = path
    tower, huge = bigobj(with_lines=True), large()
    # The first function refers to the second one's symbol table record.
    funcs = standard(b'\xc3\xc3', [
        SYM.pack(b'fn1', 0, 1, 32, 2, 1), struct.pack('<IIII2x', 0, 1, 0, 2),
        SYM.pack(b'fn2', 1, 1, 32, 2, 1), struct.pack('<II10x', 0, 1),
    ], section=b'.text', flags=CODE)
    base = standard(bytes(16), [SYM.pack(b'entry', 0, 1, 0, 2, 0),
                               SYM.pack(b'abs', 0, 0, 0, 2, 0),
                               SYM.pack(b'weakref', 0, 0, 0, 2, 0)], [(0, 1, 1), (8, 2, 1)])
    start = standard(bytes(16), [SYM.pack(b'private', 0, 1, 0, 3, 0),
                                SYM.pack(b's010000', 0, 0, 0, 2, 0)], [(0, 1, 1), (8, 0, 1)])
    bad = bytearray(coff['bigobj']())
    bad[12] ^= 1
    overlap = bytearray(start)
    struct.pack_into('<I', overlap, 44, 60)
    sources = {'/huge.obj': huge, '/wide.obj': tower, '/start.obj': start, '/base.obj': base,
               '/func.obj': funcs, '/bad.obj': bad, '/over.obj': overlap,
               '/pad.obj': standard(bytes(16), [SYM.pack(b'cin', 0, 1, 0, 2, 0)],
                                    [(0, 0, 0), (4, 0, 14), (0, 43, 15), (8, 0, 16)]),
               '/pair.obj': standard(bytes(8), [SYM.pack(b'x', 0, 1, 0, 2, 0)], [(0, 7, 15)])}
    cases, outputs = path_cases(sources, work)
    line_cases(sources, cases)
    for i, (name, raw) in enumerate(sources.items()):
        path = work/f'source-{i}'
        path.write_bytes(raw)
        extra[name] = path
    commands = [
        LINK+'-v --no-undefined /start.obj /huge.obj -o /large.obj',
        LINK+'-v --no-undefined /base.obj /wide.obj -o /mix.obj',
        '!/programs/ar.bin rcs /mix.a /mix.obj',
        LINK+'/refs.obj -o /step.obj',
        LINK+'--no-undefined /step.obj /defs.obj -o /ok.obj',
        LINK+'--no-undefined /refs.obj -o /ok.obj',
        LINK+'--no-undefined /defs.obj /func.obj -o /aux.obj',
        LINK+'/pad.obj -o /padded.obj',
        LINK+'/pair.obj -o /ok.obj',
        LINK+'/over.obj -o /ok.obj',
        LINK+'/bad.obj -o /ok.obj',
        LINK+'-o /./STEP.OBJ /step.obj',
    ]
    # Keep both full BigObj outputs for byte comparison after shutdown.
    results = suite['run_batch'](work, bin_dir, extra, commands+[cmd for cmd, _ in cases],
                                 memory=512, disk_mib=46)
    for cmd, (status, out) in zip(commands, results[:len(commands)], strict=True):
        expected = int(cmd.endswith('/ok.obj') and '/step.obj' not in cmd or '/./STEP.OBJ' in cmd)
        assert status == expected, (cmd, status, out[:240])
    assert b'65538 symbol records' in results[0][1] and b'65537 sections' in results[1][1]
    assert b'external_function' in results[5][1] and b'external_name' in results[5][1]
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    verify_paths(read, cases, outputs, results[len(commands):], sources)
    verify_lines(read, sources)
    verify_large(read('/large.obj'), huge)
    print('PASS >9 MiB AMD64 COFF, 65538 symbols, private labels and 32-bit relocation targets')
    mix = read('/mix.obj')
    verify_big(mix)
    records, exports = coff['inspect'](read('/mix.a'))
    assert records == [('mix.obj', mix)] and exports == [(s, 'mix.obj') for s in ('entry','high','abs')]
    print('PASS BigObj v2 with 65537 sections, COMDAT association, weak fallback and ar index')
    runpy.run_path(str(HERE/'check-obj2def.py'))['check_link'](read('/ok.obj'), False)
    aux = read('/aux.obj')
    pos, count = struct.unpack_from('<II', aux, 8)
    fn = next(i for i in range(count) if aux[pos+18*i:pos+18*i+8]==b'fn1'+bytes(5))
    assert struct.unpack_from('<I', aux, pos+18*(fn+1)+12)[0] == fn+2
    padded = read('/padded.obj')
    assert padded[76:116] == sources['/pad.obj'][76:116]
    assert read('/huge.obj') == huge and read('/wide.obj') == tower
    print('PASS deferred and strict resolution, function auxiliaries, PAIR, invalid input rollback')
    reader = llvm_tool('llvm-readobj')
    if reader:
        for name in ('mix.obj', 'large.obj', 'lines.obj', 'lnbig.obj'):
            path = work/name
            path.write_bytes(read('/'+name))
            output = subprocess.check_output([reader, '--file-headers', path])
            assert b'COFF-x86-64' in output
            if name in ('lines.obj', 'lnbig.obj'):
                offset = SECTION.unpack_from(path.read_bytes(), 56 if name=='lnbig.obj' else 20)[6]
                detail = subprocess.check_output([reader, '--sections', '--symbols', path], text=True)
                assert 'LineNumberCount: 12' in detail
                for j in range(3):
                    assert f'pointertolinenumber: {offset+18*j:#x}' in detail.lower()
        print('PASS LLVM reads the wide and standard COFF outputs')
    linker = llvm_tool('lld-link')
    if linker:
        compare_text(work, read, outputs, linker)
        compare_text(work, read, ('lines', 'lnbig', 'relineB', 'lnthin'), linker,
                     ('/line0.obj', '/line1.obj', '/line2.obj'))
        if '/caller.obj' in sources:
            compare_text(work, read, ('lnclang',), linker, ('/caller.obj', '/line1.obj', '/lineB.obj'))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-clink.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
