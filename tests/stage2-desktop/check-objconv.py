#!/usr/bin/env python3
"""Run Agner Fog's Objconv as a native K64 terminal child on real AMD64 COFF."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
HW = runpy.run_path(str(HERE/'check-hardware-boot.py'))
FAT = runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))['Fat32']
WIDE_ADDEND = 0x1234567800000006


def check_elf(data, addend=6):
    header = struct.unpack_from('<16sHHIQQQIHHHHHH', data)
    assert header[0][:7] == b'\x7fELF\x02\x01\x01'
    assert header[1:4] == (1, 62, 1) and header[-3] == 64
    table = [struct.unpack_from('<IIQQQQIIQQ', data, header[6]+64*i)
             for i in range(header[-2])]

    def content(section):
        return data[section[4]:section[4]+section[5]]

    names = content(table[header[-1]])
    sections = {names[entry[0]:names.index(0, entry[0])]: entry for entry in table}
    assert content(sections[b'.text']) == b'\xc3'
    assert content(sections[b'.rdata']) == b'alpha\0beta\0'
    symbols = list(struct.iter_unpack('<IBBHQQ', content(sections[b'.symtab'])))
    strings = content(sections[b'.strtab'])
    name, info, _, section, value, _ = symbols[-1]
    assert strings[name:strings.index(0, name)] == b'demo_entry'
    assert info >> 4 == 1 and table[section] == sections[b'.data'] and value == 8
    rel = list(struct.iter_unpack('<QQq', content(sections[b'.rela.data'])))
    assert [(off, ref & 0xffffffff, addend) for off, ref, addend in rel] == [
        (8, 1, 0), (16, 1, 0), (24, 1, addend)]
    assert content(sections[b'.data'])[24:32] == bytes(8)
    assert [table[symbols[ref >> 32][3]] for _, ref, _ in rel] == [
        sections[b'.rdata'], sections[b'.text'], sections[b'.rdata']]


def check_coff(data, addend=6):
    cpu, count, _, offset, symbols, optional, _ = struct.unpack_from('<HHIIIHH', data)
    assert (cpu, count, optional) == (0x8664, 3, 0)
    table = [struct.unpack_from('<8sIIIIIIHHI', data, 20+40*i) for i in range(count)]
    sections = {entry[0].rstrip(b'\0'): entry for entry in table}
    assert data[sections[b'.text'][4]] == 0xc3
    assert data[sections[b'.rdata'][4]:].startswith(b'alpha\0beta\0')
    section = sections[b'.data']
    assert struct.unpack_from('<Q', data, section[4]+24)[0] == addend
    rel = [struct.unpack_from('<IIH', data, section[5]+10*i) for i in range(section[7])]
    assert [(off, kind) for off, _, kind in rel] == [(8, 1), (16, 1), (24, 1)]
    assert [data[offset+18*ref:offset+18*ref+8].rstrip(b'\0') for _, ref, _ in rel] == [
        b'.rdata', b'.text', b'.rdata']
    strings = data[offset+18*symbols:]
    assert b'demo_entry\0' in strings


def verify(read):
    check_elf(read('/renamed.o'))
    check_coff(read('/back.obj'))
    check_elf(read('/wide.o'), WIDE_ADDEND)
    check_coff(read('/wide2.obj'), WIDE_ADDEND)
    macho = read('/mac.o')
    assert struct.unpack_from('<IIII', macho) == (0xfeedfacf, 0x1000007, 3, 1)
    assert b'demo_entry\0' in macho and b'alpha\0beta\0' in macho
    listing = read('/dump.asm')
    for token in (b'Mode: 64 bits', b'NASM', b'_EXPORTS', b'SECTION .text', b'        ret '):
        assert token in listing, token
    archive = read('/test.lib')
    assert archive.startswith(b'!<arch>\n') and b'probe.obj' in archive
    assert b'_EXPORTS' in archive and b'alpha\0beta\0' in archive
    assert read('/keep.o') == b'preserve'


def check(art, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    asm = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = art/'probe.obj'
    subprocess.run([asm, "-iInclude 'fasm2.inc'", HERE/'obj2def-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork/'include')), check=True)
    # A real 64-bit displacement catches converters which move just the low
    # dword to RELA. Leave the untouched fixture for Mach-O and disassembly.
    wide = bytearray(probe.read_bytes())
    assert wide[20:28].rstrip(b'\0') == b'.data'
    start = struct.unpack_from('<I',wide,40)[0]
    assert struct.unpack_from('<Q',wide,start+24)[0] == 6
    struct.pack_into('<Q',wide,start+24,WIDE_ADDEND)
    commands = [
        '@/args.rsp',
        '-fcoff64 /renamed.o /back.obj',
        '-fmacho64 /renamed.o /mac.o',
        '-felf64 -nr:_EXPORTS:demo_entry /wide.obj /wide.o',
        '-fcoff64 /wide.o /wide2.obj',
        '-fnasm /probe.obj /dump.asm',
        '-fcoff64 -lib /test.lib /probe.obj',
        '-felf64 /missing.obj /keep.o',
    ]
    shell = '#SHS\n' + ''.join('run -c /kolibrios/develop/utils/objconv '+args+'\n'
                              for args in commands)
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    files['/probe.obj'] = probe
    for name, data in [('/SETTINGS/.shell', shell.encode()),
                       ('/args.rsp', b'-felf64 -nr:_EXPORTS:demo_entry /probe.obj /renamed.o\n'),
                       ('/wide.obj', wide),
                       ('/keep.o', b'preserve')]:
        path = art/Path(name).name
        path.write_bytes(data)
        files[name] = path
    disk = art/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=files, writable_paths=['/keep.o'])[0])
    desktop = runpy.run_path(str(HERE/'demo-session.py'))['Desktop']
    terminal = runpy.run_path(str(HERE/'check-whois.py'))['terminal_text']
    serial = art/'serial.log'
    with HW['machine'](art, bin_dir, cpus=2, memory=256, serial=f'file:{serial}',
                       drives=[f'if=none,id=desk,format=raw,file={disk}'],
                       devices=['virtio-blk-pci,drive=desk']):
        ui = desktop(art)
        ui.wait('boot', lambda _: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
        ui.click(854,160)
        ui.click(854,160)
        ui.wait('Objconv batch complete', terminal('0:/> '), timeout=55)
    fs = FAT(disk.read_bytes(), long_names=True)
    assert fs.read('/probe.obj') == probe.read_bytes()
    verify(fs.read)
    print('PASS Objconv ELF64/COFF64 round trip, relocations, symbols, Mach-O, NASM, archive and error preservation')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-objconv.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
