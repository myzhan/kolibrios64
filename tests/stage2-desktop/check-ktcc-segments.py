#!/usr/bin/env python3
"""Check large KTCC images, image permissions, compressed launch and rollback."""
from argparse import ArgumentParser
from pathlib import Path
import runpy
import struct
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
pack = runpy.run_path(str(HERE/'check-kpck-exec.py'))['pack']
ROOT = suite['ROOT']
RX, RW = 0x400000000, 0x408000000


def image(rx, rw, entry, code, tail=b''):
    data = bytearray(rx)
    struct.pack_into('<8sIIQIIIIII',data,0,b'K64APP01',48,entry,5,0,0,0,0,rx,rw)
    data[entry:entry+len(code)] = code
    return bytes(data)+tail


def check(work, bin_dir):
    sdk = suite['SDK']
    paths = suite['fixture_manifest'](suite['builder'],ROOT/'user/desktop-manifest.json')
    files = {p:paths[p] for p in ('/LIB/UNICODE.K64',sdk+'LIB/UNICODE.DEF')}
    files['/seg.c'] = HERE/'ktcc-segments.c'
    files['/math.c'] = HERE/'ktcc-shared-math.c'
    def add(name, data):
        src = work/name
        src.write_bytes(data)
        files['/'+name] = src

    # Exit 42 from beyond the inline frame directory. Place executable
    # exit instructions in the NX suffix too, to detect missing protection.
    leave = bytes.fromhex('bf2a00000031c00f05')
    text = 5*1024*1024
    far = image(text,4096,text-64,leave,leave)
    add('far.bin',far)
    add('pack.bin',pack(far))
    for name, address, op in [('write',RX,b'\xc6\x00\x01'),('init',RX+4096,b'\xff\xe0'),
                              ('data',RW,b'\xff\xe0')]:
        code=b'\x48\xb8'+struct.pack('<Q',address)+op+leave
        add(name+'.bin',image(4096,4096,48,code,leave))
    # Reject an oversized compact header after unpacking, before mapping.
    bad = bytearray(far)
    struct.pack_into('<IIQ',bad,8,24,48,1)
    add('old.bin',pack(bad))
    reject=['for(int i=0;i<12;i++)if(k64_call(10,26,(long)"/old.bin",0,0)!=-1)return 10;']
    add('bss.c',b'static volatile unsigned char data[3145728];'
        b'int main(void){if((unsigned long)data<0x408000000UL||data[3145727])return 1;'
        b'data[3145727]=42;return data[3145727];}')
    for index, (offset, value) in enumerate(((8,40),(12,4096),(16,13),(24,1),
                                             (40,0),(40,4095),(40,8192),(44,1),
                                             (44,256*1024*1024+1))):
        bad=bytearray(image(4096,4096,48,leave,leave))
        struct.pack_into('<I',bad,offset,value)
        name=f'bad{index}.bin'
        add(name,bad)
        reject.append(f'if(k64_call(10,26,(long)"/{name}",0,0)!=-1)return {index+1};')
    add('reject.c',('#include <kolibri.h>\nint main(void){'+''.join(reject)+'return 0;}').encode())
    commands=['-o /reject.bin /reject.c','!/reject.bin','!/far.bin','!/pack.bin',
              '!/write.bin','!/init.bin','!/data.bin','-shared -o /math.k64 /math.c -lunicode',
              '-o /seg.bin /seg.c -lunicode /math.def',
              '!/seg.bin','!/seg.bin','-o /bss.bin /bss.c','!/bss.bin']
    results=suite['run_batch'](work,bin_dir,files,commands,memory=5121)
    for cmd,(status,out),expected in zip(commands,results,[0,0,42,42,-9,-9,-9,0,0,0,0,0,42],strict=True):
        assert status==expected,(cmd,status,out[:300],results[:8])
        if cmd=='!/seg.bin':
            assert b'large globals and imports OK' in out
    volume=suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    assert volume.read('/trace.dat')==bytes([17,39])
    assert len(volume.read('/bss.bin')) < 2*1024*1024
    data=volume.read('/seg.bin')
    magic,header,entry,flags,deps,count,end,reserved,rx,rw=struct.unpack_from('<8sIIQIIIIII',data)
    assert (magic,header,flags,deps,reserved)==(b'K64APP01',48,7,2,0)
    assert 48<=end<=entry<rx and not rx%4096 and 9*1024*1024<=len(data)-rx<=rw-12*1024*1024
    assert any(struct.unpack_from('<I',data,header+4*deps+12*i)[0]>=rx+9*1024*1024
               for i in range(count))
    print('PASS 12 oversized compact image rejections and small image with 3 MiB BSS')
    print('PASS 9 invalid headers, 5 MiB RX raw and KPCK, immutable RX, NX initializer and globals')
    print('PASS KTCC startup, high import patch, worker, file I/O and repeated exit',len(data),rx,rw)


if __name__ == '__main__':
    parser=ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-img.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
