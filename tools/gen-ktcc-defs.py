#!/usr/bin/env python3
"""Generate KTCC import definitions from the native libraries installed in /LIB."""
import argparse
import json
import lzma
from pathlib import Path
import re
import struct

ROOT = Path(__file__).resolve().parents[1]
MANIFEST = ROOT / 'user/desktop-manifest.json'
LIB = '/KOLIBRIOS/DEVELOP/TCC/LIB/'
OUTPUT = Path('build/user-ktcc/defs')
MAX_SIZE = 8 << 20
MAX_SPAN = 64 << 20


def unpack_kpck(data):
    """Follow kernel/app/kpck.inc, including the optional x86 branch filter."""
    size, method = struct.unpack_from('<II', data, 4)
    if not 16 <= size <= MAX_SIZE or method not in (1, 65, 129):
        raise ValueError('invalid KPCK length or method')
    end = len(data) if method == 1 else len(data) - 5
    if end < 16:
        raise ValueError('short KPCK stream')
    decoder = lzma.LZMADecompressor(format=lzma.FORMAT_RAW, filters=[
        dict(id=lzma.FILTER_LZMA1, dict_size=MAX_SIZE)])
    raw = decoder.decompress(b'\0' + data[12:16][::-1] + data[16:end], size)
    if len(raw) != size:
        raise ValueError('short KPCK output')
    if method == 1:
        return raw

    raw = bytearray(raw)
    count, marker = struct.unpack_from('<IB', data, end)
    opcode = re.compile(rb'[\xe8\xe9]|\x0f[\x80-\x8f]' if method == 129 else rb'[\xe8\xe9]')
    pos = 0
    while count:
        match = opcode.search(raw, pos)
        if not match or match.end() + 4 > size:
            raise ValueError('missing KPCK branch')
        pos = match.end()
        if raw[pos] != marker:
            continue
        target = int.from_bytes(raw[pos + 1:pos + 4], 'big')
        if target >= size:
            raise ValueError('invalid KPCK branch target')
        struct.pack_into('<i', raw, pos, target - (pos + 4))
        pos += 4
        count -= 1
    return bytes(raw)


def exports(data):
    """Read the named slots in table order, retaining aliases at the same RVA."""
    if not 16 <= len(data) <= MAX_SIZE:
        raise ValueError('invalid library length')
    if data.startswith(b'KPCK'):
        data = unpack_kpck(data)
    magic, size, count = struct.unpack_from('<8sII', data)
    if size != len(data) or not 1 <= count <= 256:
        raise ValueError('invalid library size or export count')
    if magic == b'K64LIB01':
        return []  # ordinal-only format
    if magic not in (b'K64LIB02', b'K64LIB03'):
        raise ValueError(f'unknown library format {magic!r}')

    rw, memory, relocs, end = struct.unpack_from('<4I', data, 16)
    v3 = magic == b'K64LIB03'
    table = 40 if v3 else 32
    deps, imports = struct.unpack_from('<II', data, 32) if v3 else (0, 0)
    strings = table + count * 8 + relocs * 4 + deps * 4 + imports * 12
    if (not strings <= end < rw <= size <= memory <= MAX_SPAN or rw % 4096
            or relocs > MAX_SIZE // 8 or imports > 256):
        raise ValueError('invalid library table bounds')
    names = []
    for i in range(count):
        entry, offset = struct.unpack_from('<II', data, table + i * 8)
        if entry & 0x80000000:
            if entry - 0x80000000 >= imports:
                raise ValueError(f'invalid forwarded export {i}')
        elif not end <= entry < (memory if v3 else rw):
            raise ValueError(f'invalid export address {i}')
        if not offset:
            continue  # anonymous slot
        stop = data.find(b'\0', offset, min(offset + 64, end))
        if offset < strings or stop <= offset:
            raise ValueError(f'invalid export name {i}')
        name = data[offset:stop]
        if name in names:
            raise ValueError(f'duplicate export {name!r}')
        names.append(name)
    return names


def token(name):
    if name.upper() not in (b'LIBRARY', b'EXPORTS') and re.fullmatch(rb'[A-Za-z_][A-Za-z0-9_.-]*', name):
        return name
    if re.search(rb'["\x00-\x1f\x7f]', name):
        raise ValueError(f'unrepresentable DEF name {name!r}')
    return b'"' + name + b'"'


def definitions(manifest):
    result = {}
    for path, source in manifest.items():
        if not re.fullmatch(r'/LIB/[^/]+\.K64', path):
            continue
        try:
            symbols = exports((ROOT / source).read_bytes())
            if not symbols:
                continue
            module = Path(path).name.encode('ascii')
            header = b'LIBRARY ' + token(module) + b'\n\nEXPORTS\n'
            result[LIB + Path(path).stem + '.DEF'] = header + b''.join(
                token(symbol) + b'\n' for symbol in symbols)
        except (ValueError, struct.error, lzma.LZMAError) as exc:
            raise SystemExit(f'{path} ({source}): {exc}') from exc
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--check', action='store_true', help='verify installed definitions without writing')
    args = parser.parse_args()
    manifest = json.loads(MANIFEST.read_text())
    files = definitions(manifest)
    required = {path: str(OUTPUT / Path(path).name.lower()) for path in files}
    # Original KTCC uses -ldialog for the exports of proc_lib.obj.
    required[LIB+'DIALOG.DEF'] = required[LIB+'PROC_LIB.DEF']
    required[LIB+'INI.DEF'] = required[LIB+'LIBINI.DEF']
    installed = {path: src for path, src in manifest.items()
                 if path.startswith(LIB) and path.endswith('.DEF')}
    if required != installed:
        mismatch = sorted(set(required.items()) ^ set(installed.items()))
        raise SystemExit(f'{MANIFEST}: inconsistent KTCC definition paths {mismatch}')

    if not args.check:
        (ROOT / OUTPUT).mkdir(parents=True, exist_ok=True)
    stale = []
    for path, contents in files.items():
        target = ROOT / required[path]
        if target.is_file() and target.read_bytes() == contents:
            continue
        if args.check:
            stale.append(path)
        else:
            target.write_bytes(contents)
    if stale:
        raise SystemExit('missing or stale KTCC definitions: ' + ', '.join(stale))
    count = sum(content.count(b'\n') - 3 for content in files.values())
    print(f'KTCC definitions: {len(files)} libraries, {count} named exports')


if __name__ == '__main__':
    main()
