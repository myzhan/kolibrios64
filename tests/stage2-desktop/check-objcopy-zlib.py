#!/usr/bin/env python3
"""Exercise ELF64 compressed DWARF, relocation bounds and archive conversion under QEMU."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile
import zlib

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE / 'check-ktcc-upstream.py'))
clang = runpy.run_path(str(HERE / 'check-objcopy-clang.py'))
sections, content, relocations = (clang[k] for k in ('sections', 'content', 'relocations'))
bsd = clang['suite']
ar = bsd['suite']
ROOT, member, inspect = (ar[k] for k in ('ROOT', 'member', 'inspect'))
COPY = '!/programs/objcopy.bin '
UNPACK = COPY+'--decompress-debug-sections '
STRIP = '!/programs/strip.bin '


def compressed(unit, gnu=False):
    """Append new section bytes, leaving all offsets in the original string table valid."""
    data = bytearray(unit)
    shoff, = struct.unpack_from('<Q', data, 40)
    idx, = struct.unpack_from('<H', data, 62)
    names = shoff+64*idx
    pos, size = struct.unpack_from('<QQ', data, names+24)
    pool = bytearray(data[pos:pos+size])
    for name, (where, h) in sections(unit).items():
        if gnu and name.startswith(('.debug_', '.rela.debug_')):
            struct.pack_into('<I', data, where, len(pool))
            pool.extend(name.replace('.debug_', '.zdebug_').encode()+b'\0')
        if not name.startswith('.debug_'):
            continue
        raw = content(unit, name)
        data.extend(bytes(-len(data) % 8))
        if gnu:
            head = b'ZLIB'+len(raw).to_bytes(8, 'big')
        else:
            head = struct.pack('<IIQQ', 1, 0, len(raw), h[8])
            struct.pack_into('<Q', data, where+8, h[2] | 0x800)
            struct.pack_into('<Q', data, where+48, 8)
        stream = head + zlib.compress(raw, 0 if name == '.debug_line' else 9)
        struct.pack_into('<QQ', data, where+24, len(data), len(stream))
        data.extend(stream)
    struct.pack_into('<QQ', data, names+24, len(data), len(pool))
    return bytes(data+pool)


def damaged(unit, offset, fmt, value):
    data = bytearray(unit)
    struct.pack_into(fmt, data, offset, value)
    return bytes(data)


def check(work, kernel, private, llvm):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p: private/Path(p).name.lower() if private else files[p]
             for p in ('/PROGRAMS/OBJCOPY.BIN', '/PROGRAMS/STRIP.BIN')}
    c = work/'unit.c'
    c.write_text(''.join(f'int data_{i}={i};\n' for i in range(120))+
                 'int answer(void){return data_42;}\n')
    subprocess.run([os.environ.get('CLANG','clang'), '-target','x86_64-unknown-linux-gnu',
                    '-ffreestanding','-gdwarf-4','-fno-addrsig','-fno-asynchronous-unwind-tables',
                    '-c', c, '-o',work/'unit.o'],check=True)
    unit = (work/'unit.o').read_bytes()
    gabi, gnu = compressed(unit), compressed(unit,True)
    where, h = sections(gabi)['.debug_info']
    off, size = h[4:6]
    logical = len(content(unit,'.debug_info'))
    # In particular, check a valid reference beyond the encoded length.
    assert any(r[0] >= size for r in relocations(unit,'.rela.debug_info'))
    corrupt = damaged(gabi, off+size-1, 'B', gabi[off+size-1]^1)
    bad = [corrupt, damaged(gabi,off,'<I',2), damaged(gabi,off+4,'<I',1),
           damaged(gabi,off+16,'<Q',3), damaged(gabi,where+8,'<Q',h[2]|2),
           damaged(gabi,where+32,'<Q',size-1), damaged(gabi,where+32,'<Q',size+1),
           damaged(gnu,sections(gnu)['.zdebug_info'][1][4],'B',0)]
    for n in (logical-1, logical+1, 64*1024*1024+1, 2**63):
        bad.append(damaged(gabi,off+8,'<Q',n))
    library = ar['MAGIC']+member('/',bytes(4))+member('one.o/',gnu)+member('two.o/',gabi)
    inputs = {'unit.o':unit, 'gabi.o':gabi, 'gnu.o':gnu, 'units.a':library, 'note':b'safe',
              'bad.a':library+member('late.o/',corrupt),
              'main.c':b'int answer(void); int main(void){return answer();}'}
    cases = [
        (COPY+'-I binary -O binary /note /guard',0),
        (UNPACK+'/gabi.o /plain.o',0),
        (UNPACK+'--dump-section .debug_info=/info /gnu.o /legacy.o',0),
        (COPY+'--compress-debug-sections=none /gabi.o /alias.o',0),
        (UNPACK+'/unit.o /already.o',0),
        (COPY+'/gnu.o /copy.o',0),
        (STRIP+'-S -o /lean.o /gabi.o',0),
        ('/main.c /lean.o -o /main.bin',0), ('!/main.bin',42),
        (UNPACK+'/units.a /out.a',0),
        (UNPACK+'--only-keep-debug /gabi.o /split.o',0),
        (UNPACK+'/bad.a /guard',1),
        (UNPACK+'--update-section .debug_info=/note /gabi.o /guard',1),
        (COPY+'--update-section .zdebug_info=/note /gnu.o /guard',1),
        (STRIP+'--decompress-debug-sections -o /guard /gabi.o',1),
    ]
    for i, raw in enumerate(bad):
        inputs[f'bad{i}']=raw
        cases.append((UNPACK+f'/bad{i} /guard',1))
    if llvm:
        subprocess.run([llvm/'llvm-objcopy','--compress-debug-sections=zlib',
                        work/'unit.o',work/'llvm.o'],check=True)
        inputs['llvm.o']=(work/'llvm.o').read_bytes()
        assert sections(inputs['llvm.o'])['.debug_info'][1][2]&0x800
        cases.append((UNPACK+'/llvm.o /foreign.o',0))
    for name, data in inputs.items():
        extra['/'+name] = work/name
        (work/name).write_bytes(data)
    results = suite['run_batch'](work,kernel,extra,[cmd for cmd,_ in cases],disk_mib=64)
    for (cmd,want),(status,log) in zip(cases,results,strict=True):
        assert status==want,(cmd,status,log[:400])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True).read
    assert read('/guard')==b'safe' and read('/info')==content(unit,'.debug_info')
    assert content(read('/copy.o'),'.zdebug_info')==content(gnu,'.zdebug_info')
    assert '.debug_info' not in sections(read('/lean.o'))
    objects, index = inspect(read('/out.a'))
    assert [(key, obj) for key, obj in index if key=='answer']==[('answer','one.o'),('answer','two.o')]
    names = ['plain','legacy','alias','already','split']+(['foreign'] if llvm else [])
    for obj in [read('/'+name+'.o') for name in names]+[raw for _,raw in objects]:
        headers = sections(obj)
        assert not any('.zdebug' in name for name in headers)
        for name, (_, h) in sections(unit).items():
            if name.startswith('.debug_'):
                assert headers[name][1][2]&0x800==0 and headers[name][1][8]==h[8], name
                assert content(obj,name)==content(unit,name),name
            if name.startswith('.rela.debug_'):
                assert relocations(obj,name)==relocations(unit,name),name
    print(f'PASS {len(cases)} guest runs, gABI/GNU zlib DWARF, relocations, strip, KTCC, archives and guards')
    if llvm:
        for name in ('plain','legacy','foreign'):
            path = work/(name+'.o')
            path.write_bytes(read('/'+name+'.o'))
            subprocess.run([llvm/'llvm-dwarfdump','--verify',path],check=True,stdout=subprocess.PIPE)
        subprocess.run([llvm/'llvm-objcopy','--decompress-debug-sections',
                        work/'gabi.o',work/'oracle.o'],check=True)
        assert content((work/'oracle.o').read_bytes(),'.debug_info')==read('/info')
        print('PASS LLVM zlib input, decompression comparison and DWARF verification')


if __name__ == '__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    parser.add_argument('--tools',type=Path,help='directory with private objcopy.bin and strip.bin')
    parser.add_argument('--require-llvm',action='store_true')
    args=parser.parse_args()
    tools=bsd['llvm_tools']()
    if tools and not all((tools/n).is_file() for n in ('llvm-objcopy','llvm-dwarfdump')):
        tools=None
    if args.require_llvm and not tools:
        parser.error('set LLVM_BIN to the LLVM tools directory')
    with tempfile.TemporaryDirectory(prefix='k64-obj-zlib.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve(),args.tools and args.tools.resolve(),tools)
