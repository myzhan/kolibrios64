#!/usr/bin/env python3
"""Flatten the original Kobra startup and linked i386 ELF files in a K64 guest."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
elf = runpy.run_path(str(HERE/'check-objcopy-elf32.py'))
suite, bsd, ROOT, COPY, STRIP, HEADER, SECTION = (elf[k] for k in (
    'suite', 'bsd', 'ROOT', 'COPY', 'STRIP', 'HEADER', 'SECTION'))
REFERENCE = Path(os.environ.get('K64_KTCC_REFERENCE', ROOT.parent/'kolibrios/programs/develop/ktcc'))
KOBRA = REFERENCE.resolve().parents[1]/'system/kobra'
BIN = COPY+'-O binary '


def kobra(work, llvm, require, full):
    # The Kobra makefile links kobra_st.o first with kolibri.ld. Translate
    # just the GAS directives to fasm2. Supply a tiny C main for this link
    # probe and bind end to the script's end-of-initialized-data symbol.
    src, script = KOBRA/'kobra_st.s', KOBRA/'kolibri.ld'
    if src.is_file() and script.is_file():
        body = src.read_text().split('Start:', 1)[1]
        body = body.replace('.byte ', 'db ').replace('.long ', 'dd ').replace(' end', ' image_end')
        assert 'call main' in body
        print('Using original Kobra startup and linker script')
    elif require or full:
        raise FileNotFoundError(KOBRA)
    else:
        body = "db 'MENUET01'\ndd 1,begin,image_end,image_end+0x4000,image_end+0x4000,0,0\nbegin:\ncall main\n"
        script = work/'kolibri.ld'
        script.write_text('ENTRY(Start)\nSECTIONS { .text 0 : { *(.text) }\n'
                          '.data : { *(.data) hEnd = . ; }\n.bss : { *(.bss) } Memory = . ; }\n')
        print('Using equivalent MENUET01 startup and linker script')
    (work/'start.asm').write_text("format ELF\npublic Start\nextrn main\nextrn 'end' as image_end\n"
                                  "section '.text' executable\nStart:\n"+body)
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    asm = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    subprocess.run([asm, "-iInclude 'fasm2.inc'", 'start.asm', 'start.o'], cwd=work,
                   env=dict(os.environ, INCLUDE=str(fork/'include')), check=True)
    cc = [os.environ.get('CLANG', 'clang'), '-target', 'i386-linux-gnu', '-ffreestanding',
          '-fno-pic', '-O2', '-g', '-c']
    objects = ['start.o']
    if full:
        # Follow the original Makefile's object order. LLD would otherwise
        # place orphan read-only data over the fixed .text at address zero.
        # Preserve the distinct string-merge flags in separate sections.
        text = script.read_text().replace('.data :', '.rodata : { *(.rodata) }\n'
                                          '.rodata.str : { *(.rodata.*) }\n.data :')
        script = work/'full.ld'
        script.write_text(text)
        framework = KOBRA.parents[1]/'develop/libraries/framework'
        sources = [framework/name for name in ('stdlib/heap.c', 'stdlib/malloc.c', 'stdlib/stdlib.c',
                                                'kolibri/kolibri.c', 'libIPC/ipc.c')]
        for source in [*sources, KOBRA/'kobra.c']:
            objects.append(source.stem+'.o')
            subprocess.run([*cc, '-std=gnu89', '-fcommon', '-fno-stack-protector', '-fno-ident',
                            '-mno-sse', '-mno-sse2', '-I', framework/'include',
                            source, '-o', objects[-1]], cwd=work, check=True)
    else:
        objects.append('main.o')
        subprocess.run([*cc, '-x', 'c', '-', '-o', 'main.o'], cwd=work,
                       input=b'volatile int x=42; int y[512]; int main(void){return x+y[0];}', check=True)
    subprocess.run([llvm/'ld.lld', '-nostdlib', '-T', script, '-melf_i386', '--defsym=end=hEnd',
                    '-o', 'kobra.elf', *objects], cwd=work, check=True)
    return (work/'kobra.elf').read_bytes()


def linked(first=0x2000, second=0x2010, vma=0x400000, high=False):
    # ROM is contiguous apart from a small gap, while the run-time data
    # section is far away. Reverse section order and include leading bytes
    # in PT_LOAD so the output address must include the file displacement.
    strings = b'\0.run\0.boot\0.bss\0.shstrtab\0'
    buf = bytearray(192)
    HEADER.pack_into(buf, 0, b'\x7fELF\1\1\1', 2, 3, 1, 0x10001, 52, 192, 0,
                     52, 32, 65535 if high else 2, 40, 5, 4)
    struct.pack_into('<8I', buf, 52, 1, 120, 0x10000, first, 4, 4, 5, 1)
    struct.pack_into('<8I', buf, 84, 1, 128, vma, second, 4, 20, 6, 1)
    buf[120:124] = b'!ROM'
    buf[128:132] = b'RAM!'
    buf[148:148+len(strings)] = strings
    return (bytes(buf)+SECTION.pack(0, 0, 0, 0, 0, 0, 0, 2 if high else 0, 0, 0)
            + SECTION.pack(1, 1, 3, vma, 128, 4, 0, 0, 1, 0)
            + SECTION.pack(6, 1, 6, 0x10001, 121, 3, 0, 0, 1, 0)
            + SECTION.pack(12, 8, 3, vma+4, 132, 16, 0, 0, 1, 0)
            + SECTION.pack(17, 3, 0, 0, 148, len(strings), 0, 0, 1, 0))


def changed(data, pos, fmt, value):
    buf = bytearray(data)
    struct.pack_into('<'+fmt, buf, pos, value)
    return bytes(buf)


def check(work, kernel, llvm, upstream, full=False):
    manifest = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {k: manifest[k] for k in ('/PROGRAMS/OBJCOPY.BIN', '/PROGRAMS/STRIP.BIN')}
    rom = linked()
    broken = [linked(second=0x2003), linked(second=0xfffffffe), linked(vma=0x10002)]
    broken += [changed(rom, pos, fmt, value) for pos, fmt, value in [
        (16, 'H', 4), (18, 'H', 62), (28, 'I', 48), (28, 'I', 0xfffffffc), (42, 'H', 56),
        (44, 'H', 65535), (44, 'H', 0), (84+4, 'I', 129), (84+8, 'I', 0xfffffffc),
        (84+16, 'I', 3), (84+20, 'I', 2), (84+28, 'I', 3), (84+28, 'I', 4096),
        (192+40+12, 'I', 0xfffffffe), (192+80+12, 'I', 0x10000)]]
    files = {'rom': rom, 'extra': linked(high=True), 'vma': linked(0, 0, 0x10010),
             'shared': changed(rom, 16, 'H', 3), 'seed': b'unchanged',
             **{f'bad{i}': data for i, data in enumerate(broken)}}
    cases = [
        (COPY+'--info', 0), (COPY+'-F binary /seed /guard', 0),
        (BIN+'/rom /flat', 0), (BIN+'-Ielf32-i386 /vma /virt', 0),
        (BIN+'/extra /extended', 0), (BIN+'/shared /dyn', 0),
        (BIN+'--gap-fill 0x5a --pad-to=0x2018 /rom /fill', 0),
        (BIN+'-j .boot /rom /boot', 0),
        (COPY+'--dump-section .run=/data /rom', 0),
        (COPY+'-O ihex /rom /flash.hex', 0), (BIN+'-I ihex /flash.hex /round', 0),
        (COPY+'-O srec /rom /flash.s', 0), (BIN+'-I srec /flash.s /sback', 0),
        (COPY+'--extract-symbol /shared /guard', 1), (COPY+'/rom /guard', 1),
        (STRIP+'-g -o /guard /rom', 1), (BIN+'-Ielf64-x86-64 /rom /guard', 1),
        *((BIN+f'/bad{i} /guard', 1) for i in range(len(broken))),
    ]
    if llvm:
        files['kobra.elf'] = kobra(work, llvm, upstream, full)
        cases.extend([
            (BIN+'/kobra.elf /kobra.kex', 0),
            (COPY+'--extract-symbol /kobra.elf /map.elf', 0),
            (COPY+'--dump-section .debug_info=/dwarf /kobra.elf', 0),
            (COPY+'-F binary /kobra.elf /inplace', 0), (BIN+'/inplace', 0),
        ])
    for name, data in files.items():
        path = work/name
        path.write_bytes(data)
        extra['/'+name] = path
    result = suite['run_batch'](work, kernel, extra, [cmd for cmd, _ in cases])
    for (cmd, expected), (status, log) in zip(cases, result, strict=True):
        assert status == expected and (status != 1 or log), (cmd, status, log[:300])
    assert b'linked image extraction' in result[0][1]
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    plain = b'ROM'+bytes(12)+b'RAM!'
    assert all(read('/'+name) == plain for name in ('flat', 'virt', 'extended', 'dyn', 'round', 'sback'))
    assert read('/fill') == b'ROM'+b'Z'*12+b'RAM!ZZZZ'
    assert read('/data') == b'RAM!' and read('/boot') == b'ROM'
    assert read('/guard') == files['seed'] and read('/rom') == rom
    print(f'PASS {len(cases)} guest commands, ELF32 PT_LOAD, LMA padding, firmware and failed update guards')
    if llvm:
        def binary(name):
            subprocess.run([llvm/'llvm-objcopy', '-O', 'binary', name, 'ref'], cwd=work, check=True)
            return (work/'ref').read_bytes()
        assert binary('rom') == plain
        image = read('/kobra.kex')
        assert image == read('/inplace') == binary('kobra.elf')
        assert struct.unpack_from('<8s7I', image) == (b'MENUET01', 1, 36, len(image),
                                                      len(image)+0x4000, len(image)+0x4000, 0, 0)
        assert image[36] == 0xe8
        if not full:
            assert image[-4:] == struct.pack('<I', 42)
        assert read('/kobra.elf') == files['kobra.elf']
        subprocess.run([llvm/'llvm-objcopy', '--dump-section', '.debug_info=info', 'kobra.elf', 'copy'],
                       cwd=work, check=True)
        assert read('/dwarf') == (work/'info').read_bytes()
        data = read('/map.elf')
        h = HEADER.unpack_from(data)
        assert h[1] == 2 and (h[4], h[5], h[9], h[10]) == (0, 0, 0, 0)
        assert all(s[1] in (2, 3) or not s[5] for s in
                   SECTION.iter_unpack(data[h[6]:h[6]+h[-2]*40]))
        (work/'map.elf').write_bytes(data)
        reports = [subprocess.check_output([llvm/'llvm-nm', '-P', name], cwd=work)
                   for name in ('kobra.elf', 'map.elf')]
        assert reports[0] == reports[1]
        if full:
            assert b'kobra_register T ' in reports[0] and b'IPCInit T ' in reports[0]
            print('PASS full original Kobra and framework C sources,', len(image), 'image bytes')
        print('PASS MENUET01 image, in-place conversion, DWARF bytes and symbol addresses match LLVM')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--require-upstream', action='store_true')
    parser.add_argument('--full-upstream', action='store_true', help='link all original Kobra C files')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    tools = bsd['llvm_tools']()
    if tools and not all((tools/name).is_file() for name in ('llvm-objcopy', 'llvm-nm', 'ld.lld')):
        tools = None
    if not tools and (args.require_llvm or args.require_upstream or args.full_upstream):
        parser.error('set LLVM_BIN to a directory with llvm-objcopy, llvm-nm and ld.lld')
    with tempfile.TemporaryDirectory(prefix='k64-objcopy-kobra.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve(), tools, args.require_upstream, args.full_upstream)
