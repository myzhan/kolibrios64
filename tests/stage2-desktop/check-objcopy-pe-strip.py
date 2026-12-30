#!/usr/bin/env python3
"""Exercise the SDL and TinyPy strip-to-binary flow on linked x86 PE images."""
import argparse
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
pe = runpy.run_path(str(HERE/'check-objcopy-pe.py'))
suite, ROOT, COPY, STRIP, offset = (pe[k] for k in ('suite', 'ROOT', 'COPY', 'STRIP', 'offset'))
SECTION = pe['coff']['SECTION']
SYMBOL = struct.Struct('<8sIHHBB')
sources = {'tcc.exe': suite['REFERENCE']/'bin/kos32-tcc.exe',
           'sdk.exe': suite['REFERENCE'].resolve().parents[2]/
                      'contrib/sdk/sources/ffmpeg/ffmpeg-2.8/doc/print_options.exe'}
OVERLAY = b'K64-tail!'


def synthetic(work):
    # Reproduce app.lds's MENUET02 header at RVA zero. Include an interior
    # debug section, a live section with a long name and a trailing DWARF
    # section so dropping sections requires renumbering and a string table.
    original = pe['pe32'](work)
    opt = offset(original)
    table = opt+struct.unpack_from('<H', original, opt-4)[0]
    data = bytearray(original[:table]).ljust(1024, b'\0')
    code = b'MENUET02'+struct.pack('<11I', 1, 52, 0x2008, 0x4000, 0x4000, 0, 0, 1, 0, 0, 52)+b'\xc3'
    payloads = [(b'.text', code, 0x60000020), (b'.debug', b'private', 0x42000040),
                (b'/4', b'liveDATA', 0x40000040), (b'/14', b'DWARF', 0x42000040)]
    for i, (name, raw, flags) in enumerate(payloads):
        SECTION.pack_into(data, table+40*i, name, len(raw), i*4096, 512, len(data), 0, 0, 0, 0, flags)
        data += raw.ljust(512, b'\0')
    struct.pack_into('<H', data, opt-18, len(payloads))
    struct.pack_into('<II', data, opt-12, len(data), 8)
    struct.pack_into('<7I', data, opt+4, 512, 1536, 0, 52, 0, 8192, 0)
    struct.pack_into('<II', data, opt+56, 16384, 1024)
    strings = b'.eh_frame\0.debug_info\0long_live_symbol\0'
    data += SYMBOL.pack(b'.file', 0, 65534, 0, 103, 1)+b'source.c'.ljust(18, b'\0')
    data += SYMBOL.pack(b'_start', 52, 1, 32, 2, 1)+bytes(18)
    data += SYMBOL.pack(b'dbg', 1, 2, 0, 3, 0)
    data += SYMBOL.pack(struct.pack('<II', 0, 4), 0, 3, 0, 3, 1)
    data += struct.pack('<IHHIHBBH', 8, 0, 0, 0, 3, 0, 0, 0)
    data += SYMBOL.pack(struct.pack('<II', 0, 26), 4, 3, 0, 2, 0)
    data += struct.pack('<I', 4+len(strings))+strings
    return bytes(data)+OVERLAY, code.ljust(8192, b'\0')+b'liveDATA'


def inspect(data):
    opt = offset(data)
    count, _, pos, num, size = struct.unpack_from('<HIIIH', data, opt-18)
    base = pos+18*num
    length = struct.unpack_from('<I', data, base)[0] if pos else 0
    strings = data[base:base+length]
    assert len(strings) == length

    def long_name(k):
        assert 4 <= k < length
        return strings[k:strings.index(0, k)]

    sections, syms = [], []
    for i in range(count):
        fields = SECTION.unpack_from(data, opt+size+40*i)
        name = fields[0].rstrip(b'\0')
        if name.startswith(b'/'):
            name = long_name(int(name[1:]))
        start = fields[4]
        assert start+fields[3] <= len(data)
        sections.append((name, fields[1:], data[start:start+fields[3]]))
    i = 0
    while i < num:
        at = pos+i*18
        name, value, sec, kind, storage, aux = SYMBOL.unpack_from(data, at)
        if name[:4] == bytes(4):
            name = long_name(struct.unpack_from('<I', name, 4)[0])
        syms.append((name.rstrip(b'\0'), value, sec, kind, storage, data[at+18:at+18*(aux+1)]))
        i += 1+aux
    assert i == num
    return sections, syms


def verify(original, out, full):
    assert out == pe['expect'](out)
    opt = offset(original)
    assert original[opt+16:opt+56] == out[opt+16:opt+56]
    assert original[opt+68:opt+struct.unpack_from('<H', original, opt-4)[0]] == \
           out[opt+68:opt+struct.unpack_from('<H', out, opt-4)[0]]
    old, symbols = inspect(original)
    live, result = inspect(out)
    assert live == [s for s in old if not s[0].startswith((b'.debug', b'.zdebug'))]
    if full:
        assert not result
    else:
        def definitions(sections, symbols):
            return [(name, value, sections[sec-1][0] if 0 < sec < 65534 else sec, kind)
                    for name, value, sec, kind, storage, aux in symbols if storage == 2]
        assert definitions(old, symbols) == definitions(live, result)
        assert all(c != 103 and sec != 65534 for _, _, sec, _, c, _ in result)
    return result


def check(work, kernel, tools, llvm, upstream):
    manifest = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {k: tools/Path(k).name.lower() if tools else manifest[k]
             for k in ('/PROGRAMS/OBJCOPY.BIN', '/PROGRAMS/STRIP.BIN')}
    sample, raw = synthetic(work)
    efi = (kernel/'BOOTX64.EFI').read_bytes()
    opt = offset(sample)
    table = struct.unpack_from('<H', sample, opt-4)[0]
    bad = {'badoff': (-12, 1040), 'badcount': (-8, 0xffffffff), 'badentry': (16, 4097),
           'baddata': (table+40+20, 1030), 'badexec': (table+40+36, 0x62000020),
           'badrel': (table+24, 1100), 'baddebug': (96+6*8, 8192), 'baddir': (96+8, 4097)}
    inputs = {'sample': sample, 'boot.efi': efi,
              'seed': b'protected', 'short': sample[:-30],
              'signed': pe['changed'](sample, 96+32, 'II', len(sample)-len(OVERLAY), len(OVERLAY))}
    inputs.update({k: pe['changed'](sample, pos, 'I', value) for k, (pos, value) in bad.items()})
    # The FAT manifest is read-only. Use writable in-guest copies for
    # both build flows and for the sentinel used by unsuccessful edits.
    cases = [(COPY+'/sample /sdltest', 0), (COPY+'/sample /tinypy', 0),
             (COPY+'-F binary /seed /guard', 0),
             (STRIP+'-s /sdltest -o /sdltest', 0), (COPY+'/sdltest -O binary', 0),
             (STRIP+'-S /tinypy', 0), (COPY+'/tinypy -O binary', 0),
             (STRIP+'-Fpei-i386 -s -o /all /sample', 0),
             (COPY+'--strip-debug /sample /debug', 0),
             (STRIP+'--strip-unneeded -o /slim /sample', 0),
             (STRIP+'-S -o /again /debug', 0),
             (STRIP+'-Fpei-x86-64 -s -o /new.efi /boot.efi', 0)]
    for name in (*bad, 'signed', 'short'):
        cases.append((STRIP+'-s -o /guard /'+name, 1))
    reference = []
    for name, path in sources.items():
        if not path.is_file():
            if upstream:
                raise FileNotFoundError(path)
            continue
        inputs[name] = path.read_bytes()
        reference.append(name)
        cases.extend([(STRIP+f'-S -o /d{name} /{name}', 0), (STRIP+f'-s -o /s{name} /{name}', 0),
                      (COPY+f'-O binary /d{name} /d{name}.raw', 0),
                      (COPY+f'-O binary /s{name} /s{name}.raw', 0)])
    for name, data in inputs.items():
        (work/name).write_bytes(data)
        extra['/'+name] = work/name
    results = suite['run_batch'](work, kernel, extra, [cmd for cmd, _ in cases], memory=192, disk_mib=64)
    for (cmd, expected), (status, log) in zip(cases, results, strict=True):
        assert status == expected, (cmd, status, log[:250])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert read('/guard') == inputs['seed'] and read('/sample') == sample
    assert read('/sdltest') == read('/tinypy') == raw
    full, debug = read('/all'), read('/debug')
    assert full == read('/slim') and debug == read('/again')
    for data in (full, debug):
        assert data.endswith(OVERLAY) and data[1536:2048] == bytes(512)
        assert len(data) < len(sample) and b'DWARF' not in data and b'private' not in data
        assert struct.unpack_from('<I', data, opt+8)[0] == 512
        assert struct.unpack_from('<I', data, opt+56)[0] == 12288
    verify(sample, full, True)
    kept = verify(sample, debug, False)
    assert [s[0] for s in kept] == [b'_start', b'.eh_frame', b'long_live_symbol']
    assert kept[1][2] == 2 and struct.unpack_from('<H', kept[1][-1], 12)[0] == 2
    verify(efi, read('/new.efi'), True)
    print(f'PASS {len(cases)} commands, SDL and TinyPy in-place PE strip and MENUET02 extraction, EFI and rollback')
    outputs = ['all', 'debug', 'new.efi']
    for name in reference:
        d, s = read('/d'+name), read('/s'+name)
        assert len(s) < len(d) < len(inputs[name])
        verify(inputs[name], d, False)
        verify(inputs[name], s, True)
        assert read('/d'+name+'.raw') == read('/s'+name+'.raw')
        outputs += ['d'+name, 's'+name]
        print(f'PASS {sources[name].name} preserves loaded sections and exports, {len(inputs[name])} to {len(s)} bytes')
    if llvm:
        for name in outputs:
            (work/name).write_bytes(read('/'+name))
            result = subprocess.run([llvm/'llvm-readobj', '--file-headers', '--sections', '--symbols', work/name],
                                    check=True, capture_output=True)
            assert not result.stderr and b'.debug_info' not in result.stdout, result.stderr[:180]
        print('PASS LLVM reads the stripped images and their remaining symbols')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--require-llvm', action='store_true')
    parser.add_argument('--require-upstream', action='store_true')
    parser.add_argument('--tools', type=Path)
    args = parser.parse_args()
    llvm = runpy.run_path(str(HERE/'check-objcopy-bsd.py'))['llvm_tools']()
    if llvm and not (llvm/'llvm-readobj').is_file():
        llvm = None
    if args.require_llvm and not llvm:
        parser.error('llvm-readobj is required')
    with tempfile.TemporaryDirectory(prefix='k64-pe-strip.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.tools.resolve() if args.tools else None,
              llvm, args.require_upstream)
