#!/usr/bin/env python3
"""Edit PE headers in the guest and boot the edited EFI loader in a second VM."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
coff = runpy.run_path(str(HERE/'check-objcopy-coff.py'))
suite, COPY, STRIP = (coff[key] for key in ('suite', 'COPY', 'STRIP'))
ROOT = suite['ROOT']


def pe32(work):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    asm = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    (work/'small.asm').write_text("""format PE console
entry start
section '.text' code executable readable
start:
        xor eax,eax
        ret
""")
    subprocess.run([asm, "-iInclude 'fasm2.inc'", 'small.asm', 'small.exe'],
                   cwd=work, env=dict(os.environ, INCLUDE=str(fork/'include')), check=True)
    return (work/'small.exe').read_bytes()


def offset(data):
    return struct.unpack_from('<I', data, 60)[0] + 24


def changed(data, at, fmt, *values):
    out = bytearray(data)
    struct.pack_into('<'+fmt, out, offset(data)+at, *values)
    return bytes(out)


def expect(data):
    # Independent checksum using 32-bit words. Include all overlay bytes.
    data = changed(data, 64, 'I', 0)
    padded = data + bytes(-len(data) % 4)
    total = sum(word for word, in struct.iter_unpack('<I', padded))
    for width in (32, 16):
        mask = (1 << width) - 1
        while total > mask:
            total = (total & mask) + (total >> width)
    return changed(data, 64, 'I', total + len(data))


def fields(data):
    pos = offset(data)
    return (struct.unpack_from('<HH', data, pos+48), struct.unpack_from('<H', data, pos+68))


def check(work, kernel, tools):
    manifest = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {name: manifest[name] for name in ('/PROGRAMS/OBJCOPY.BIN', '/PROGRAMS/STRIP.BIN')}
    small = pe32(work)
    efi = (kernel/'BOOTX64.EFI').read_bytes()
    # Synthetic certificate directory. The table and every byte outside
    # the explicitly requested edits must be preserved on an ordinary copy.
    cert = changed(efi, 112+4*8, 'II', len(efi), 16) + struct.pack('<IHH8s', 16, 0x200, 2, b'example')
    obj = coff['obj'](4, False)
    ar = coff['ar']
    inputs = {
        'test.exe': small, 'boot.efi': efi, 'signed.exe': cert, 'overlay': small+b'TAIL!',
        'unit.obj': obj, 'lib.a': ar['MAGIC'] + ar['member']('unit.obj/', obj),
        'short': efi[:-1], 'badhead': changed(efi, 60, 'I', 64),
        'baddir': changed(efi, 108, 'I', 17), 'badcert': cert[:-1],
        'badopt': changed(efi, -4, 'H', 72), 'badflags': changed(efi, -2, 'H', 0),
        'guard': b'preserve existing data',
    }
    for name, data in inputs.items():
        extra['/'+name] = work/name
        extra['/'+name].write_bytes(data)

    cases = [
        (COPY+'/signed.exe /copy.exe', 0),
        (COPY+'-Fpei-i386 /test.exe /plain.exe', 0),
        (COPY+'--subsystem windows:6.2 /test.exe /gui.exe', 0),
        (COPY+'-F pei-i386 --stack 0x800000,010000 --heap=65536,0 /overlay /wide.exe', 0),
        (COPY+'--subsystem=3:7 --heap 0xffffffff /wide.exe', 0),
        (COPY+'-F pei-x86-64 --subsystem 10:5.1 --stack 0x80000,0x2000 --heap 0x40000 /boot.efi /new.efi', 0),
        (COPY+'--stack=0x200000000,0x100000000 --heap=0x300000001,0x100000003 /boot.efi /big.efi', 0),
        (COPY+'--stack 8192,2048 --stack 0x5000 /test.exe /twice.exe', 0),
        (COPY+'-Ipei-i386 -O binary -j .text /gui.exe /code', 0),
        (COPY+'-O binary -j .text /test.exe /ref', 0),
        (COPY+'--subsystem efi-app /signed.exe', 1),
        (COPY+'--heap 1024,2048 /test.exe', 1),
        (STRIP+'--heap 20000 -o /guard /test.exe', 1),
        (STRIP+'-g -o /guard /signed.exe', 1),
    ]
    subsystems = dict(native=1, windows=2, console=3, posix=7, wince=9, xbox=14)
    subsystems.update({'efi-app': 10, 'efi-bsd': 11, 'efi-rtd': 12, 'sal-rtd': 13})
    for name, number in subsystems.items():
        cases.append((COPY+f'--subsystem={name} /boot.efi /s{number}', 0))
    invalid = [
        '--stack=0x100000000', '--heap=65536,0x100000000', '--stack=,1', '--heap=-1',
        '--stack=11,', '--heap 2,1,0', '--stack 18446744073709551616',
        '--subsystem unknown', '--subsystem 6', '--subsystem 2:65536',
        '--subsystem=3:0.-1', '--subsystem=native:3.2.1', '--subsystem=efi-app:',
        '--stack=0x10000 -O binary', '--heap=20000 -I binary', '-O pei-x86-64',
        '--subsystem=windows -R .text', '--heap=20000 --strip-debug',
        '--prefix-sections=x', '--long-section-names=disable', '--extract-symbol',
    ]
    for flags in invalid:
        cases.append((COPY+flags+' /test.exe /guard', 1))
    for name in ('signed.exe', 'short', 'badhead', 'baddir', 'badopt', 'badcert', 'badflags', 'unit.obj', 'lib.a'):
        cases.append((COPY+'--subsystem 2 /'+name+' /guard', 1))
    cases.extend([(COPY+'--stack 1 /boot.efi /guard', 1),
                  (COPY+'-Fpei-i386 /boot.efi /guard', 1)])

    results = suite['run_batch'](work, kernel, extra, [cmd for cmd, _ in cases])
    for (cmd, wanted), (status, log) in zip(cases, results, strict=True):
        assert status == wanted and (not status or log), (cmd, status, log[:240])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    for name, data in inputs.items():
        assert read('/'+name) == data, name
    assert read('/copy.exe') == cert and read('/plain.exe') == small
    assert read('/code') == read('/ref') and read('/code')
    assert read('/gui.exe') == expect(changed(changed(small, 48, 'HH', 6, 2), 68, 'H', 2))
    wide = changed(inputs['overlay'], 72, 'IIII', 0x800000, 4096, 0xffffffff, 0)
    assert read('/wide.exe') == expect(changed(changed(wide, 68, 'H', 3), 48, 'H', 7))
    assert read('/twice.exe') == expect(changed(small, 72, 'II', 0x5000, 2048))
    assert read('/big.efi') == expect(changed(efi, 72, 'QQQQ', 0x200000000, 0x100000000,
                                                         0x300000001, 0x100000003))
    new = changed(efi, 72, 'QQQ', 0x80000, 0x2000, 0x40000)
    assert read('/new.efi') == expect(changed(new, 48, 'HH', 5, 1))
    for number in subsystems.values():
        assert read(f'/s{number}') == expect(changed(efi, 68, 'H', number))
    print(f'PASS {len(cases)} PE32/PE32+ commands, checksums, overlays, signatures and error protection')
    if tools:
        subprocess.run([tools/'llvm-objcopy', '--subsystem=windows:6.2', work/'test.exe', work/'llvm.exe'],
                       check=True)
        assert fields((work/'llvm.exe').read_bytes()) == fields(read('/gui.exe'))
        for name in ('new.efi', 'gui.exe', 'big.efi', 'wide.exe'):
            (work/name).write_bytes(read('/'+name))
            result = subprocess.run([tools/'llvm-readobj', '--file-headers', '--sections', work/name],
                                    check=True, capture_output=True)
            assert not result.stderr and b'Subsystem:' in result.stdout, result.stderr
        print('PASS LLVM objcopy subsystem and LLVM readobj image headers')

    edited = work/'edited'
    edited.mkdir()
    (edited/'BOOTX64.EFI').write_bytes(read('/new.efi'))
    (edited/'KERNEL64.BIN').symlink_to(kernel/'KERNEL64.BIN')
    with suite['setup']['machine'](work/'boot', edited, work/'disk.img', pcie=True):
        assert b'K64-FOUNDATION-OK' in (work/'boot/serial.log').read_bytes()
    print('PASS OVMF boot using the guest-edited BOOTX64.EFI')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    tools = runpy.run_path(str(HERE/'check-objcopy-bsd.py'))['llvm_tools']()
    if tools and not all((tools/name).is_file() for name in ('llvm-readobj', 'llvm-objcopy')):
        tools = None
    if args.require_llvm and not tools:
        parser.error('set LLVM_BIN to a directory containing llvm-objcopy, llvm-readobj, llvm-nm and llvm-ar')
    with tempfile.TemporaryDirectory(prefix='k64-objcopy-pe.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), tools)
