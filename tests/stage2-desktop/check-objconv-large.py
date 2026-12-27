#!/usr/bin/env python3
"""Check data sizes, symbol indices, COFF extended relocations and BigObj in a guest."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
clink = runpy.run_path(str(HERE/'check-clink.py'))
suite, ROOT = clink['suite'], clink['ROOT']
HEADER, SECTION, SYM, BIG = (clink[k] for k in ('HEADER', 'SECTION', 'SYM', 'BIG'))
sections = runpy.run_path(str(HERE/'check-ktcc-archives.py'))['sections']
CONV = '!/programs/objconv.bin '
COUNT = 65536
STRIDE = 0x100000001


def many_relocations():
    # Give each ADDR64 its own distinct target, including index 65536.
    data = b''.join(struct.pack('<Q', i*STRIDE) for i in range(COUNT))
    rel = struct.pack('<IIH', COUNT+1, 0, 0)
    rel += b''.join(struct.pack('<IIH', 8*i, i+1, 1) for i in range(COUNT))
    head = HEADER.pack(0x8664, 1, 0, 60+len(data)+len(rel), COUNT+1, 0, 0)
    sec = SECTION.pack(b'.data', 0, 0, len(data), 60, 60+len(data), 0,
                       65535, 0, clink['DATA'] | 0x01000000)
    symbols = b''.join(SYM.pack(f's{i:06x}'.encode(), i, 1, 0, 2, 0) for i in range(COUNT+1))
    return head+sec+data+rel+symbols+struct.pack('<I', 4)


def verify_tables(elf, coff):
    table = sections(elf)
    _, sym, strings, rela = [table[k][1] for k in ('.data', '.symtab', '.strtab', '.rela.data')]
    assert rela[5] == 24*COUNT and sym[5] >= 24*(COUNT+2)
    assert HEADER.unpack_from(coff)[:2] == (0x8664, 1)
    symbols = HEADER.unpack_from(coff)[3]
    data = SECTION.unpack_from(coff, 20)
    assert data[7] == 65535 and data[9] & 0x01000000
    assert struct.unpack_from('<IIH', coff, data[5]) == (COUNT+1, 0, 0)
    for i in range(COUNT):
        pos, info, value = struct.unpack_from('<QQq', elf, rela[4]+24*i)
        assert (pos, info & 0xffffffff, value) == (8*i, 1, i*STRIDE), i
        name = strings[4]+struct.unpack_from('<I', elf, sym[4]+24*(info >> 32))[0]
        expected = f's{i+1:06x}'.encode()+b'\0'
        assert elf[name:name+8] == expected, i
        pos, ref, kind = struct.unpack_from('<IIH', coff, data[5]+10*(i+1))
        assert (pos, kind) == (8*i, 1)
        assert coff[symbols+18*ref:symbols+18*ref+8] == expected, i
        assert struct.unpack_from('<Q', coff, data[4]+pos)[0] == i*STRIDE, i


def check(work, bin_dir):
    files = fixture_manifest(suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p: files[p] for p in ('/PROGRAMS/CLINK.BIN', '/PROGRAMS/OBJCONV.BIN')}
    data = bytes(range(256))*(9*4096)+b'last!'
    huge = clink['standard'](data, [SYM.pack(b'buffer', 0, 1, 0, 2, 0)])
    # Clink merges an ordinary COFF reference with this BigObj definition.
    # Use a long symbol name to exercise the new string table location.
    name = b'counter_value\0'
    big = struct.pack('<HHHHI16s16xIII', 0, 65535, 2, 0x8664, 78, clink['UUID'], 1, 104, 3)
    big += SECTION.pack(b'.data', 0, 0, 8, 96, 0, 0, 0, 0, clink['DATA'])+struct.pack('<Q', 42)
    big += BIG.pack(b'.data', 0, 1, 0, 3, 1)+struct.pack('<I16x', 8)
    big += BIG.pack(struct.pack('<II', 0, 4), 0, 1, 0, 2, 0)+struct.pack('<I', len(name)+4)+name
    refs = clink['standard'](bytes(8), [SYM.pack(b'pointer', 0, 1, 0, 2, 0),
                                      SYM.pack(struct.pack('<II', 0, 4), 0, 0, 0, 2, 0)],
                              [(0, 1, 1)])[:-4]+struct.pack('<I', 4+len(name))+name
    bad = bytearray(refs)
    struct.pack_into('<H', bad, 52, 65535)
    struct.pack_into('<I', bad, 56, clink['DATA'] | 0x01000000)
    struct.pack_into('<IIH', bad, 68, COUNT+1, 0, 0)
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    asm = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    obj = work/'example.o'
    subprocess.run([asm, "-iInclude 'fasm2.inc'", HERE/'ktcc-object.asm', obj],
                   env=dict(os.environ, INCLUDE=str(fork/'include')), check=True)
    record = bytearray(obj.read_bytes())
    offset = bytearray(record)
    table = sections(record)
    header, rel = table['.rela.text']
    struct.pack_into('<Q', record, header+56, 32)  # oversized Rela entry
    struct.pack_into('<Q', offset, rel[4], table['.text'][1][5]-1)  # field crosses section end
    sources = {
        'record.o': record, 'offset.o': offset,
        'full.obj': many_relocations(), 'huge.obj': huge, 'base.obj': refs, 'big.obj': big,
        'short.obj': bad, 'noid.obj': big[:12]+bytes(16)+big[28:],
        'check.c': b'extern long long *pointer, counter_value;\n'
                   b'int main(void){return pointer!=&counter_value || *pointer!=42;}\n',
        'keep.o': b'preserve',
    }
    for name, content in sources.items():
        path = work/name
        path.write_bytes(content)
        extra['/'+name] = path
    commands = [
        CONV+'-felf64 /full.obj /full.o',
        CONV+'-fcoff64 /full.o /back.obj',
        CONV+'-felf64 /huge.obj /huge.o',
        clink['LINK']+'--no-undefined /base.obj /big.obj -o /mix.obj',
        CONV+'-felf64 /mix.obj /mix.o',
        '/check.c /mix.o -o /go.bin',
        '!/go.bin',
        CONV+'-felf64 /short.obj /keep.o',
        CONV+'-felf64 /noid.obj /keep.o',
        CONV+'-fcoff64 /record.o /keep.o',
        CONV+'-fcoff64 /offset.o /keep.o',
    ]
    results = suite['run_batch'](work, bin_dir, extra, commands, memory=512)
    for cmd, (status, out) in zip(commands, results, strict=True):
        if cmd.endswith('/keep.o'):
            assert status and b'Error ' in out, (cmd, status, out[:400])
        else:
            assert status == 0, (cmd, status, out[:400])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    verify_tables(read('/full.o'), read('/back.obj'))
    print('PASS COFF to ELF64 to COFF, 65536 ADDR64 relocations and wide symbol indices')
    large = read('/huge.o')
    raw = sections(large)['.data'][1]
    assert large[raw[4]:raw[4]+raw[5]] == data
    print('PASS >9 MiB section converted byte for byte')
    assert read('/mix.obj')[:4] == bytes.fromhex('0000ffff')
    assert read('/keep.o') == b'preserve'
    print('PASS Clink BigObj through Objconv, KTCC link and native execution, malformed inputs refused')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-objconv-large.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
