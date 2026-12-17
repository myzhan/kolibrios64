#!/usr/bin/env python3
"""Extract the two-cell U+3000..U+9FFF glyphs from GNU Unifont 16.0.04."""
import argparse
import gzip
import hashlib
from pathlib import Path

SOURCE = 'https://unifoundry.com/pub/unifont/unifont-16.0.04/font-builds/unifont-16.0.04.hex.gz'
SHA256 = 'f9c8c7802453f47be02677176aeac2342ee96d354fad7a26cedcce48e68e1d9f'
DEST = Path(__file__).resolve().parents[1] / 'user/charsets/fonts/CJK16.RAW'


def convert(source):
    if hashlib.sha256(source).hexdigest() != SHA256:
        raise ValueError('expected the original gzip archive from ' + SOURCE)
    glyphs = {}
    for line in gzip.decompress(source).splitlines():
        key, pixels = line.split(b':')
        code = int(key, 16)
        if not 0x3000 <= code < 0xa000:
            continue
        rows = bytes.fromhex(pixels.decode('ascii'))
        if len(rows) == 16:
            rows = b''.join((row << 4).to_bytes(2, 'big') for row in rows)
        if len(rows) != 32 or code in glyphs:
            raise ValueError(f'invalid glyph at U+{code:04X}')
        # Keep the original MSB-first rows in network byte order.
        glyphs[code] = rows
    return b''.join(glyphs[c] for c in range(0x3000, 0xa000))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__, epilog=SOURCE)
    parser.add_argument('archive', type=Path)
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    data = convert(args.archive.read_bytes())
    if args.check:
        if data != DEST.read_bytes():
            raise SystemExit('CJK16.RAW differs from the upstream glyphs')
    else:
        DEST.write_bytes(data)
