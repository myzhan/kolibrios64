#!/usr/bin/env python3
"""Extract the stock FB2 reader's Tahoma KF font, code page and toolbar icons."""
import argparse
import lzma
from pathlib import Path
import struct
from PIL import Image

ROOT=Path(__file__).resolve().parents[1]


def build(source,out):
    data=(source/'data/common/fonts/tahoma.kf').read_bytes()
    if data.startswith(b'KPCK'):
        length,method=struct.unpack_from('<II',data,4)
        if method!=1 or not 156<=length<=1024*1024:
            raise ValueError('unsupported font packing')
        stream=data[11:12]+data[12:16][::-1]+data[16:]
        decoder=lzma.LZMADecompressor(format=lzma.FORMAT_RAW,filters=[
            dict(id=lzma.FILTER_LZMA1,dict_size=1<<(length-1).bit_length())])
        data=decoder.decompress(stream,max_length=length)
        if len(data)!=length:
            raise ValueError('truncated KF font')
    out.mkdir(parents=True,exist_ok=True)
    (out/'tahoma.kf').write_bytes(data)
    icons=Image.open(source/'data/common/icons18.png').convert('RGBA')
    buf=bytearray()
    for idx in (30,31,3,49,66,60):
        tile=icons.crop((0,18*idx,18,18*(idx+1)))
        for r,g,b,a in tile.get_flattened_data():
            buf.extend((b,g,r,a))
    (out/'toolbar.bgra').write_bytes(buf)
    # CP1251 punctuation and non-Russian Cyrillic. Lookup for Unicode input.
    points=[]
    for byte in range(128,256):
        try:
            points.append((ord(bytes([byte]).decode('cp1251')),byte))
        except UnicodeDecodeError:
            pass
    (out/'unicode.tbl').write_bytes(b''.join(struct.pack('<HB',u,b) for u,b in sorted(points)))


if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--source',type=Path,default=ROOT.parent/'kolibrios')
    ap.add_argument('--out',type=Path,default=ROOT/'user/fb2read')
    args=ap.parse_args()
    build(args.source,args.out)
