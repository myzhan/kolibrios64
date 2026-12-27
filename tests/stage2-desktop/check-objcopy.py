#!/usr/bin/env python3
"""Round-trip resource and relocatable objects through native objcopy, strip and KTCC."""
import argparse
import os
import subprocess
from pathlib import Path
import runpy
import struct
import tempfile
from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE/'check-setup.py'))
ktcc = runpy.run_path(str(HERE/'check-ktcc.py'))
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))


def sections(blob):
    assert blob[:7] == b'\x7fELF\x02\x01\x01'
    assert struct.unpack_from('<HH', blob, 16) == (1, 62)
    table, = struct.unpack_from('<Q', blob, 40)
    size, count, names = struct.unpack_from('<HHH', blob, 58)
    assert size == 64 and table + count*size == len(blob)
    entries = list(struct.iter_unpack('<IIQQQQIIQQ', blob[table:]))
    _, _, _, _, off, length, *_ = entries[names]
    strings = blob[off:off+length]
    result = {}
    for name, typ, flags, _, pos, n, link, _, align, _ in entries[1:]:
        assert pos % (align or 1) == 0 and link < count and (typ == 8 or pos+n <= len(blob))
        label = strings[name:strings.index(0, name)].decode()
        result[label] = (typ, flags, blob[pos:pos+n])
    return result


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest = {f'/PROGRAMS/{p}.BIN':files[f'/PROGRAMS/{p}.BIN']
                for p in ('RUN','TERM','TCC','OBJCOPY','STRIP')}
    for p in ('OBJCOPY','STRIP'):
        assert (ROOT/files[f'/SYS/DEVELOP/{p}']).read_bytes() == (ROOT/manifest[f'/PROGRAMS/{p}.BIN']).read_bytes()

    def add(path, data):
        local = work/path
        local.write_bytes(data)
        manifest['/'+path.upper()] = local

    fork=Path(os.environ.get('FASM2_DIR',ROOT.parent/'fasm2')).resolve()
    assembler=os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    def assemble(src, name):
        target=work/name
        subprocess.run([assembler,"-iInclude 'fasm2.inc'",src,target],
                       env=dict(os.environ,INCLUDE=str(fork/'include')),check=True)
        manifest['/'+name.upper()]=target

    assemble(HERE/'obj2def-probe.asm','probe.obj')
    assemble(HERE/'objcopy-sections.asm','sec.bin')
    # The field starts at one. An eight-byte replacement would retain
    # that offset, but truncate the eight-byte R_X86_64_64 write.
    rel=work/'rel.asm'
    rel.write_text("format ELF64\nextrn external_symbol\nsection '.text' executable\ndb 'X'\ndq external_symbol\n")
    assemble(rel,'rel.o')
    piece=b'a\0b\xff1234'
    patch=b'\xffPatch!\0!'
    add('piece', piece)
    add('patch', patch)
    add('empty', b'')
    add('locked', b'read only')
    payload = bytes(range(256))*89 + b'\x00\xffK64'
    add('asset', payload)
    add('bad.o', b'\x7fELF\x02\x01\x01'+bytes(57))
    add('safe', b'unchanged')
    add('func.c', b'''extern unsigned char _binary__asset_start[], _binary__asset_end[];
static int bias=4;
int combine(int n) {
    return n+bias+_binary__asset_start[255]+(_binary__asset_end-_binary__asset_start);
}
''')
    add('main.c', b'''int value(int);
int main(void) { return value(5)==23053 ? 0 : 7; }
''')
    # AMD64 COFF with a single initialized .all section, the layout used
    # by objcopy -j .all -O binary in the original development tree.
    add('all.obj', struct.pack('<HHIIIHH',0x8664,1,0,0,0,0,0)+
        struct.pack('<8sIIIIIIHHI',b'.all',0,0,len(payload),60,0,0,0,0,0x40000040)+payload)
    disk=work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest,include_roms=False,
                                            writable_paths=('/SAFE',))[0])
    with setup['machine'](work/'guest',bin_dir,disk,pcie=True):
        ui,run,line,_=ktcc['compiler_session'](work/'guest',disk)

        def execute(cmd,status=0):
            if cmd.startswith(('objcopy ', 'strip ')):
                tool, args = cmd.split(' ', 1)
                cmd=f'term --exec /programs/{tool}.bin '+args
            run(cmd)
            line(f'[Program exited] Status {status}')
            ui.key('esc')

        def read(path):
            return ktcc['Fat32'](disk.read_bytes(),long_names=True).read('/'+path.upper())

        execute('objcopy -I binary -O elf64-x86-64 /asset /asset.o')
        asset = read('asset.o')
        assert sections(asset)['.data'] == (1, 3, payload)
        assert b'_binary__asset_size\0' in asset
        execute('objcopy --rename-section .data=.rodata /asset.o /ren.o')
        assert sections(read('ren.o'))['.rodata'][2] == payload
        execute('objcopy -O binary -j .rodata /ren.o /out')
        assert read('out') == payload
        execute('objcopy -j .all /all.obj -O binary /raw')
        assert read('raw') == payload
        print('PASS objcopy binary import, section rename, ELF and COFF extraction')
        execute('objcopy --redefine-sym _EXPORTS=demo_entry /probe.obj /sym.obj')
        execute('strip -X --strip-unneeded /sym.obj')
        runpy.run_path(str(HERE/'check-objconv.py'))['check_coff'](read('sym.obj'))
        execute('strip -N demo_entry /sym.obj')
        assert b'demo_entry' not in read('sym.obj')
        execute('strip /sym.obj')
        empty=read('sym.obj')
        assert struct.unpack_from('<I',empty,12)[0]==0
        assert all(struct.unpack_from('<H',empty,20+i*40+32)[0]==0 for i in range(3))
        print('PASS fasm2 AMD64 COFF long names, retained section references and stripping')
        execute('tcc -g -c /func.c -o /f.o')
        original=read('f.o')
        assert b'.k64.line.' in original and b'combine\0' in original
        execute('strip -S -o /g.o /f.o')
        assert read('f.o') == original and b'.k64.line.' not in read('g.o')
        execute('objcopy --redefine-sym combine=value /g.o /v.o')
        execute('strip --strip-unneeded /v.o')
        obj=read('v.o')
        assert b'value\0' in obj and b'combine\0' not in obj
        assert any(info[0]==4 for info in sections(obj).values())
        execute('term --exec /sec.bin')
        assert read('v.o') == obj and read('safe') == b'unchanged'
        assert read('locked') == b'read only'
        added=sections(read('added.o'))
        assert added['.extra'] == (1, 2, piece)
        assert added['.blob'] == (1, 0, payload) and added['.empty'] == (1, 0, b'')
        modified=sections(read('mod.o'))
        assert '.extra' not in modified and modified['.version'] == (1, 2, payload)
        assert read('old') == piece and read('new') == payload
        assert read('code') == sections(obj)['.text'][2]
        assert sections(read('short.o'))['.version'] == (1, 2, piece)
        assert read('rel.o') == (work/'rel.o').read_bytes()
        fixed=sections(read('fixed.o'))
        assert read('relbytes') == b'X'+bytes(8) and fixed['.body'][2] == patch
        assert struct.unpack('<QQq', fixed['.rela.body'][2])[1] & 0xffffffff == 1
        assert sections(read('link.o'))['.rodata.objcopy'] == (1, 2, piece)
        print('PASS ELF64 section additions, update, original dumps, flags and output protection')
        execute('tcc /main.c /link.o /asset.o -o /go.bin')
        execute('term --exec /go.bin')
        execute('strip -K combine -o /keep.o /g.o')
        partial=read('keep.o')
        assert b'combine\0' in partial and b'_binary__asset_start' not in partial
        assert not any(info[0]==4 for info in sections(partial).values())
        execute('strip /g.o')
        stripped=sections(read('g.o'))
        assert '.symtab' not in stripped and '.text' in stripped
        assert not any(info[0]==4 for info in stripped.values())
        print('PASS guest -g, strip, symbol remapping, relocation, KTCC link and execution')
        execute('strip -N _binary__asset_start /v.o',1)
        assert read('v.o') == obj
        execute('objcopy -j .absent -O binary /asset.o /safe',1)
        execute('objcopy /bad.o /safe',1)
        execute('strip /bad.o',1)
        assert read('safe') == b'unchanged' and read('bad.o') == b'\x7fELF\x02\x01\x01'+bytes(57)
        print('PASS rejected missing sections, live symbol removal and malformed input without writing')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-objcopy.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
