#!/usr/bin/env python3
"""Rewrite real Clang objects and high-numbered ELF64 groups on a 128 MiB guest."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
wide = runpy.run_path(str(HERE / 'check-ktcc-sections.py'))
group = runpy.run_path(str(HERE / 'check-objcopy-group.py'))
suite = wide['suite']
LIMIT = 0xfeff
SECTION = group['SECTION']
Object = group['Object']
COPY = '!/PROGRAMS/OBJCOPY.BIN '
STRIP = '!/PROGRAMS/STRIP.BIN '


def compile_c(n):
    lines = [f'volatile int data{i}={i}; __attribute__((noinline)) '
             f'int read{i}(void) {{ return data{i}; }}' for i in range(1, n+1)]
    lines.append(f'int total(void) {{return read1()+read{n}()-({n-41});}}')
    return subprocess.check_output([os.environ.get('CLANG', 'clang'),
        '-target', 'x86_64-unknown-linux-gnu', '-ffreestanding', '-O1',
        '-ffunction-sections', '-fdata-sections', '-fno-asynchronous-unwind-tables',
        '-x', 'c', '-c', '-', '-o', '-'], input='\n'.join(lines).encode())


def high_indices(unit, count):
    """Put empty .comment sections before the real sections. Move indices
    in sh_link, sh_info, st_shndx, e_shstrndx and every group member."""
    obj = Object(unit)
    shift = count-len(obj.headers)
    assert shift > 0
    data = bytearray(unit[:obj.start])
    strings, = struct.unpack_from('<H', unit, 62)
    struct.pack_into('<HH', data, 60, count, strings+shift)
    comment = obj.headers[obj.names.index('.comment')][0]
    data += bytes(64) + SECTION.pack(comment, 1, 0, 0, 0, 0, 0, 0, 1, 0)*shift
    for h in obj.headers[1:]:
        section = list(h)
        if section[6]:
            section[6] += shift
        if h[1] == 4:  # RELA target; a group's sh_info is a symbol index
            section[7] += shift
        if h[1] == 2:
            for p in range(h[4]+6, h[4]+h[5], 24):
                i, = struct.unpack_from('<H', data, p)
                if 0 < i < 0xff00:
                    struct.pack_into('<H', data, p, i+shift)
        if h[1] == 17:
            for p in range(h[4]+4, h[4]+h[5], 4):
                i, = struct.unpack_from('<I', data, p)
                struct.pack_into('<I', data, p, i+shift)
        data += SECTION.pack(*section)
    return data


def check(work, bin_dir):
    root = suite['ROOT']
    files = suite['fixture_manifest'](suite['builder'], root / 'user/desktop-manifest.json')
    extra = {p: files[p] for p in ('/PROGRAMS/OBJCOPY.BIN', '/PROGRAMS/STRIP.BIN')}
    unit = compile_c(400)
    c = Object(unit)
    assert len(c.headers) > 1024 and '.data.data400' in c.names
    group_unit = wide['compile_unit']('group_sum', 1)
    original = Object(group_unit)
    assert len(original.groups) == 400
    high = high_indices(group_unit, LIMIT-1)
    # The second group owner has the same low byte as the first.
    bad_group = wide['cross_group'](group_unit)
    bad_sym = bytearray(unit)
    table = c.headers[c.names.index('.symtab')]
    struct.pack_into('<H', bad_sym, table[4]+24+6, 0xff00)
    member = group['member']
    archive = (group['MAGIC'] + member('/', bytes(4)) + member('data.o/', unit)
               + member('group.o/', group_unit) + member('tiny.o/', compile_c(1))
               + member('again.o/', unit))
    for name, data in {
        'unit.o': unit, 'high.o': high, 'reserved.o': high_indices(group_unit, LIMIT+1),
        'badgroup.o': bad_group, 'badsym.o': bad_sym, 'mixed.a': archive,
        'note': b'final slot',
        'main.c': b'''int answer(void); int group_sum(void);
            int identity(int x) {return x;}
            int main(void) {return answer()==42 && group_sum()==80200 ? 42 : 1;}
        '''
    }.items():
        path = work / name
        path.write_bytes(data)
        extra['/'+name] = path
    cases = [
        (COPY+'--redefine-sym total=answer --rename-section .data.data400=.data.last /unit.o /renamed.o', 0),
        (STRIP+'--strip-unneeded -o /clean.o /renamed.o', 0),
        (COPY+'--add-section .extra=/note /high.o /full.o', 0),
        # Create a writable sentinel in the guest. Manifest inputs are read-only.
        (COPY+'--dump-section .extra=/guard /full.o', 0),
        (COPY+'--add-section .over=/note /full.o /over.o', 0),
        (STRIP+'-S -R .comment -R .extra -o /compact.o /full.o', 0),
        ('/main.c /clean.o /compact.o -o /test.bin', 0), ('!/test.bin', 42),
        (STRIP+'-S -o /slim.a /mixed.a', 0),
        (STRIP+'-s -o /guard /badgroup.o', 1),
        (COPY+'/badsym.o /guard', 1),
        (COPY+'/reserved.o /guard', 1),
    ]
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _ in cases], memory=128)
    for (cmd, expected), (status, log) in zip(cases, results):
        assert status == expected, (cmd, status, log[:300])
        if expected == 1:
            assert b'invalid or unsupported ELF64 input' in log, (cmd, log[:300])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert read('/guard') == b'final slot' and read('/high.o') == high
    clean = Object(read('/clean.o'))
    assert len(clean.headers) > 1024
    names = {s[0]: s[4] for s in clean.syms}
    assert 'total' not in names and clean.names[names['answer']] == '.text.total'
    assert clean.names[names['data400']] == '.data.last'
    full = Object(read('/full.o'))
    assert len(full.headers) == LIMIT and full.headers[0] == (0,)*10
    assert full.names[-1] == '.extra' and full.payload(LIMIT-1) == b'final slot'
    over = read('/over.o')
    table, = struct.unpack_from('<Q', over, 40)
    assert struct.unpack_from('<H', over, 60) == (0,)
    assert SECTION.unpack_from(over, table) == (0,)*5+(LIMIT+1,)+(0,)*4
    added = SECTION.unpack_from(over, table+64*LIMIT)
    assert over[added[4]:added[4]+added[5]] == b'final slot'
    assert min(full.owners) > 0x8000 and min(g[0] for g in full.groups.values()) > 0x8000
    compact = Object(read('/compact.o'))
    assert 1024 < len(compact.headers) < 2048
    assert '.extra' not in compact.names and '.comment' not in compact.names
    for obj in (full, compact):
        assert obj.description() == original.description()
        assert obj.references() == original.references()
    print('PASS 65279 ELF sections, high COMDAT members, compaction, KTCC execution and rejected indices')

    records, index = group['archive'](read('/slim.a'))
    assert [n for n, _ in records] == ['data.o', 'group.o', 'tiny.o', 'again.o']
    assert records[0][1] == records[3][1] and len(Object(records[2][1]).headers) < 32
    assert Object(records[1][1]).description() == original.description()
    assert ('group_sum', 'group.o') in index and ('read400', 'again.o') in index
    print('PASS ELF section workspace reuse across large, grouped and tiny ar members on 128 MiB')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=suite['ROOT'] / 'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-obj-sections.', dir='/tmp') as tmp:
        check(Path(tmp), parser.parse_args().bin_dir.resolve())
