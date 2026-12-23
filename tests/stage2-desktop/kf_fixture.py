"""Stock glyphs in a KPCK font larger than the old icon-bank buffer."""
import lzma
from pathlib import Path
import struct


def packed_kf(omit=None):
    font=(Path(__file__).resolve().parents[2]/'user/fb2read/tahoma.kf').read_bytes()
    # Relocate every size record beyond the previous 536576-byte ceiling.
    table=list(struct.unpack_from('<39I',font))
    if omit is not None:
        table[omit-8]=0xffffffff
    gap=540672
    expanded=struct.pack('<39I',*(v if v==0xffffffff else v+gap for v in table))+bytes(gap)+font[156:]
    raw=lzma.compress(expanded,format=lzma.FORMAT_RAW,
                      filters=[dict(id=lzma.FILTER_LZMA1,dict_size=1<<20)])
    return b'KPCK'+struct.pack('<II',len(expanded),1)+raw[1:5][::-1]+raw[5:]
