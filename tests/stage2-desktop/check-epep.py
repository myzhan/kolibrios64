#!/usr/bin/env python3
"""Compare native EPEP with the original Clink viewer and LLVM's PE reader."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
legacy = runpy.run_path(str(HERE/'check-ar-i386.py'))
suite, bsd, ROOT, coff = (legacy[k] for k in ('suite', 'bsd', 'ROOT', 'coff'))
UPSTREAM = legacy['UPSTREAM'].parent/'epep'
EPEP = '!/PROGRAMS/EPEP.BIN '


def pe(wide):
    # One section containing a DLL name, an ordinal-only export, a named
    # forwarder with two aliases, and a pointer-width import table.
    opt = 240 if wide else 224
    data = bytearray(1024)
    data[:2] = b'MZ'
    struct.pack_into('<I', data, 60, 64)
    data[64:68] = b'PE\0\0'
    coff['HEADER'].pack_into(data, 68, 0x8664 if wide else 0x14c, 1, 0, 0, 0, opt, 0x2002)
    struct.pack_into('<H', data, 88, 0x20b if wide else 0x10b)
    if wide:
        struct.pack_into('<Q', data, 88+24, 0x180000000)
    else:
        struct.pack_into('<I', data, 88+28, 0x400000)
    dirs = 88+opt-128
    struct.pack_into('<5I', data, dirs-4, 16, 0x1000, 160, 0x10b0, 40)
    struct.pack_into('<II', data, dirs+40, 0x1160, 12)
    coff['SECTION'].pack_into(data, 88+opt, b'.rdata', 512, 4096, 512, 512, 0, 0, 0, 0, 0x40000040)
    struct.pack_into('<IIHH7I', data, 512, 0, 0, 1, 0, 0x1040, 7, 2, 2, 0x1028, 0x1030, 0x1038)
    struct.pack_into('<4I2H', data, 552, 0x1180, 0x1070, 0x1050, 0x1056, 1, 1)
    data[576:585] = b'demo.dll\0'
    data[592:604] = b'Alias\0Other\0'
    data[624:636] = b'helper.Call\0'
    # Import lookup RVA of zero falls back to the IAT.
    struct.pack_into('<5I', data, 688, 0, 0, 0, 0x10e0, 0x1100)
    data[736:745] = b'test.dll\0'
    struct.pack_into('<3Q' if wide else '<3I', data, 768, 0x1140, (1<<(63 if wide else 31))|37, 0)
    data[834:839] = b'Call\0'
    struct.pack_into('<IIHH', data, 864, 0x1000, 12, 0xa123 if wide else 0x3123, 0)
    return bytes(data)


def linked(work, llvm, bits):
    machine = 'x64' if bits == 64 else 'x86'
    target = 'x86_64' if bits == 64 else 'i386'
    cc = [os.environ.get('CLANG', 'clang'), '-target', target+'-pc-windows-msvc',
          '-ffreestanding', '-fno-stack-protector', '-x', 'c', '-c', '-', '-o']
    ld = [llvm/'lld-link', '/machine:'+machine, '/nodefaultlib']
    (work/'api.def').write_text('LIBRARY api.dll\nEXPORTS\napi\nother @11 NONAME\n')
    subprocess.run([*cc, 'api.obj'], input=b'int api(void){return 7;} int other(void){return 35;}',
                   cwd=work, check=True)
    subprocess.run([*ld, '/dll', '/noentry', '/out:api.dll', '/implib:api.lib', '/def:api.def',
                    'api.obj'], cwd=work, check=True)
    subprocess.run([*cc, 'call.obj'], cwd=work, check=True,
                   input=b'__declspec(dllimport) int api(void); __declspec(dllimport) int other(void); '
                         b'int start(void){return api()+other();} int (*address)(void)=start;')
    subprocess.run([*ld, '/entry:start', '/subsystem:console', '/out:call.exe', 'call.obj', 'api.lib'],
                   cwd=work, check=True)
    for path in ('api.dll', 'call.exe'):
        reference = subprocess.check_output([llvm/'llvm-readobj', '--file-headers', '--coff-exports',
            '--coff-imports', '--coff-basereloc', path], cwd=work)
        assert b'api' in reference and (b'COFF-x86-64' if bits == 64 else b'COFF-i386') in reference
        if path == 'call.exe':
            assert b'api.dll' in reference and (b'DIR64' if bits == 64 else b'HIGHLOW') in reference
        yield path.replace('.', str(bits)+'.'), (work/path).read_bytes()


def malformed(legacy_b, image):
    yield b'not binary'
    yield image[:72]
    yield image[:-1]
    for at, fmt, value in [(60, 'I', 0xfffffffc), (68, 'H', 0x1c4), (88, 'H', 0x20b),
                           (180, 'I', 17), (184, 'I', 0xffffff00), (188, 'I', 12),
                           (196, 'I', 20), (312+20, 'I', 1), (532, 'I', 0xffffffff),
                           (568, 'H', 2), (768, 'I', 0x11ff), (772, 'I', 0x80010001),
                           (868, 'I', 0), (868, 'I', 11), (868, 'I', 16)]:
        bad = bytearray(image)
        struct.pack_into('<'+fmt, bad, at, value)
        yield bytes(bad)
    table = coff['HEADER'].unpack_from(legacy_b)[3]
    text = coff['SECTION'].unpack_from(legacy_b, 20)
    for at, fmt, value in [(8, 'I', 20), (12, 'I', 0xffffffff), (table+17, 'B', 255),
                           (text[5]+4, 'I', 1), (44, 'I', 0xfffffffe)]:
        bad = bytearray(legacy_b)
        struct.pack_into('<'+fmt, bad, at, value)
        yield bytes(bad)
    yield legacy_b[:-2]
    yield coff['short'](b'api')


def check(work, kernel, llvm, upstream, private):
    original = legacy['original'](upstream)
    manifest = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    key = '/PROGRAMS/EPEP.BIN'
    extra = {key: private or manifest[key]}
    line = (coff['HEADER'].pack(0x14c, 1, 0, 0, 0, 0, 0)
            + coff['SECTION'].pack(b'.text', 0, 0, 2, 60, 0, 62, 0, 1, 0x60100020)
            + b'\x90\xc3'+struct.pack('<IH', 0x12345, 77))
    files = {**original, 'long name.obj': original['b.obj'], 'small.dll': pe(False),
             'large.dll': pe(True), 'big.obj': legacy['i386'](coff['bigobj'](65536)),
             'lines.obj': line, 'test.obj': coff['bigobj'](3)}
    packed = legacy['UPSTREAM'].parents[3]/'data/common/lib/iconv.obj'
    if packed.exists():
        files['iconv.obj'] = packed.read_bytes()
    if llvm:
        files.update(linked(work, llvm, 32))
        files.update(linked(work, llvm, 64))
    reference = {}
    if (UPSTREAM/'example.c').exists() and (UPSTREAM/'epep.h').exists():
        subprocess.run([os.environ.get('HOST_CC', 'cc'), '-w', UPSTREAM/'example.c',
                        '-o', work/'original'], check=True)
    elif upstream:
        raise FileNotFoundError(UPSTREAM)
    good = list(files)
    broken = list(malformed(original['b.obj'], files['small.dll']))
    for i, data in enumerate(broken):
        files[f'bad{i}'] = data
    for name, data in files.items():
        path = work/name
        path.write_bytes(data)
        extra['/'+name] = path
        if name in original and (work/'original').exists():
            reference[name] = subprocess.check_output([work/'original', path])
    cases = []
    for name in good:
        opts = {'big.obj':'--headers --symbols ', 'long name.obj':'--relocations ',
                'iconv.obj':'--symbols ', 'lines.obj':'--lines '}.get(name, '')
        cases.append((EPEP+opts+'"/'+name+'"', 0))
    cases += [(EPEP+'--help', 0), (EPEP+'/missing.obj', 1), (EPEP+'--other', 1),
              (EPEP+'/a.obj /b.obj', 1),
              *((EPEP+f'/bad{i}', 1) for i in range(len(broken)))]
    result = suite['run_batch'](work, kernel, extra, [cmd for cmd, _ in cases])
    for (cmd, expected), (status, log) in zip(cases, result, strict=True):
        assert status == expected and log, (cmd, status, log[:300])
        if '/bad' in cmd:
            assert log.startswith(b'epep: invalid'), (cmd, log[:300])
    reports = dict(zip(good, (log for _, log in result)))
    for name, output in reference.items():
        assert reports[name] == output, (name, reports[name][:150], output[:150])
    b = reports['b.obj']
    assert b'Machine:              014c' in b and b'Name:               _f\n' in b
    assert b'.llvm_addrsig' in b and b'Type: 0014\n' in b
    assert reports['long name.obj'] == b[b.index(b'  Relocations for section'):b.index(b'  Linenumbers for section')]
    assert b'Type: 12345\n' in reports['lines.obj'] and b'Linenumber: 0000004d' in reports['lines.obj']
    assert b'NumberOfSections:     00010000' in reports['big.obj']
    assert b'SectionNumber:      00010000' in reports['big.obj'] and b'Section Table:' not in reports['big.obj']
    assert b'Machine:              8664' in reports['test.obj'] and b'big_entry' in reports['test.obj']
    if 'iconv.obj' in reports:
        assert b'EXPORTS' in reports['iconv.obj']
    for wide, name in enumerate(('small.dll', 'large.dll')):
        report = reports[name]
        for field in (b'demo.dll', b'Alias', b'Other', b'(helper.Call)', b'test.dll', b'(Call)', b'(#37)',
                      b'Ordinal:      7', b'Offset: 123 (291)', b'DIR64' if wide else b'HIGHLOW',
                      b'0000000180000000' if wide else b'0000000000400000'):
            assert field in report, (name, field)
    print(f'PASS {len(cases)} guest commands, Clink reports, BigObj, line records, PE32 and PE32+')
    if reference:
        print(f'PASS {len(reference)} byte-exact upstream reports')
    else:
        print('SKIP original EPEP unavailable, used substitute Clang fixtures')
    print(f'PASS {len(broken)} rejected malformed inputs')
    if llvm:
        for bits in (32, 64):
            dll, exe = reports[f'api{bits}.dll'], reports[f'call{bits}.exe']
            assert b'Name:         api\n' in dll and b'Ordinal:      11\n' in dll
            assert b'api.dll' in exe and b'(api)' in exe and b'(#11)' in exe
            assert (b'DIR64' if bits == 64 else b'HIGHLOW') in exe
        print('PASS LLD i386 and AMD64 executables, import libraries and LLVM PE inspection')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--tool', type=Path, help='path to a private epep.bin')
    parser.add_argument('--require-upstream', action='store_true')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    tools = bsd['llvm_tools']()
    if tools and not all((tools/name).is_file() for name in ('llvm-readobj', 'lld-link')):
        tools = None
    if not tools and args.require_llvm:
        parser.error('set LLVM_BIN to a directory with llvm-readobj and lld-link')
    with tempfile.TemporaryDirectory(prefix='k64-epep.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve(), tools, args.require_upstream, args.tool)
