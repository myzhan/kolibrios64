#!/usr/bin/env python3
"""Cross-check native KPCK output and input against an independent LZMA decoder."""
import argparse
import lzma
from pathlib import Path
import runpy
import struct
import tempfile
from fixture_manifest import fixture_manifest

h=runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
root=h['ROOT']
fat=runpy.run_path(str(root/'tests/stage2-fs/fat32_model.py'))['Fat32']
filters=[dict(id=lzma.FILTER_LZMA1,dict_size=1<<20)]
font=(root/'user/charsets/fonts/cp866-6x9.raw').read_bytes()
data=(bytes(range(256))*4+b'Kolibri binary data\0'*28)*48


def from_raw(payload,size,method=1,footer=b''):
    assert payload[0]==0
    return b'KPCK'+struct.pack('<II',size,method)+payload[1:5][::-1]+payload[5:]+footer


def unpack(blob):
    size,method=struct.unpack_from('<II',blob,4)
    assert blob[:4]==b'KPCK' and method==1
    encoded=blob[11:12]+blob[12:16][::-1]+blob[16:]
    return lzma.LZMADecompressor(format=lzma.FORMAT_RAW,filters=filters).decompress(encoded,max_length=size)


def branch_fixture(method):
    opcode=b'\xe8' if method==65 else b'\x0f\x85'
    start=b'archive '+opcode
    target=25
    raw=start+struct.pack('<i',target-(len(start)+4))+b'abcd'*128
    transformed=start+bytes((0xfe,0,0,target))+raw[len(start)+4:]
    encoded=lzma.compress(transformed,format=lzma.FORMAT_RAW,filters=filters)
    return from_raw(encoded,len(raw),method,struct.pack('<IB',1,0xfe)),raw


def prepare(disk):
    builder=runpy.run_path(str(root/'tools/build-fat32-image.py'))
    manifest=fixture_manifest(builder,root/'user/desktop-manifest.json')
    # Unmodified packed font from kolibrios/data/common/fonts/tahoma.kf.
    # Standalone CI checks out only the native tree.
    stock=(Path(__file__).parent/'fixtures/tahoma.kp').read_bytes()
    assert stock.startswith(b'KPCK')
    assert unpack(stock)==(root/'user/fb2read/tahoma.kf').read_bytes()
    with tempfile.TemporaryDirectory() as tmp:
        items={'DATA.BIN':data,'STOCK.KP':stock,'BAD.KP':stock[:30],'READONLY.BIN':b'original'}
        for method in (65,129): items[f'F{method}.KP']=branch_fixture(method)[0]
        for name,blob in items.items():
            path=Path(tmp)/name; path.write_bytes(blob)
            manifest['/'+name]=str(path)
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])


def check(art,disk):
    d=h['Desktop'](art)
    d.click(987,25); d.click(987,25); d.move(900,620)
    def label(s,y=128,partial=False):
        def match(f):
            for row in range(9):
                for k,ch in enumerate(s.encode()):
                    pattern=font[ch*9+row]
                    for bit in range(5):
                        if partial and not (pattern&(1<<bit)): continue
                        i=3*((124+y+row)*1024+262+k*6+bit)
                        color=0 if pattern&(1<<bit) else 255
                        if f[i:i+3]!=bytes([color])*3: return False
            return True
        try:
            d.wait(s,match,timeout=30)
        except ValueError as exc:
            frame=h['runtime']['parse_ppm'](h['runtime']['logical_capture'](art,'failure.ppm'))[2]
            def line(x,y,count):
                out=[]
                for k in range(count):
                    rows=bytes(sum((frame[3*((y+j)*1024+x+6*k+b)]==0)<<b for b in range(5)) for j in range(9))
                    out.append(next((chr(c) for c in range(32,127) if font[c*9:c*9+9]==rows),'?'))
                return ''.join(out).rstrip()
            raise AssertionError(f"{s!r} expected, saw {line(262,124+y,76)!r} for {line(329,132,48)!r}") from exc
    def set_field(index,s):
        d.click(361,137+25*index)
        d.key('delete')
        for c in s: d.key('dot' if c=='.' else c)
    def action(src,dest,key,result):
        set_field(0,src); set_field(1,dest)
        # Help clears the old result so repeated operations require fresh pixels.
        d.click(724,186); d.key(key); label(result)
    def read(path): return fat(disk.read_bytes()).read('/'+path)
    label('KPack - Kolibri Packer',89)
    action('data.bin','data.kp','f5','OK! Compression ratio:')
    packed=read('DATA.KP')
    assert unpack(packed)==data
    action('data.kp','round.bin','f6','Unpacked successful')
    assert read('ROUND.BIN')==data
    action('stock.kp','font.kf','f6','Unpacked successful')
    assert read('FONT.KF')==unpack(read('STOCK.KP'))
    action('f65.kp','readonly.bin','f6','Cannot save output file.')
    assert read('READONLY.BIN')==b'original'
    for method in (65,129):
        action(f'f{method}.kp','out.bin','f6','Unpacked successful')
        assert read('OUT.BIN')==branch_fixture(method)[1]
    action('bad.kp','out.bin','f6','File is damaged.')
    assert read('OUT.BIN')==branch_fixture(129)[1]
    print('PASS: stock KPack desktop, guest compression decoded by host LZMA, binary round trip, '
          'stock packed font, both branch filters, truncated file leaves previous output intact')


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('path',type=Path); p.add_argument('disk',type=Path,nargs='?')
    p.add_argument('--prepare',action='store_true'); args=p.parse_args()
    if args.prepare: prepare(args.path)
    else: check(args.path,args.disk)
