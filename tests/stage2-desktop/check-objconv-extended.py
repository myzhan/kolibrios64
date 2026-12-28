#!/usr/bin/env python3
"""Check guest conversion from ELF64 with extended indices to AMD64 BigObj v2."""
import argparse
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
wide = runpy.run_path(str(HERE/'check-objconv-bigobj.py'))
ext = runpy.run_path(str(HERE/'check-ktcc-sections.py'))
ROOT, CONV, suite, SH, BIG, UUID, SYM, SEC = (wide[k] for k in
    ('ROOT', 'CONV', 'suite', 'SH', 'BIG', 'UUID', 'SYM', 'SECTION'))


def templates():
    # Keep the compiler's code, symbols, group and PLT32 relocations intact.
    # Add enough empty NOBITS headers to require wide COFF section references.
    obj = bytearray(ext['compile_unit']('left', 21, 1))
    start, table = ext['groups']['headers'](obj)
    assert start+len(table)*64==len(obj)
    strings = table[struct.unpack_from('<H', obj, 62)[0]]
    offset = obj.index(b'.comment\0', strings[4], strings[4]+strings[5])-strings[4]
    struct.pack_into('<H', obj, 60, len(table)+32768)
    # Reuse a string table suffix so the extra sections have a distinct
    # name and do not conflict with the compiler's PROGBITS section.
    return bytes(obj)+SH.pack(offset+1, 8, 3, 0, 0, 0, 0, 0, 1, 0)*32768


def grouped(pad=65536, count=65536):
    # Put two associated data sections beyond the 16-bit boundary. Only
    # the primary section defines the COMDAT signature. A large array of
    # pointers exercises overflow counts and offsets within one group.
    body = bytearray(64)
    labels = bytearray(b'\0')

    def section(name, typ, flags, data, link=0, info=0, align=8, entry=0):
        off = len(labels)
        labels.extend(name.encode()+b'\0')
        body.extend(bytes(-len(body) % align))
        pos = len(body)
        body.extend(data)
        return SH.pack(off, typ, flags, 0, pos, len(data), link, info, align, entry)

    first, second, rela = pad+6, pad+7, pad+8
    vals = [0, 0, first, second, first]
    symbols = b''.join(struct.pack('<IBBHQQ', idx, kind, 0, 65535 if sec>=0xff00 else sec, value, 0)
                       for (idx, kind, value), sec in zip([(0, 0, 0), (1, 16, 0),
                           (10, 17, 0), (15, 17, 0), (24, 33, 8)], vals))
    extra = struct.pack('<5I', *(i if i>=0xff00 else 0 for i in vals))
    strings = b'\0external\0lead\0pointers\0fallback\0'
    sym = section('.symtab', 2, 0, symbols, 2, 1, 8, 24)
    names = section('.strtab', 3, 0, strings, align=1)
    index = section('.symtab_shndx', 18, 0, extra, 1, 0, 4, 4)
    group = section('.group', 17, 0, struct.pack('<IIII', 1, first, second, rela), 1, 2, 4, 4)
    empty = section('.pad', 8, 3, b'')*pad
    lead = section('.primary', 1, 0x203, struct.pack('<QQ', 0, 42))
    refs = section('.associated', 1, 0x203, bytes(count*8))
    rel = section('.rela.associated', 4, 0x240,
                  b''.join(struct.pack('<QQq', 8*i, 2 << 32 | 1, 8) for i in range(count)),
                  1, second, 8, 24)
    shnames = section('.shstrtab', 3, 0, labels, align=1)
    body.extend(bytes(-len(body) % 8))
    n = pad+9
    struct.pack_into('<16sHHIQQQIHHHHHH', body, 0, b'\177ELF\2\1\1', 1, 62, 1, 0, 0, len(body),
                     0, 64, 0, 0, 64, 0 if n>=0xff00 else n, 5)
    zero = SH.pack(0, 0, 0, 0, 0, n if n>=0xff00 else 0, 0, 0, 0, 0)
    return bytes(body)+zero+sym+names+index+group+shnames+empty+lead+refs+rel


def broken():
    for _, data in ext['malformed']():
        yield data
    data = grouped(0, 2)
    start, = struct.unpack_from('<Q', data, 40)
    sym, group, rel = (SH.unpack_from(data, start+64*i)[4] for i in (1, 4, 8))
    for off, fmt, value in [
        (start+64*3+44, 'I', 1), (start+64*8+56, 'Q', 16), (sym+48+6, 'H', 65535),
        (sym+48, 'I', 1000), (sym+48+8, 'Q', 1 << 32), (start+64*6+48, 'Q', 16384),
        (start+64*7+24, 'Q', sym), (group, 'I', 7), (group+8, 'I', 6), (group+12, 'I', 9),
        (start+64*4+44, 'I', 1), (start+64*8+44, 'I', 0), (start+64*7+8, 'Q', 3),
        (rel, 'Q', 9), (rel+8, 'I', 9), (rel+12, 'I', 5), (rel+24, 'Q', 7),
        (rel+8, 'Q', 2 << 32 | 2),
    ]:
        bad = bytearray(data)
        struct.pack_into('<'+fmt, bad, off, value)
        if off==rel+8 and fmt=='Q':
            struct.pack_into('<q', bad, rel+16, 0x7fffffff)
        yield bad


class BigObj:
    def __init__(self, obj):
        sig1, sig2, version, cpu, _, uuid, n, start, count = BIG.unpack_from(obj)
        assert (sig1, sig2, version, cpu, uuid) == (0, 65535, 2, 0x8664, UUID)
        assert n>65500 and start>=56+n*40 and obj[28:44]==bytes(16)
        self.n, self.obj = n, obj
        strings = obj[start+20*count:]
        assert struct.unpack_from('<I', strings)[0] == len(strings)

        def string(offset):
            return strings[offset:strings.index(b'\0', offset)]

        self.index, self.symbols, self.aux = {}, {}, {}
        i = 0
        while i<count:
            at = start+i*20
            name, value, sec, typ, kind, aux = SYM.unpack_from(obj, at)
            name = string(struct.unpack_from('<I', name, 4)[0]) if name[:4]==bytes(4) else name.rstrip(b'\0')
            assert -1<=sec<=n and i+aux<count
            if kind==3 and aux:
                self.aux[sec] = obj[at+20:at+40]
                label = self.section(sec)[0]
                label = string(int(label[1:].rstrip(b'\0'))) if label.startswith(b'/') else label.rstrip(b'\0')
                assert label==name
            else:
                self.index[i] = name
                self.symbols[name] = (sec, value, kind, i)
            i += 1+aux
        assert len(self.aux)==self.n

    def section(self, i):
        return SEC.unpack_from(self.obj, 56+40*(i-1))


def verify(read, work, llvm):
    for name in ('/clang.obj', '/ktcc.obj'):
        data = read(name)
        obj = BigObj(data)
        assert obj.symbols[b'absolute'][:2] == (-1, 37) and obj.symbols[b'common'][:2] == (0, 4)
        assert len({obj.symbols[k][0] for k in (b'a', b'b', b'c', b'late')}) == 4
        assert min(obj.symbols[k][0] for k in (b'a', b'b', b'c', b'late'))>=0xff00
        sec = obj.section(obj.symbols[b'late'][0])
        assert sec[7]==4
        for i, target in enumerate((b'a', b'b', b'c', b'common')):
            pos, k, typ = struct.unpack_from('<IIH', data, sec[5]+10*i)
            assert typ==4 and obj.index[k]==target and data[sec[4]+pos:sec[4]+pos+4]==bytes(4)
        if llvm:
            path = work/name[1:]
            path.write_bytes(data)
            out = subprocess.run([llvm/'llvm-readobj', '--file-headers', '--relocations', path],
                                 capture_output=True, check=True)
            assert not out.stderr and out.stdout.count(b'IMAGE_REL_AMD64_REL32')==4
            out = subprocess.run([llvm/'llvm-nm', '--extern-only', path], capture_output=True, check=True)
            assert not out.stderr and b' T late' in out.stdout and b' A absolute' in out.stdout
    if llvm:
        print('PASS LLVM readobj and nm on BigObj files from Clang and KTCC ELF64')
    ext['inspect_extended'](read('/back.o'))
    data = read('/group.obj')
    if llvm:
        path = work/'group.obj'
        path.write_bytes(data)
        out = subprocess.run([llvm/'llvm-readobj', '--relocations', path], capture_output=True, check=True)
        assert not out.stderr and out.stdout.count(b'IMAGE_REL_AMD64_ADDR64 newlead')==65536
    obj = BigObj(data)
    primary, assoc = (obj.symbols[k][0] for k in (b'newlead', b'pointers'))
    assert primary==65537 and assoc==65538 and obj.aux[primary][14]==2
    assert struct.unpack_from('<HBBH', obj.aux[assoc], 12)==(1, 5, 0, 1)
    assert obj.symbols[b'fallback'][2]==105
    sec = obj.section(assoc)
    assert sec[7]==65535 and sec[9]&0x01001000==0x01001000
    assert struct.unpack_from('<IIH', data, sec[5]) == (65537, 0, 0)
    for i in range(65536):
        pos, k, typ = struct.unpack_from('<IIH', data, sec[5]+10*(i+1))
        assert (pos, obj.index[k], typ)==(8*i, b'newlead', 1)
        assert struct.unpack_from('<Q', data, sec[4]+pos)[0]==8
    data = read('/group.o')
    sections, names, symbols, relas = wide['inspect'](data)
    group = sections['.group'][1]
    assert names[group[7]]=='newlead' and symbols['fallback'][2]>>4==2
    assert struct.unpack_from('<4I', data, group[4])==(1, sections['.primary'][0],
              sections['.associated'][0], sections['.rela.associated'][0])
    assert len(relas['.rela.associated'])==65536 and relas['.rela.associated'][-1]==(524280, 'newlead', 1, 8)
    print('PASS COMDAT signature and associated sections, defined weak alias, 65536 high relocations')


def check(work, bin_dir, require):
    llvm = runpy.run_path(str(HERE/'check-objcopy-bsd.py'))['llvm_tools']()
    if require and not llvm:
        raise RuntimeError('LLVM tools not found')
    manifest = fixture_manifest(suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {'/PROGRAMS/OBJCONV.BIN': manifest['/PROGRAMS/OBJCONV.BIN']}
    inputs = {'ext.o': ext['extended_object'](), 'combo.o': grouped(),
              'run.c': b'extern int a,b,c,common; int late(void);'
                       b'int main(void) {a=10; b=20; c=8; common=4; return late();}',
              'check.c': b'int external; extern long long newlead[],*pointers[],fallback;'
                         b'int main(void){return pointers[65535]==newlead+1 && fallback==42 ? *pointers[0] : 1;}',
              'left.o': templates(), 'right.o': ext['compile_unit']('right', 9, 1),
              'main.c': b'int left(void);int right(void);int identity(int n){return n;}'
                        b'int main(void){return left()+right();}',
              'guard.obj': b'preserve'}
    cases = [(CONV+'-fcoff64 /ext.o /clang.obj', 0),
             ('-r /ext.o -o /part.o', 0), (CONV+'-fcoff64 /part.o /ktcc.obj', 0),
             (CONV+'-felf64 /ktcc.obj /back.o', 0), ('/run.c /back.o -o /go.bin', 0), ('!/go.bin', 42),
             (CONV+'-fcoff64 -nr:lead:newlead /combo.o /group.obj', 0),
             (CONV+'-felf64 /group.obj /group.o', 0), ('/check.c /group.o -o /g.bin', 0), ('!/g.bin', 42),
             (CONV+'-fcoff64 /left.o /left.obj', 0), (CONV+'-felf64 /left.obj /left2.o', 0),
             ('/main.c /left2.o /right.o -o /both.bin', 0), ('!/both.bin', 42)]
    for i, bad in enumerate(broken()):
        inputs[f'bad{i}.o'] = bad
        cases.append((CONV+f'-fcoff64 /bad{i}.o /guard.obj', None))
    for name, data in inputs.items():
        path = work/name
        path.write_bytes(data)
        extra['/'+name] = path
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _ in cases], memory=512, disk_mib=96)
    for (cmd, expected), (status, log) in zip(cases, results, strict=True):
        ok = status and b'Error ' in log if expected is None else status==expected
        assert ok, (cmd, status, log[:400])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert read('/guard.obj')==b'preserve' and read('/ext.o')==inputs['ext.o']
    print('PASS extended ELF64 and KTCC partial link through BigObj, including Clang C++ COMDAT selection')
    print(f'PASS {sum(expected is None for _, expected in cases)} invalid inputs refused without overwriting output')
    verify(read, work, llvm)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-objconv-ext.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.require_llvm)
