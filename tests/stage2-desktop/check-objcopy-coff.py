#!/usr/bin/env python3
"""Exercise standard COFF, BigObj and PE section-count boundaries under QEMU."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ar = runpy.run_path(str(HERE/'check-objcopy-archive.py'))
coff = runpy.run_path(str(HERE/'check-ar-coff.py'))
HEADER, SECTION, UUID = (coff[k] for k in ('HEADER', 'SECTION', 'BIG_UUID'))
COPY = '!/PROGRAMS/OBJCOPY.BIN '
STRIP = '!/PROGRAMS/STRIP.BIN '
MAX = 0xfeff
BIG = 104865
NAME = b'.new.data.segment'
DATA = b'COFFtest'


def clang_object():
    source = '\n'.join(f'volatile int v{i}={i}; int f{i}(void) {{return v{i};}}'
                       for i in range(1, 550))
    return subprocess.check_output([os.environ.get('CLANG', 'clang'),
        '-target', 'x86_64-pc-windows-msvc', '-ffreestanding', '-O1',
        '-ffunction-sections', '-fdata-sections', '-fno-addrsig',
        '-fno-asynchronous-unwind-tables', '-x', 'c', '-c', '-', '-o', '-'],
        input=source.encode())


def obj(n, big, *, parent=None, reference=8, weak=8):
    """Associative .meta references the final section via a relocation and an auxiliary."""
    width = 20 if big else 18
    start = (56 if big else 20)+40*n
    raw = bytes(8)+DATA+struct.pack('<IIH', 0, reference, 1)
    if big:
        head = struct.pack('<HHHHI16s16xIII', 0, 65535, 2, 0x8664, 0, UUID,
                           n, start+len(raw), 11)
    else:
        head = HEADER.pack(0x8664, n, 0, start+len(raw), 11, 0, 0)
    debug = SECTION.pack(b'.debug$S', 0, 0, 0, 0, 0, 0, 0, 0, 0x42100040)
    meta = SECTION.pack(b'.meta', 0, 0, 8, start, start+16, 0, 1, 0, 0x40101040)
    fill = SECTION.pack(b'.fill', 0, 0, 0, 0, 0, 0, 0, 0, 0x40100040)
    last = SECTION.pack(b'.data', 0, 0, 8, start+8, 0, 0, 0, 0, 0xc0101040)

    def sym(label, sec, storage, aux=0, value=0):
        return struct.pack('<8sIiHBB' if big else '<8sIHHBB', label, value,
                           sec if big else sec & 65535, 0, storage, aux)

    def definition(sec, selection):
        return struct.pack('<IHHIHBBH', 8, int(selection == 5), 0, 0,
                           sec & 65535, selection, 0, sec >> 16).ljust(width, b'\0')

    symbols = (sym(b'.file', -2, 103, 1)+b'source.c'.ljust(width, b'\0')
               + sym(b'.meta', 2, 3, 1)+definition(n if parent is None else parent, 5)
               + sym(b'.data', n, 3, 1)+definition(n, 2)
               + sym(b'weak', 0, 105, 1)+struct.pack('<II', weak, 3).ljust(width, b'\0')
               + sym(b'answer', n, 2)+sym(b'fixed', -1, 2, value=3)
               + sym(b'common', 0, 2, value=8))
    return head+debug+meta+fill*(n-3)+last+raw+symbols+struct.pack('<I', 4)


def pe(n, is64):
    """PE flattening uses RVAs, not the order of headers or alignment padding."""
    dos = b'MZ'+bytes(58)+struct.pack('<I', 64)
    opt = 240 if is64 else 224
    head = HEADER.pack(0x8664 if is64 else 0x14c, n, 0, 0, 0, opt, 2)
    option = struct.pack('<H', 0x20b if is64 else 0x10b)+bytes(opt-2)
    start = len(dos)+4+len(head)+opt+40*n
    first = SECTION.pack(b'.hi', 3, 0x1010, 8, start, 0, 0, 0, 0, 0x40000040)
    filler = SECTION.pack(b'.empty', 0, 0, 0, 0, 0, 0, 0, 0, 0)
    last = SECTION.pack(b'.lo', 3, 0x1000, 8, start+8, 0, 0, 0, 0, 0x40000040)
    return (dos+b'PE\0\0'+head+option+first+filler*(n-2)+last+b'end.....beg.....')


def verify(data, n, big, name):
    if big:
        assert data[12:28] == UUID
        count, at, symbols = struct.unpack_from('<III', data, 44)
        head, width = 56, 20
    else:
        _, count, _, at, symbols, _, _ = HEADER.unpack_from(data)
        head, width = 20, 18
    assert (count, symbols) == (n, 9)
    strings = data[at+width*symbols:]
    assert struct.unpack_from('<I', strings)[0] == len(strings)

    def spelling(field):
        if field.startswith(b'/'):
            off = int(field[1:].rstrip(b'\0'))
        elif field[:4] == bytes(4):
            off, = struct.unpack_from('<I', field, 4)
        else:
            return field.rstrip(b'\0')
        return strings[off:strings.index(0, off)]

    meta = SECTION.unpack_from(data, head)
    last = SECTION.unpack_from(data, head+40*(count-1))
    assert spelling(meta[0]) == b'.meta' and spelling(last[0]) == name
    assert data[last[4]:last[4]+8] == DATA and meta[7] == 1
    assert struct.unpack_from('<IIH', data, meta[5]) == (0, 6, 1)
    for index, label, sec in ((0, b'.meta', 1), (2, name, n), (4, b'weak', 0),
                              (6, b'answer', n), (7, b'fixed', -1), (8, b'common', 0)):
        pos = at+width*index
        assert spelling(data[pos:pos+8]) == label
        number, = struct.unpack_from('<I' if big else '<H', data, pos+12)
        assert number == sec % (1 << (32 if big else 16))
    for index, kind in ((1, 5), (3, 2)):
        lo, select, _, hi = struct.unpack_from('<HBBH', data, at+width*index+12)
        assert select == kind and (hi << 16 | lo) == n
    assert struct.unpack_from('<II', data, at+5*width) == (6, 3)


def check(work, bin_dir, tools):
    manifest = suite['fixture_manifest'](suite['builder'], suite['ROOT']/'user/desktop-manifest.json')
    extra = {p: manifest[p] for p in ('/PROGRAMS/OBJCOPY.BIN', '/PROGRAMS/STRIP.BIN')}
    member = ar['member']
    plain = obj(MAX, False)
    big = obj(BIG, True)
    unit = clang_object()
    small = obj(4, True)
    mixed = (ar['MAGIC']+member('/', bytes(4))+member('big.obj/', obj(65537, True))
             + member('tiny.o/', ar['symbols']['fixture']())+member('plain.obj/', obj(512, False))
             + member('again.obj/', small))
    corrupt = bytearray(small)
    corrupt[12] ^= 1
    huge = bytearray(small)
    struct.pack_into('<I', huge, 44, 0xffffffff)
    bad_sec = bytearray(small)
    table, = struct.unpack_from('<I', small, 48)
    struct.pack_into('<I', bad_sec, table+8*20+12, 5)
    bad = [obj(MAX+1, False), small[:55], corrupt, huge, bad_sec, small[:-1],
           obj(4, True, parent=0x10004), obj(4, True, parent=2),
           obj(4, True, reference=3), obj(4, True, weak=1), obj(4, True, weak=11)]
    inputs = {'unit.obj': unit, 'max.obj': plain, 'big.obj': big, 'mix.a': mixed,
              'wide.exe': pe(65535, True), 'x86.exe': pe(512, False),
              'short.exe': pe(512, True)[:-1],
              **{f'err{i}.obj': data for i, data in enumerate(bad)}}
    for name, data in inputs.items():
        path = work/name
        path.write_bytes(data)
        extra['/'+name] = path
    cases = [
        (COPY+'--redefine-sym f549=renamed_function /unit.obj /clang.obj', 0),
        (STRIP+'-S -o /lean.obj /clang.obj', 0),
        (COPY+'-O binary -j .data /max.obj /guard', 0),
        (COPY+'--add-section .asset=/guard /max.obj /name.obj', 1),
        (COPY+'--add-section .asset=/guard --add-symbol resource=.asset:0,global /big.obj /added.obj', 0),
        (COPY+'-O binary /wide.exe /wide.raw', 0),
        (COPY+'-O binary -j .lo /x86.exe /x86.raw', 0),
        (COPY+'-O binary /short.exe /guard', 1),
        (COPY+'-g --rename-section .data='+NAME.decode()+' /max.obj /name.obj', 0),
        (STRIP+'-S -o /wide.obj /big.obj', 0),
        (COPY+'-O binary -j .data /wide.obj /data', 0),
        (STRIP+'-S -R .fill -o /tiny.obj /wide.obj', 0),
        (STRIP+'-S -R .fill -o /out.a /mix.a', 0),
        (COPY+'-R .data /tiny.obj /guard', 1),
        *((COPY+f'/err{i}.obj /guard', 1) for i in range(len(bad))),
    ]
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _ in cases], memory=128)
    for (cmd, expected), (status, log) in zip(cases, results, strict=True):
        assert status == expected, (cmd, expected, status, log[:200])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert read('/guard') == read('/data') == DATA
    assert read('/wide.raw') == b'beg'+bytes(13)+b'end' and read('/x86.raw') == b'beg'
    assert read('/max.obj') == plain and read('/big.obj') == big
    added = read('/added.obj')
    records = runpy.run_path(str(HERE/'check-objcopy-coff-symbol.py'))['records']
    index, _, payload = coff_section(added, b'.asset')
    assert index == BIG+1 == records(added)['resource'][2] and payload == DATA
    verify(read('/name.obj'), MAX-1, False, NAME)
    verify(read('/wide.obj'), BIG-1, True, b'.data')
    verify(read('/tiny.obj'), 2, True, b'.data')
    entries, exports = ar['inspect'](read('/out.a'))
    assert [n for n, _ in entries] == ['big.obj', 'tiny.o', 'plain.obj', 'again.obj']
    for i in (0, 2, 3):
        verify(entries[i][1], 2, i != 2, b'.data')
        assert [s for s, name in exports if name == entries[i][0]] == ['answer', 'fixed', 'common']
    assert ('visible', 'tiny.o') in exports
    lean = read('/lean.obj')
    assert HEADER.unpack_from(lean)[1] == HEADER.unpack_from(unit)[1] > 1024
    assert b'renamed_function\0' in lean
    print(f'PASS {len(cases)} commands, Clang COFF, {MAX} sections, {BIG}-section BigObj, PE32/PE32+, mixed archive and rollback')
    if tools:
        for file in ('name.obj', 'wide.obj', 'tiny.obj', 'lean.obj'):
            path = work/file
            path.write_bytes(read('/'+file))
            report = subprocess.check_output([tools/'llvm-readobj', '--file-headers', '--relocations',
                                              '--symbols', path], text=True)
            if file == 'lean.obj':
                assert 'renamed_function' in report and 'IMAGE_REL_AMD64_REL32 v549' in report
            else:
                assert 'IMAGE_REL_AMD64_ADDR64 answer' in report and 'Associative' in report
        print('PASS LLVM reads rewritten symbols, COMDAT records and relocations')


def indirect_markers(data, *, implicit):
    """Use string-table C_FCN names and optionally the adjacent .bf convention."""
    out = bytearray(data)
    big = out[:4] == b'\0\0\xff\xff'
    rec = coff['BIG_SYMBOL'] if big else coff['SYMBOL']
    table, count = struct.unpack_from('<II', out, 48 if big else 8)
    strings = table+count*rec.size
    assert out[strings:] == struct.pack('<I', 4)
    i = 0
    while i < count:
        at = table+i*rec.size
        name, _, _, kind, storage, aux = rec.unpack_from(out, at)
        if storage == 101:
            struct.pack_into('<II', out, at, 0, len(out)-strings)
            out.extend(name.rstrip(b'\0')+b'\0')
        elif implicit and kind == 32 and aux:
            struct.pack_into('<I', out, at+rec.size, 0)
        i += 1+aux
    struct.pack_into('<I', out, strings, len(out)-strings)
    return bytes(out)


def address_significance():
    # Weakening index 0 promotes the final target from 127 to 129,
    # growing both the section size and the encoded ULEB128 by one byte.
    text = SECTION.pack(b'.text', 0, 0, 8, 100, 108, 0, 1, 0, 0x60500020)
    sig = SECTION.pack(b'/4', 0, 0, 2, 118, 0, 0, 0, 0, 0x100800)
    names = b'.llvm_addrsig\0'
    symbol = coff['SYMBOL'].pack
    return (HEADER.pack(0x8664, 2, 0, 120, 128, 0, 0)+text+sig+bytes(8)
            + struct.pack('<IIH', 0, 127, 1)+b'\0\x7f'
            + symbol(b'first', 0, 1, 0, 2, 0)
            + symbol(b'local', 0, 1, 0, 3, 0)*126
            + symbol(b'last', 4, 1, 0, 2, 0)+struct.pack('<I', len(names)+4)+names)


def verify_debug(data, offsets, *, stripped=False, extracted=False, markers=b'ble'):
    big = data[:4] == b'\0\0\xff\xff'
    rec = coff['BIG_SYMBOL'] if big else coff['SYMBOL']
    head = 56 if big else 20
    table, count = struct.unpack_from('<II', data, 48 if big else 8)
    text = SECTION.unpack_from(data, head)
    assert text[0].rstrip(b'\0') == b'.text'
    pos, n = text[6], text[8]
    if stripped or extracted:
        assert (pos, n) == (0, 0)
    else:
        assert n == 3*len(offsets) and pos+6*n <= table
    if extracted:
        assert text[3:9] == (0,)*6
    lines = list(struct.iter_unpack('<IH', data[pos:pos+6*n]))
    starts, blocks, sequence = [], [], bytearray()
    i = 0
    while i < count:
        at = table+rec.size*i
        name, value, section, kind, storage, aux = rec.unpack_from(data, at)
        name = name.rstrip(b'\0')
        at += rec.size
        if storage in (2, 3) and kind == 32:
            if stripped or extracted:
                assert aux == 0
            if aux:
                assert section == 1 and aux == 1
                starts.append((i, value, *struct.unpack_from('<IIII', data, at)))
        if storage == 101:
            assert not (stripped or extracted)
            assert section == 1 and name in (b'.bf', b'.lf', b'.ef')
            sequence.append(name[1])
            if name == b'.bf':
                blocks.append((i, value, *struct.unpack_from('<IIII', data, at)))
            elif name == b'.lf':
                assert value == 3 and aux == 0
            else:
                assert value in (2, 6) and aux == 1
                assert struct.unpack_from('<IIII', data, at) == (0, 505 if value==2 else 499, 0, 0)
        if storage == 3 and kind == 0 and aux:
            assert struct.unpack_from('<IHH',data,at) == (text[3], text[7], n)
        i += 1+aux
    assert i == count
    if stripped or extracted:
        return
    assert [s[1] for s in starts] == list(offsets)
    assert sequence == markers*len(offsets), (sequence, markers)
    assert len(blocks) == (len(offsets) if markers else 0)
    for j, (idx, value, tag, size, ptr, nxt) in enumerate(starts):
        assert ptr == pos+18*j and size in (2, 6)
        assert lines[3*j:3*j+3] == [(idx, 0), (value, 1), (value+size-1, 65535)]
        assert nxt == (starts[j+1][0] if j+1<len(starts) and starts[j+1][3]==2 else 0)
        if not markers:
            assert tag == 0
        else:
            successor = blocks[j+1][0] if j+1<len(blocks) else 0
            assert blocks[j] == (tag, value, 0, 407 if size==2 else 401, 0, successor)


def coff_section(data, name):
    big = data[:4] == b'\0\0\xff\xff'
    total = struct.unpack_from('<I',data,44)[0] if big else HEADER.unpack_from(data)[1]
    table, count = struct.unpack_from('<II', data, 48 if big else 8)
    strings = data[table+count*(20 if big else 18):]
    found = []
    for i in range(total):
        h = SECTION.unpack_from(data, (56 if big else 20)+40*i)
        key = h[0].rstrip(b'\0')
        if key.startswith(b'/'):
            start = int(key[1:])
            assert 4 <= start < len(strings)
            key = strings[start:strings.index(0, start)]
        if key == name:
            found.append((i+1, h, data[h[4]:h[4]+h[3]]))
    assert len(found) == 1, (name, found)
    return found[0]


def check_lines(work, bin_dir, tools):
    # Use Clink's input corpus, but read output tables independently:
    # --add-symbol can now separate a function and its .bf marker.
    link = runpy.run_path(str(HERE/'check-clink.py'))
    sources = {}
    link['line_cases'](sources, [])
    sources['/byname.obj'] = indirect_markers(sources['/line2.obj'], implicit=False)
    sources['/adjacent.obj'] = indirect_markers(sources['/lineB.obj'], implicit=True)
    # A C_FCN reference to a short suffix of the string table cannot
    # borrow a terminator or adjacent bytes from outside the object.
    broken = bytearray(sources['/byname.obj'])
    table, count = struct.unpack_from('<II', broken, 8)
    struct.pack_into('<I', broken, table+4*18+4, len(broken)-(table+count*18)-2)
    sources['/lnerrname.obj'] = broken
    sources['/pad.obj'] = link['standard'](bytes(4), [coff['SYMBOL'].pack(b'pad', 0, 1, 0, 2, 0)])
    sources['/dup.obj'] = link['standard'](bytes(4), [
        coff['SYMBOL'].pack(b'local', offset, 1, 0, 3, 0) for offset in (0, 2)])
    sources['/weak.obj'] = link['standard'](b'\xc3', [
        coff['SYMBOL'].pack(b'common', 8, 0, 0, 2, 0),
        coff['SYMBOL'].pack(b'hidden', 0, 1, 32, 3, 0),
        coff['SYMBOL'].pack(b'weak', 0, 0, 0, 105, 1),
        struct.pack('<II10x', 1, 3)])
    sources['/use.obj'] = link['line_object'](b'start', b'tail')
    sources['/strong.obj'] = link['standard'](b'\xb8\x63\0\0\0\xc3',
        [coff['SYMBOL'].pack(b'leaf', 0, 1, 32, 2, 0)], section=b'.text', flags=link['CODE'])
    sources['/shadow.obj'] = link['standard'](bytes(4), [
        coff['SYMBOL'].pack(b'.weak.x', 0, 1, 0, 3, 0), coff['SYMBOL'].pack(b'x', 0, 1, 0, 2, 0)])
    sources['/sig.obj'] = address_significance()
    sources['/weaks'] = b'lea*\n!leap*\n'
    sources['/hide'] = b'public_*\n'
    sources['/expose'] = b'private_*\n'
    sources['/unused'] = b'public_*\nspare\n.text\n'
    sources['/empty'] = b''
    sources['/asset'] = b'K64\x00\xff'
    sources['/patch'] = struct.pack('<III', 19, 23, 0xff00ff00)
    sources['/tiny'] = b'x'
    sources['/ptr.obj'] = link['standard'](bytes(8), [
        coff['SYMBOL'].pack(b'ptr', 0, 1, 0, 2, 0)], [(0, 0, 1)])
    sources['/unit.obj'] = subprocess.check_output([
        os.environ.get('CLANG', 'clang'), '-target', 'x86_64-pc-windows-msvc', '-ffreestanding',
        '-O1', '-fno-addrsig', '-fno-asynchronous-unwind-tables', '-c', '-x', 'c', '-', '-o', '-'],
        input=b'volatile int public_value=42, spare; static volatile int private_value=11;\n'
              b'int start(void) {return public_value+private_value;}\n')
    sources['/consumer.obj'] = link['standard'](b'\x0f\xb6\x05'+bytes(4)+b'\xc3', [
        coff['SYMBOL'].pack(b'start', 0, 1, 32, 2, 0),
        coff['SYMBOL'].pack(b'asset', 0, 0, 0, 2, 0)], [(3, 1, 4)], section=b'.text', flags=link['CODE'])
    sources['/code'] = coff_section(sources['/unit.obj'], b'.text')[2]
    tools_used = ('/SYS/DEVELOP/OBJCOPY', '/SYS/DEVELOP/STRIP', '/SYS/DEVELOP/CLINK', '/SYS/DEVELOP/AR')
    manifest = suite['fixture_manifest'](suite['builder'], suite['ROOT']/'user/desktop-manifest.json')
    extra = {p: manifest[p] for p in tools_used}
    for i, (name, data) in enumerate(sources.items()):
        path = work/f'src{i}'
        path.write_bytes(data)
        extra[name] = path
    copy, strip, clink, archive = ('!'+p+' ' for p in tools_used)
    clink += '--no-undefined '
    add = ('--add-symbol newtag=1,before=.bf --add-symbol alias=.text:6,global,function,before=need '
           '--redefine-sym leaf=renamed_target ')
    cases = [
        (clink+'/line0.obj /line1.obj /line2.obj -o /merged.obj', 0),
        (clink+'/pad.obj /line0.obj /line1.obj /lineB.obj -o /big.obj', 0),
        (copy+add+'/merged.obj /named.obj', 0),
        (copy+'-R .data '+add+'/big.obj /large.obj', 0),
        (copy+'--prefix-symbols demo_ /line2.obj /prefix.obj', 0),
        (copy+'-N tail /line2.obj /single.obj', 0),
        (copy+'-x /merged.obj /nolocal.obj', 0),
        (strip+'-x -K tail /lineB.obj -o /kept.obj', 0),
        (copy+'--prefix-symbols p_ /byname.obj /prefixed.obj', 0),
        (copy+'--add-symbol pad=1,before=.bf /adjacent.obj /gap.obj', 0),
        (clink+'/line0.obj /line1.obj /gap.obj -o /linkedgap.obj', 0),
        (copy+'-N tail /adjacent.obj /droptail.obj', 0),
        (copy+'-N .bf /merged.obj /nobegin.obj', 0),
        (strip+'-N .lf /byname.obj -o /nocount.obj', 0),
        (copy+'-w -N .[le]f /adjacent.obj /begin.obj', 0),
        (strip+'-S /adjacent.obj -o /nomarks.obj', 0),
        (copy+'--extract-symbol /large.obj /symbols.obj', 0),
        (strip+'-S -o /lean.obj /named.obj', 0),
        (copy+'-g /large.obj /leanbig.obj', 0),
        (strip+'--strip-unneeded /large.obj -o /needed.obj', 0),
        (strip+'-s /named.obj -o /raw.obj', 0),
        (copy+'--add-symbol extra=1,before=limit /limit.obj /max.obj', 0),
        (copy+'-N limit /limit.obj /none.obj', 0),
        (archive+'rcsTP /lines.a lineB.obj line1.obj', 0),
        (copy+'--redefine-sym leaf=renamed_target /lines.a /renamed.a', 0),
        (strip+'-S /renamed.a -o /clean.a', 0),
        (clink+'/line0.obj /renamed.a -o /fromlib.obj', 0),
        (clink+'/line0.obj /clean.a -o /fromlean.obj', 0),
        (clink+'/large.obj -o /relinked.obj', 0),
        (clink+'/lean.obj -o /nodebug.obj', 0),
        (copy+'-w --localize-symbols /hide --globalize-symbols /expose '
              '--strip-unneeded-symbols /unused /unit.obj /scope.obj', 0),
        (copy+'-G start --strip-unneeded-symbol need /line0.obj /ref.obj', 0),
        (copy+'-G api --globalize-symbol hidden --strip-unneeded-symbol hidden '
              '--add-symbol api=0,global,before=hidden /weak.obj /fallback.obj', 0),
        (copy+'--redefine-sym public_value=detail -G start --globalize-symbol private_value '
              '--strip-unneeded-symbol spare /unit.obj /select.obj', 0),
        (strip+'-S /scope.obj -o /release.obj', 0),
        (clink+'/scope.obj -o /partial.obj', 0),
        (archive+'rcs /scope.a /lineB.obj', 0),
        (copy+'-L leaf --globalize-symbol tail /scope.a /changed.a', 0),
        (copy+'--add-section .resource.bytes=/asset --set-section-flags .resource.bytes=alloc,load,readonly,data '
              '--add-symbol asset=.resource.bytes:0,global /unit.obj /packed.obj', 0),
        (copy+'--update-section .resource.bytes=/patch --dump-section .resource.bytes=/old '
              '--rename-section .resource.bytes=.stored /packed.obj /patch.obj', 0),
        (copy+'--dump-section .stored=/after /patch.obj /ident.obj', 0),
        (copy+'--dump-section .data=/init --update-section .data=/patch '
              '--update-section .text=/code /unit.obj /newdata.obj', 0),
        (copy+'--update-section .data=/patch /ptr.obj /longptr.obj', 0),
        (copy+'--update-section .stored=/asset /patch.obj /small.obj', 0),
        (copy+'--dump-section .stored=/saved -R .stored /small.obj /restored.obj', 0),
        (clink+'/patch.obj -o /reslink.obj', 0),
        (strip+'-S /packed.obj -o /reslean.obj', 0),
        (copy+'--add-section .resource.bytes=/asset --add-symbol asset=.resource.bytes:0,global '
              '/scope.a /assets.a', 0),
        (copy+'--update-section .resource.bytes=/patch /assets.a /patched.a', 0),
        (clink+'/consumer.obj /patched.a -o /useres.obj', 0),
        (copy+'--add-section .meta=/asset --add-section .vendor=/patch /lineB.obj /metadata.obj', 0),
        (copy+'--add-section .extra=/empty /unit.obj /empty.obj', 0),
        (copy+'--update-section .extra=/asset /empty.obj /grown.obj', 0),
        (copy+'--update-section .extra=/empty /grown.obj /cleared.obj', 0),
        (copy+'--dump-section .meta=/meta --dump-section .vendor=/vendor /metadata.obj', 0),
        (copy+'--update-section .data=/tiny --dump-section .text=/old /unit.obj /scope.obj', 1),
        (copy+'--update-section .data=/asset /ptr.obj /scope.obj', 1),
        (copy+'--update-section .text=/asset /unit.obj /scope.obj', 1),
        (copy+'--update-section .text=/code /choice.obj /scope.obj', 1),
        (copy+'--update-section .llvm_addrsig=/asset /sig.obj /scope.obj', 1),
        (copy+'--update-section .data=/patch -R .data /unit.obj /scope.obj', 1),
        (copy+'--dump-section .bss=/old /unit.obj /scope.obj', 1),
        (copy+'--dump-section .missing=/old /unit.obj /scope.obj', 1),
        (copy+'--dump-section .data=/patch --add-section .meta=/patch /unit.obj /scope.obj', 1),
        (copy+'--add-section .data=/asset /unit.obj /scope.obj', 1),
        (copy+'--add-section .new=/asset --rename-section .data=.new /unit.obj /scope.obj', 1),
        (copy+'--long-section-names disable --add-section .metadata=/asset '
              '--add-section .metadata2=/patch /unit.obj /scope.obj', 1),
        (copy+'--add-section .meta=/asset --set-section-flags .meta=alloc /unit.obj /scope.obj', 1),
        (clink+'/use.obj /changed.a -o /promote.obj', 0),
        (copy+'--strip-unneeded-symbol pick /choice.obj /keepkey.obj', 0),
        (copy+'-L pick /choice.obj /scope.obj', 1),
        (copy+'--globalize-symbol local /dup.obj /scope.obj', 1),
        (copy+'--localize-hidden /unit.obj /scope.obj', 1),
        (copy+'-W public_value /unit.obj /weakdata.obj', 0),
        (copy+'-w --weaken-symbols /weaks /merged.obj /weakfn.obj', 0),
        (copy+'--weaken-symbol leaf /lineB.obj /weakbig.obj', 0),
        (copy+'-W leaf --add-symbol hook=.text:12,weak,function,before=leaf /merged.obj /both.obj', 0),
        (copy+'--weaken -L need /merged.obj /weakall.obj', 0),
        (copy+'-W first /sig.obj /grow.obj', 0),
        (copy+'-W leaf /weakfn.obj /again.obj', 0),
        (strip+'-S /weakfn.obj -o /leanweak.obj', 0),
        (clink+'/weakfn.obj -o /weaklink.obj', 0),
        (clink+'/weakfn.obj /strong.obj -o /override.obj', 0),
        (archive+'rcs /orig.a /merged.obj', 0),
        (copy+'-W leaf /orig.a /weak.a', 0),
        (copy+'-W pick /choice.obj /scope.obj', 1),
        (copy+'-W x /shadow.obj /scope.obj', 1),
        (copy+'-W leaf --add-symbol .weak.leaf=0 /lineB.obj /scope.obj', 1),
        (copy+'-N public_value /unit.obj /scope.obj', 1),
        (copy+'--globalize-symbols /expose /unit.obj /expose', 1),
        (copy+'--reverse-bytes=2 /line2.obj /named.obj', 1),
        (copy+'--redefine-sym .bf=oops /line2.obj /named.obj', 1),
        (copy+'--redefine-sym .ef=oops /byname.obj /named.obj', 1),
        (copy+'-N need /merged.obj /named.obj', 1),
    ]
    for path in sources:
        if path.startswith('/lnerr'):
            cases.extend([(copy+path+' /named.obj', 1), (strip+'-S -o /large.obj '+path, 1)])
    logs = suite['run_batch'](work, bin_dir, extra, [cmd for cmd,_ in cases])
    for (cmd, expected), (status, output) in zip(cases, logs, strict=True):
        assert status == expected, (cmd, expected, status, output[:300])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    for name, data in sources.items():
        assert read(name) == data, name
    records = runpy.run_path(str(HERE/'check-objcopy-coff-symbol.py'))['records']
    for path, private in (('/scope.obj','public_value'), ('/select.obj','detail'),
                          ('/release.obj','public_value')):
        symbols = records(read(path))
        assert symbols[private][4] == 3 and symbols['private_value'][4] == 2
        assert symbols['start'][4] == 2 and 'spare' not in symbols
        assert symbols['.text'][4] == 3 and symbols['.text'][5]
    assert records(read('/ref.obj'))['need'][2:5] == (0, 32, 2)
    fallback = records(read('/fallback.obj'))
    assert fallback['common'][1:5] == (8, 0, 0, 2) and fallback['hidden'][4] == 3
    assert fallback['weak'][4] == 105 and fallback['hidden'][0] == 2
    assert struct.unpack_from('<II', fallback['weak'][5]) == (2, 3)
    assert records(read('/keepkey.obj'))['pick'][4] == 2
    members, exports = ar['inspect'](read('/changed.a'))
    assert [name for name,_ in exports] == ['tail']
    symbols = records(members[0][1])
    assert symbols['leaf'][4] == 3 and symbols['tail'][4] == 2
    verify_debug(members[0][1], (0,6))
    verify_debug(read('/promote.obj'), (0,6,12))
    print('PASS AMD64 Clang symbol scopes, relocation protection, BigObj export index and CLINK extraction')

    assert read('/old') == read('/saved') == read('/meta') == sources['/asset']
    assert read('/after') == read('/vendor') == sources['/patch']
    assert read('/ident.obj') == read('/patch.obj')
    assert read('/init') == coff_section(read('/unit.obj'), b'.data')[2]
    assert 'asset' not in records(read('/restored.obj'))
    for path in ('packed', 'reslean', 'patch', 'reslink', 'small'):
        data = read('/'+path+'.obj')
        old = path in ('packed', 'reslean')
        idx, header, raw = coff_section(data, b'.resource.bytes' if old else b'.stored')
        assert raw == sources['/asset' if old or path=='small' else '/patch']
        assert records(data)['asset'][1:5] == (0, idx, 0, 2)
        if path != 'reslink':
            assert header[9] == 0x40100040
    updated = read('/newdata.obj')
    assert coff_section(updated, b'.data')[2] == sources['/patch']
    assert coff_section(updated, b'.text')[2] == sources['/code']
    assert struct.unpack_from('<IHHI', records(updated)['.data'][5]) == (12, 0, 0, 0)
    ptr = read('/longptr.obj')
    _, h, raw = coff_section(ptr, b'.data')
    assert raw == sources['/patch'] and h[7] == 1
    assert struct.unpack_from('<IIH', ptr, h[5]) == (0, records(ptr)['ptr'][0], 1)
    for path, expected in (('/assets.a','/asset'), ('/patched.a','/patch')):
        members, exports = ar['inspect'](read(path))
        assert [name for name,_ in exports] == ['leaf','asset']
        data = members[0][1]
        idx, _, raw = coff_section(data, b'.resource.bytes')
        assert idx == records(data)['asset'][2] and raw == sources[expected]
        verify_debug(data, (0,6))
    for name in ('empty', 'grown', 'cleared'):
        _, h, raw = coff_section(read('/'+name+'.obj'), b'.extra')
        assert raw == (sources['/asset'] if name=='grown' else b'')
        assert bool(h[4]) == bool(raw)
    linked = read('/useres.obj')
    idx, _, raw = coff_section(linked, b'.resource.bytes')
    assert raw == sources['/patch'] and records(linked)['asset'][2] == idx
    verify_debug(read('/metadata.obj'), (0,6))
    print('PASS AMD64 Clang and BigObj section files, auxiliary sizes, relocations, archive exports and rollback')

    def weak_alias(data, name):
        names = records(data)
        alias, private = names[name], names['.weak.'+name]
        assert alias[1:5] == (0, 0, private[3], 105) and private[4] == 3
        assert struct.unpack_from('<II', alias[5]) == (private[0], 3)
        return alias[0]

    weak_alias(read('/weakdata.obj'), 'public_value')
    weak_alias(read('/weakbig.obj'), 'leaf')
    verify_debug(read('/weakbig.obj'), (0,6))
    assert weak_alias(read('/both.obj'), 'hook')+3 == weak_alias(read('/both.obj'), 'leaf')
    for name in ('weakfn', 'weakall', 'again', 'leanweak', 'both'):
        data = read('/'+name+'.obj')
        alias = weak_alias(data, 'leaf')
        rel = SECTION.unpack_from(data, 20)[5]
        assert struct.unpack_from('<IIH', data, rel+10) == (7, alias, 4)
        verify_debug(data, (0,6,12,18), stripped=name=='leanweak')
    weak_alias(read('/weakall.obj'), 'start')
    assert records(read('/weakall.obj'))['need'][4] == 3
    verify_debug(read('/weaklink.obj'), (0,6,12,18))
    override = read('/override.obj')
    idx, value, sec, kind, storage, _ = records(override)['leaf']
    assert (value, sec, kind, storage) == (20, 1, 32, 2)
    assert struct.unpack_from('<IIH', override, SECTION.unpack_from(override, 20)[5]+10) == (7, idx, 4)
    members, exports = ar['inspect'](read('/weak.a'))
    assert [name for name,_ in exports] == ['start','need']
    assert members[0][1] == read('/weakfn.obj')
    data = read('/grow.obj')
    assert weak_alias(data, 'first') == 0
    sig = SECTION.unpack_from(data, 60)
    assert sig[3] == 3 and data[sig[4]:sig[4]+3] == b'\0\x81\x01'
    assert records(data)['last'][0] == 129
    assert struct.unpack_from('<IIH', data, SECTION.unpack_from(data, 20)[5]) == (0, 129, 1)
    print('PASS AMD64 weak function and data defaults, strong override, ULEB128 growth and archive index')
    for name in ('named', 'large', 'fromlib', 'relinked'):
        data = read('/'+name+'.obj')
        assert b'renamed_target\0' in data
        verify_debug(data, (0, 6, 12, 18))
    verify_debug(read('/single.obj'), (0,))
    verify_debug(read('/prefix.obj'), (0, 6))
    verify_debug(read('/nolocal.obj'), (0, 6, 12))
    for name in ('kept', 'prefixed', 'gap'):
        verify_debug(read('/'+name+'.obj'), (0, 6))
    verify_debug(read('/linkedgap.obj'), (0, 6, 12, 18))
    verify_debug(read('/droptail.obj'), (0,))
    verify_debug(read('/nobegin.obj'), (0, 6, 12, 18), markers=b'')
    verify_debug(read('/nocount.obj'), (0, 6), markers=b'be')
    verify_debug(read('/begin.obj'), (0, 6), markers=b'b')
    for name in ('lean', 'leanbig', 'needed', 'raw', 'nodebug', 'nomarks'):
        verify_debug(read('/'+name+'.obj'), (), stripped=True)
    # The ordinary COFF flag belongs to STRIP output. A subsequent
    # partial link emits a new file header, while BigObj has no such bit.
    for name in ('lean', 'raw'):
        assert HEADER.unpack_from(read('/'+name+'.obj'))[6] & 0x204 == 0x204
    verify_debug(read('/symbols.obj'), (), extracted=True)
    assert HEADER.unpack_from(read('/raw.obj'))[4] == 0
    maximum = read('/max.obj')
    sec = SECTION.unpack_from(maximum, 20)
    assert sec[8] == 65535 and struct.unpack_from('<IH', maximum, sec[6]) == (1, 0)
    assert maximum[sec[6]+6:sec[6]+6*65535] == sources['/limit.obj'][67:61+6*65535]
    assert SECTION.unpack_from(read('/none.obj'), 20)[6:9] == (0, 0, 0)
    assert read('/lines.a').startswith(b'!<thin>\n')
    for lib in ('renamed.a','clean.a'):
        members, exports = ar['inspect'](read('/'+lib))
        assert [sym for sym,_ in exports] == ['renamed_target','need']
        for (_, objdata), offsets in zip(members, ((0,6),(0,)), strict=True):
            verify_debug(objdata, offsets, stripped=lib=='clean.a')
    print(f'PASS {len(cases)} AMD64 line commands, mixed BigObj, edits, stripping, archives and rollback')
    if tools:
        for name in ('named', 'large', 'lean', 'leanbig'):
            path = work/(name+'.obj')
            path.write_bytes(read('/'+path.name))
            output = subprocess.check_output([tools/'llvm-readobj','--sections','--symbols',path],text=True)
            assert 'renamed_target' in output
            assert ('LineNumberCount: 12' in output) == (not name.startswith('lean'))
            assert ('PointerToLineNumber:' in output) == (not name.startswith('lean'))
        for name in ('packed', 'newdata', 'metadata'):
            path = work/(name+'.obj')
            path.write_bytes(read('/'+path.name))
            output = subprocess.check_output([tools/'llvm-readobj','--sections','--symbols','--relocations',path],
                                             text=True)
            assert {'packed': '.resource.bytes', 'newdata': 'private_value', 'metadata': '.vendor'}[name] in output
        if (tools/'lld-link').is_file():
            link['compare_text'](work, read, ('scope','select','release','partial','weakdata',
                                              'newdata','restored','packed','reslean','reslink'),
                                 tools/'lld-link', ('/unit.obj',))
            link['compare_text'](work, read, ('useres',), tools/'lld-link', ('/consumer.obj','/patched.a'))
            link['compare_text'](work, read, ('override',), tools/'lld-link', ('/weakfn.obj','/strong.obj'))
            link['compare_text'](work, read, ('named','large','lean','leanbig','needed','fromlib',
                                             'fromlean','relinked','nodebug','nolocal','nobegin','linkedgap',
                                             'weakfn','weaklink','leanweak','again','both'),
                                 tools/'lld-link', ('/line0.obj','/line1.obj','/line2.obj'))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=suite['ROOT']/'build/fasm2')
    group = parser.add_mutually_exclusive_group()
    group.add_argument('--require-llvm', action='store_true')
    group.add_argument('--no-llvm', action='store_true')
    args = parser.parse_args()
    tools = None if args.no_llvm else runpy.run_path(str(HERE/'check-objcopy-bsd.py'))['llvm_tools']()
    if tools and not (tools/'llvm-readobj').is_file():
        tools = None
    if args.require_llvm and not tools:
        parser.error('Set LLVM_BIN to the directory containing llvm-readobj')
    with tempfile.TemporaryDirectory(prefix='k64-objcopy-coff.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), tools)
    with tempfile.TemporaryDirectory(prefix='k64-objcopy-lines.', dir='/tmp') as tmp:
        check_lines(Path(tmp), args.bin_dir.resolve(), tools)
