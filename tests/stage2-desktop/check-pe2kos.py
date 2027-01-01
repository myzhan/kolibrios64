#!/usr/bin/env python3
"""Run both upstream PE2KOS variants and launch converted PE32+ code on K64."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
fp = runpy.run_path(str(HERE/'check-exe2kos.py'))
ROOT = suite['ROOT']
APP = '/SYS/DEVELOP/PE2KOS'
STUB = '/KOLIBRIOS/DEVELOP/FP/BIN/START64.BIN'


def assemble(work, name, code):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    asm = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    source = work/(name+'.asm')
    exe = work/(name+'.exe')
    source.write_text(code)
    subprocess.run([asm, "-iInclude 'fasm2.inc'", source, exe],
                   env=dict(os.environ, INCLUDE=str(fork/'include')), check=True)
    return exe.read_bytes()


def linked32(work):
    # A real zero-based PE32, equivalent to the upstream /base:0 setting.
    return assemble(work, 'legacy', """format PE console at 0
entry start
section '.text' code executable readable
start:
        mov eax,-1
        int 40h
section '.data' data readable writeable
        db 'pe2kos',0
        rb 2048
""")


def linked64(work):
    # No RW descriptors. Make the native image cross two stream boundaries.
    return assemble(work, 'static', """format PE64 console at 0x100400000
entry start
section '.text' code executable readable
start:
        mov edi,37
        cmp byte [tail],0x5a
        je done
        inc edi
done:
        xor eax,eax
        syscall
section '.rdata' data readable
        db 32768 dup 0x41
tail    db 0x5a
""")


def menuet(image, path=False):
    # Independently flatten the same two low-byte flags as upstream.
    nt, = struct.unpack_from('<I', image, 60)
    count, = struct.unpack_from('<H', image, nt+6)
    entry, = struct.unpack_from('<I', image, nt+40)
    assert struct.unpack_from('<I', image, nt+52) == (0,)
    flat = bytearray()
    for i in range(count):
        header = nt+0xf8+i*40
        if image[header+36] not in (0x20, 0x40):
            continue
        virtual, rva, size, offset = struct.unpack_from('<4I', image, header+8)
        flat.extend(bytes(max(0, rva+max(size, virtual)-len(flat))))
        flat[rva:rva+size] = image[offset:offset+size]
    stack = len(flat)+4096
    flat = flat.rstrip(b'\0')
    struct.pack_into('<8s7I', flat, 0, b'MENUET01', 1, entry, len(flat),
                     stack+2048 if path else stack, stack, 0, stack if path else 0)
    return flat


def changed(image, offset, value):
    out = bytearray(image)
    struct.pack_into('<I', out, offset, value)
    return out


def check(work, bin_dir):
    files = fixture_manifest(suite['builder'], ROOT/'user/desktop-manifest.json')
    assert Path(files[APP]).read_bytes() == Path(files['/PROGRAMS/PE2KOS.BIN']).read_bytes()
    extra = {APP: files[APP]}
    samples = fp['samples'](work)
    base = samples.pop('32.exe')
    # Unsorted sections, independent virtual and physical lengths, trailing
    # overlay bytes which must never fill a section's virtual tail.
    classic = changed(base, 0x98+28, 0) + b'overlay'
    native = samples.pop('64.exe')
    native[1024:1037] = b'?64 PE2KOS!!\n'
    samples.update({
        'base32.exe': base,
        'dll.exe': changed(native, 0x94, 0x202200f0),
        'tls.exe': changed(classic, 0x98+96+9*8, 4096),
        'delay.exe': changed(native, 0x98+112+13*8, 4096),
        'clr.exe': changed(native, 0x98+112+14*8, 4096),
        'count.exe': changed(native, 0x98+108, 17),
        'wx.exe': changed(native, 0x98+240+36, 0xe0000040),
        'badrva.exe': changed(classic, 0x98+224+12, 0xfffffffc),
        'raw.exe': changed(classic, 0x98+224+20, 0xfffffff0),
        'empty.exe': classic[:512]+bytes(1024),
        'tiny.exe': b'MZ',
    })
    valid = {'32.exe': classic, '64.exe': native, 'Linked Example.exe': linked32(work),
             'large.exe': linked64(work)}
    for name, data in (samples | valid).items():
        source = work/name
        source.write_bytes(data)
        extra['/'+name] = source
    run = '!'+APP+' '
    cases = [
        (run.rstrip(), 0, b'pe2kos [--path]'),
        (run+'/32.exe', 1, b'pe2kos [--path]'),
        (run+'--path /32.exe', 1, b'pe2kos [--path]'),
        (run+'/32.exe /flat', 0, b'MENUET01'),
        (run+'--path /32.exe /path', 0, b'MENUET01'),
        (run+'"/Linked Example.exe" "/My Output"', 0, b'MENUET01'),
        (run+'/64.exe /demo.kex', 0, b'K64APP01'),
        ('!/demo.kex', 0, b'K64 PE2KOS!!\n'),
        (run+'/large.exe /large.kex', 0, b'K64APP01'),
        ('!/large.kex', 37, b''),
        (run+'/64.exe /64.EXE', 1, b'input and output must differ'),
        (run+'--path /64.exe /flat', 1, b'invalid'),
        (run+'/missing /flat', 1, b'cannot read input'),
    ]
    cases.extend((run+'/'+name+' /flat', 1, b'invalid') for name in samples)
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _, _ in cases])
    for (cmd, status, message), (actual, log) in zip(cases, results, strict=True):
        assert status == actual and message in log, (cmd, status, actual, log[:180])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    for name, data in (samples | valid).items():
        assert read('/'+name) == data, name
    assert read('/flat') == menuet(classic)
    assert read('/path') == menuet(classic, path=True)
    assert read('/My Output') == menuet(valid['Linked Example.exe'])
    expected = bytearray(Path(files[STUB]).read_bytes())
    assert len(expected) == 160
    struct.pack_into('<III', expected, 24, 4096, 4608, 2)
    expected.extend(bytes(4096-len(expected)))
    expected.extend(native[512:1024])
    expected.extend(struct.pack('<8I', 0x200000, 4640, 512, 4096, 0x201000, 5152, 0, 4096))
    expected.extend(native[1024:])
    assert read('/demo.kex') == expected
    large = read('/large.kex')
    assert len(large)>32768 and struct.unpack_from('<II', large, 28)==(len(large), 0)
    print('PASS PE2KOS original PE32 variants, PE32+ RX/RW/BSS execution,',
          len(samples), 'malformed or incompatible images, preserved files')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-pe2kos.') as folder:
        check(Path(folder), args.bin_dir.resolve())
