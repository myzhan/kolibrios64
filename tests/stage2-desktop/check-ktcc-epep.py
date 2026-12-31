#!/usr/bin/env python3
"""Compile the original EPEP report and inspect COFF and PE files inside K64."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

HERE = Path(__file__).resolve().parent
clink = runpy.run_path(str(HERE/'check-ktcc-clink.py'))
pe = runpy.run_path(str(HERE/'check-epep.py'))['pe']
suite = clink['suite']
ROOT = suite['ROOT']
SDK = suite['SDK']
PROJECT = SDK+'CLINK/EPEP/'
RECIPE = SDK+'BUILD/EPEP.RSP'
NATIVE = '/SYS/DEVELOP/EPEP'
LINKER = '/SYS/DEVELOP/CLINK'
WIDE = (0x234560000, 0x100002000, 0x456780000, 0x200003000)


def check(work, bin_dir):
    manifest = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    files = {p.upper(): v for p, v in manifest.items()}
    extra = {p: files[p] for p in (LINKER, NATIVE, RECIPE, SDK+'CLINK/LICENSE')}
    paths = {'EXAMPLE.C': 'epep/upstream/example.c', 'K64.C': 'epep/k64/k64.c',
             'EPEP.H': 'clink/upstream/epep/epep.h'}
    for name, path in paths.items():
        key = PROJECT+name
        extra[key] = files[key]
        assert Path(files[key]).read_bytes() == (ROOT/'user'/path).read_bytes()

    inputs = clink['samples'](False)
    inputs['drv.obj'] = clink['assemble'](work, 'drv.obj', clink['PROVIDER'])
    inputs['use.obj'] = clink['assemble'](work, 'use.obj', clink['CALLER'])
    inputs['wide.obj'] = clink['assemble'](work, 'wide.obj', '''format MS64 COFF
section '.text' code readable executable align 16
public sample_function_64
sample_function_64:
    mov rax, 0x123456789abcdef
    ret
section '.data' data readable writeable align 8
    dq sample_function_64
''')
    # Inspect an actual fasm2 PE32+ image without executing it. Both the
    # load address and stack reserve require more than 32 bits.
    inputs['program.exe'] = clink['assemble'](work, 'program.exe', '''format PE64 console at 0x1c0000000
entry start
stack 0x201000000, 0x4000
section '.text' code readable executable
start:
    xor eax, eax
    ret
section '.data' data readable writeable
    dq start
section '.reloc' fixups data readable discardable
''')
    image = inputs['program.exe']
    header = struct.unpack_from('<I', image, 60)[0]+24
    assert struct.unpack_from('<Q', image, header+24)[0] == 0x1c0000000
    assert struct.unpack_from('<Q', image, header+72)[0] == 0x201000000
    for bits in (32, 64):
        data = bytearray(pe(bits == 64))
        struct.pack_into('<HI', data, 88+50, 13, 0x12345678)
        if bits == 64:
            struct.pack_into('<4Q', data, 88+72, *WIDE)
        inputs[f'pe{bits}.dll'] = bytes(data)
    inputs['short.obj'] = inputs['a.obj'][:-2]
    inputs['short.dll'] = inputs['pe64.dll'][:96]
    inputs['text.txt'] = b'not COFF'
    for name, data in inputs.items():
        path = work/name
        path.write_bytes(data)
        extra['/'+name] = path

    # Exercise the untouched example too. Its original int shifts and %x
    # conversions do not preserve PE32+ pointers. Use the LP64 recipe there.
    cases = [
        ('@'+RECIPE.lower()+' -MD -o /ep', 0, b'TCC: /ep'),
        ('-Werror -run '+PROJECT.lower()+'example.c /b.obj', 0, b'COFF File Header:'),
        ('!/ep', 0, b'Usage:'),
        ('!'+LINKER+' --no-undefined /drv.obj /use.obj -o /linked.obj', 0, b''),
    ]
    objects = ('a.obj', 'b.obj', 'rel.obj', 'use.obj', 'linked.obj', 'wide.obj')
    images = ('pe32.dll', 'pe64.dll')
    for name in objects+images+('program.exe',):
        for exe in ('/ep', NATIVE):
            cases.append(('!'+exe+' /'+name, 0, b'COFF File Header:'))
    cases.extend([('!/ep /missing.obj', 1, b'File not found:'),
                  ('!/ep /short.obj', 1, b'invalid'),
                  ('!/ep /short.dll', 1, b'invalid'),
                  ('!/ep /text.txt', 1, b'invalid')])
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _, _ in cases], memory=256)
    logs = {}
    for (cmd, code, marker), (status, log) in zip(cases, results, strict=True):
        assert status == code and marker in log, (cmd, status, log[-650:])
        logs[cmd] = log
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    image = fs.read('/ep')
    assert image.startswith(b'K64APP01') and image != fs.read(NATIVE)
    deps = fs.read('/ep.d').upper()
    for key in (RECIPE, *(PROJECT+name for name in paths)):
        assert key.encode() in deps, (key, deps)
    for name, data in inputs.items():
        assert fs.read('/'+name) == data
    print('PASS guest KTCC direct example.c and @epep.rsp,', len(image), 'bytes')

    def reports(name):
        return logs['!/ep /'+name], logs['!'+NATIVE+' /'+name]

    assert results[1][1] == reports('b.obj')[0]
    for name in objects:
        actual, reference = reports(name)
        assert actual == reference, (name, actual[:350], reference[:350])
    clink['verify_pair'](fs.read('/linked.obj'), inputs['drv.obj'], inputs['use.obj'], stock=False)
    joined = reports('linked.obj')[0]
    assert all(x in joined for x in (b'_provider_function', b'EXPORTS', b'Type: 0014', b'Type: 0006'))
    wide = reports('wide.obj')[0]
    assert b'Machine:              8664' in wide and b'sample_function_64' in wide and b'Type: 0001' in wide
    print('PASS six byte-exact installed EPEP reports, FASM i386 and AMD64 objects, Clink symbols/relocations')

    real, reference = reports('program.exe')
    assert real == reference
    for field in (b'00000001c0000000', b'0000000201000000', b'IMAGE_REL_BASED_DIR64'):
        assert field in real
    print('PASS fasm2 PE64 image with >4 GiB base and stack reserve, byte-exact report')

    for i, name in enumerate(images):
        actual, reference = reports(name)
        # The installed viewer additionally prints export aliases and names
        # ordinal-only imports. Compare full headers and ordinary fields.
        prefix = b'Import Directory Table:'
        assert actual.partition(prefix)[0] == reference.partition(prefix)[0], name
        fields = [b'demo.dll', b'Alias', b'(helper.Call)', b'test.dll', b'(Call)', b'Offset: 123 (291)',
                  b'DIR64' if i else b'HIGHLOW', b'0000000180000000' if i else b'0000000000400000',
                  b'8000000000000025' if i else b'0000000080000025']
        if i:
            fields.extend(f'{v:016x}'.encode() for v in WIDE)
        for field in fields:
            assert field in actual and field in reference, (name, field)
    print('PASS PE32 and PE32+ headers, full-width pointers, imports, forwarder, base relocations and errors')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-epep.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
