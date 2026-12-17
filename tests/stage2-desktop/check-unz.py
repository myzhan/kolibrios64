#!/usr/bin/env python3
"""Drive the native ZIP Unarchiver through the classic desktop."""

import argparse
from fixture_manifest import fixture_manifest
from io import BytesIO
from pathlib import Path
import random
import runpy
import struct
import tempfile
import time
from zlib import crc32
from zipfile import ZIP_DEFLATED, ZIP_STORED, ZipFile, ZipInfo

common = runpy.run_path(str(Path(__file__).with_name('check-kiv.py')))
runtime = common['runtime']
monitor = common['monitor']
builder = common['builder']
Fat32 = common['model']['Fat32']
Fat32Error = common['model']['Fat32Error']
STORED = b'Archive member stored as-is\n' * 320
DEFLATED = b'KolibriOS and FAT32\n' * 820
MIXED = random.Random(64).randbytes(14000)
SPACED = b'Quoted member name in batch mode.'
ZIP_NAMES = {
    'CAFé.TXT': b'CP437 two-byte conversion',
    '│.TXT': b'CP437 three-byte conversion',
    'КНИГА.TXT': b'native UTF-8',
    'Révisé.TXT': b'Info-ZIP Unicode Path',
    'BELé.TXT': b'stale Info-ZIP field uses CP437',
    'PLAIN.TXT': b'invalid Unicode extra uses the original name',
}


class StreamingArchive(BytesIO):
    def seek(self, *_args):
        raise OSError('non-seekable ZIP output')


def zip64_records():
    """Build compact files that exercise ZIP64 fields without a large disk."""
    plain = BytesIO()
    with ZipFile(plain, 'w') as archive:
        info = ZipInfo('LOCAL.TXT')
        info.compress_type = ZIP_DEFLATED
        with archive.open(info, 'w', force_zip64=True) as member:
            member.write(DEFLATED)

    streamed = StreamingArchive()
    with ZipFile(streamed, 'w') as archive:
        with archive.open('FIRST.TXT', 'w', force_zip64=True) as member:
            member.write(STORED)
        info = ZipInfo('NOTES.TXT')
        info.compress_type = ZIP_DEFLATED
        with archive.open(info, 'w') as member:
            member.write(DEFLATED)

    raw = streamed.getvalue()
    end = raw.rfind(b'PK\x05\x06')
    central_start, = struct.unpack_from('<I', raw, end + 16)
    marker, checksum, packed, size = struct.unpack_from('<4I', raw, central_start - 16)
    assert marker == 0x08074b50
    # The second member has narrow local fields. Its central offset is
    # ZIP64, so its data descriptor uses QWORD sizes even without a
    # signature. Converting only this final descriptor preserves offsets.
    local_data = bytearray(raw[:central_start - 16] + struct.pack('<IQQ', checksum, packed, size))

    def widen(*, oversized=False, broken_extra=False, wrong_disk=False):
        position = central_start
        central = bytearray()
        index = 0
        while position < end:
            header = bytearray(raw[position:position + 46])
            assert header[:4] == b'PK\x01\x02'
            name_len, extra_len, comment_len = struct.unpack_from('<3H', header, 28)
            assert extra_len == comment_len == 0
            name = raw[position + 46:position + 46 + name_len]
            packed, size = struct.unpack_from('<2I', header, 20)
            offset, = struct.unpack_from('<I', header, 42)
            struct.pack_into('<I', header, 42, 0xffffffff)
            if index == 0:
                struct.pack_into('<2I', header, 20, 0xffffffff, 0xffffffff)
                struct.pack_into('<H', header, 34, 0xffff)
                extended_size = (1 << 32) + size if oversized else size
                fields = struct.pack('<QQQI', extended_size, packed, offset, 0)
            else:
                # If only the local-header offset is wide, it is the
                # first and only ZIP64 value in this central entry.
                struct.pack_into('<H', header, 6, 45)
                struct.pack_into('<H', local_data, offset + 4, 45)
                fields = struct.pack('<Q', offset)
            extra = (struct.pack('<HHB', 0xbeef, 1, 7)
                     + struct.pack('<HH', 1, len(fields) + int(broken_extra)) + fields)
            struct.pack_into('<H', header, 30, len(extra))
            central.extend(header + name + extra)
            position += 46 + name_len
            index += 1

        wide_at = len(local_data) + len(central)
        wide_end = struct.pack('<IQHHIIQQQQ', 0x06064b50, 44, 45, 45, 0, 0, index,
                               index, len(central), len(local_data))
        locator = struct.pack('<IIQI', 0x07064b50, 0, wide_at, 2 if wrong_disk else 1)
        # The locator falls outside Unz's tail buffer at this comment size.
        comment = b'w' * 65535
        legacy_end = struct.pack('<I4H2IH', 0x06054b50, 0, 0, 0xffff, 0xffff,
                                 0xffffffff, 0xffffffff, len(comment))
        return local_data + central + wide_end + locator + legacy_end + comment

    invalid_descriptor = bytearray(raw)
    marker = invalid_descriptor.index(b'PK\x07\x08', 30, central_start)
    invalid_descriptor[marker + 4] ^= 1
    wide = widen()
    for blob, name, content in ((plain.getvalue(), 'LOCAL.TXT', DEFLATED),
                                (wide, 'FIRST.TXT', STORED), (wide, 'NOTES.TXT', DEFLATED)):
        with ZipFile(BytesIO(blob)) as archive:
            assert archive.read(name) == content
    return {
        '/LOCAL.ZIP': plain.getvalue(),
        '/WIDE.ZIP': wide,
        '/HUGE.ZIP': widen(oversized=True),
        '/EXTRA.ZIP': widen(broken_extra=True),
        '/VOLUME.ZIP': widen(wrong_disk=True),
        '/DESC.ZIP': invalid_descriptor,
    }


def zip_name_records():
    def unicode_path(raw, name, checksum=None):
        content = struct.pack('<BI', 1, crc32(raw) if checksum is None else checksum) + name
        return struct.pack('<HH', 0x7075, len(content)) + content

    def stored_archive(entries):
        local, central = bytearray(), bytearray()
        for raw, flags, extra, data in entries:
            checksum = crc32(data)
            meta = (flags, ZIP_STORED, 0, 0, checksum, len(data), len(data), len(raw), len(extra))
            central.extend(struct.pack('<I6H3I5H2I', 0x02014b50, 20, 20, *meta, 0, 0, 0, 0, len(local))
                           + raw + extra)
            local.extend(struct.pack('<I5H3I2H', 0x04034b50, 20, *meta) + raw + extra + data)
        tail = struct.pack('<I4H2IH', 0x06054b50, 0, 0, len(entries), len(entries),
                           len(central), len(local), 0)
        return local + central + tail

    flagged = 'КНИГА.TXT'.encode()
    infozip = unicode_path(b'ALIAS.TXT', 'Révisé.TXT'.encode())
    stale = unicode_path(b'BEL\x82.TXT', b'WRONG.TXT', checksum=0)
    bad_unicode = unicode_path(b'PLAIN.TXT', b'\xc0\xaf.txt')
    return {
        '/NAMES.ZIP': stored_archive([
            (b'CAF\x82.TXT', 0, b'', ZIP_NAMES['CAFé.TXT']),
            (b'\xb3.TXT', 0, b'', ZIP_NAMES['│.TXT']),
            (flagged, 0x800, b'', ZIP_NAMES['КНИГА.TXT']),
            (b'ALIAS.TXT', 0, infozip, ZIP_NAMES['Révisé.TXT']),
            (b'BEL\x82.TXT', 0, stale, ZIP_NAMES['BELé.TXT']),
            (b'PLAIN.TXT', 0, bad_unicode, ZIP_NAMES['PLAIN.TXT']),
        ]),
        '/BADUTF.ZIP': stored_archive([(b'BAD\xc0\xaf.TXT', 0x800, b'', b'Invalid name')]),
    }


LONG_MEMBER = 'LONG/' + 'я' * 120 + '.txt'


def fixture(disk):
    stream = StreamingArchive()
    records = [
        ('FIRST.TXT', STORED, ZIP_STORED),
        ('DOCS/', b'', ZIP_STORED),
        ('DOCS/NOTES.TXT', DEFLATED, ZIP_DEFLATED),
        ('DOCS/GAPS/', b'', ZIP_STORED),
        ('DOCS/MIXED.BIN', MIXED, ZIP_DEFLATED),
        ('EMPTY.TXT', b'', ZIP_DEFLATED),
    ]
    records.extend((f'N{index}.TXT', bytes([index]), ZIP_STORED) for index in range(10))
    with ZipFile(stream, 'w') as zipfile:
        for name, data, method in records:
            zipfile.writestr(name, data, compress_type=method)
        zipfile.comment = b'x' * 64000
    corrupt = BytesIO()
    with ZipFile(corrupt, 'w') as zipfile:
        zipfile.writestr('BROKEN.TXT', STORED)
    invalid = bytearray(corrupt.getvalue())
    # Both published checksums agree with each other. The actual data
    # differs, so extraction must discard previously appended chunks.
    central = invalid.index(b'PK\x01\x02')
    struct.pack_into('<I', invalid, 14, 0)
    struct.pack_into('<I', invalid, central + 16, 0)
    command_archive = BytesIO()
    with ZipFile(command_archive, 'w') as zipfile:
        zipfile.writestr('FIRST.TXT', STORED)
        zipfile.writestr('DOCS/NOTES.TXT', DEFLATED, compress_type=ZIP_DEFLATED)
        zipfile.writestr('ONE TWO.TXT', SPACED)
        zipfile.writestr('SKIP.BIN', b'unselected member')
    long_archive = BytesIO()
    with ZipFile(long_archive, 'w') as zipfile:
        zipfile.writestr(LONG_MEMBER, DEFLATED, compress_type=ZIP_DEFLATED)
    manifest = fixture_manifest(builder, common['ROOT'] / 'user/desktop-manifest.json')
    # Info-ZIP -X: public prefix, then encrypted stored and deflated
    # members with data descriptors. Keep the host zip utility optional.
    locked = Path(__file__).with_name('fixtures') / 'unz-password.zip'
    manifest = {'/LOCKED.ZIP': locked, **manifest}
    with tempfile.TemporaryDirectory() as folder:
        for index, (name, content) in enumerate({
            '/LONG.ZIP': long_archive.getvalue(),
            '/SAMPLE.ZIP': stream.getvalue(),
            '/BAD.ZIP': invalid,
            '/PICK/KEEP.TXT': b'',
            '/ALL/KEEP.TXT': b'',
            '/CLI.ZIP': command_archive.getvalue(),
            '/CLIOUT/KEEP.TXT': b'',
            '/MISS/KEEP.TXT': b'',
            **zip64_records(),
            **zip_name_records(),
        }.items()):
            source = Path(folder) / str(index)
            source.write_bytes(content)
            manifest[name] = source
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])


def check(art, disk):
    serial = art / 'serial.log'
    x, y = 517, 387

    def wait(description, probe):
        stop = time.monotonic() + 30
        while time.monotonic() < stop:
            if probe():
                return
            time.sleep(0.15)
        raise ValueError(f'missing {description}')

    def click(tx, ty):
        nonlocal x, y
        while (x, y) != (tx, ty):
            dx, dy = (max(-127, min(127, delta)) for delta in (tx - x, ty - y))
            monitor(art, f'mouse_move {dx} {dy}')
            x, y = x + dx, y + dy
            time.sleep(0.055)
        for state in (1, 0):
            monitor(art, f'mouse_button {state}')
            time.sleep(0.14)

    def keys(*names):
        for name in names:
            monitor(art, f'sendkey {name} 35')
            time.sleep(0.11)

    def type_line(line):
        chars = {'/': 'slash', '.': 'dot', ' ': 'spc', '-': 'minus', '"': 'shift-apostrophe'}
        keys(*(chars.get(char, char) for char in line), 'ret')

    def path(key, name):
        keys(key)
        type_line(name)

    def text(label, left, top, value, ink='e9edf2', bg='182532'):
        fg, background = bytes.fromhex(ink), bytes.fromhex(bg)
        if value.isascii():
            expected = runtime['glyph_line'](value, fg, background)
        else:
            unicode_font = (common['ROOT'] / 'user/charsets/fonts/Unicode-8x16.raw').read_bytes()
            letters = [runtime['glyph_line'](char, fg, background) if char.isascii() else
                       b''.join(fg if row & (1 << bit) else background
                                for row in unicode_font[ord(char)*16:(ord(char)+1)*16]
                                for bit in range(8)) for char in value]
            expected = b''.join(letter[row:row + 24] for row in range(0, 16 * 24, 24)
                                for letter in letters)

        def matches():
            try:
                frame = runtime['logical_capture'](art, 'unz-current.ppm')
            except (OSError, ValueError):
                return False
            return runtime['crop'](frame, left, top, len(value) * 8, 16) == expected

        wait(label, matches)

    def file(name):
        try:
            return Fat32(disk.read_bytes()).read(name)
        except Fat32Error:
            return None

    wait('desktop boot', lambda: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
    click(32, 754)
    click(100, 519)
    click(300, 726)
    text('window', 204, 232, 'ZIP', 'ade8f4', '263b4c')
    click(800, 241)
    text('zip-picker', 396, 425, 'LOCKED.ZIP')
    click(423, 432)
    keys('ret')
    text('picked-archive', 204, 300, 'PUBLIC.TXT', bg='365672')
    click(800, 267)
    wait('folder picker', lambda: runtime['crop'](
        runtime['logical_capture'](art, 'unz-current.ppm'), 322, 393, 1, 1) == bytes.fromhex('304b65'))
    keys('f4')
    text('picked-folder', 252, 258, '/', bg='263b4c')
    keys('f5')
    text('password', 204, 498, 'Password', 'ade8f4')
    keys('a', 'b', 'c')
    text('masked', 204, 524, '***')
    keys('esc')
    assert file('/PUBLIC.TXT') is None
    keys('f5')
    type_line('wrong')
    text('wrong-password', 204, 498, 'Extraction stopped.')
    assert file('/PUBLIC.TXT') is None and file('/LOCK.TXT') is None
    keys('f5')
    type_line('pass')
    text('decrypted', 204, 498, 'Extraction complete.')
    assert file('/PUBLIC.TXT') == b'public'
    assert file('/LOCK.TXT') == b'locked payload\n'
    with ZipFile(Path(__file__).with_name('fixtures') / 'unz-password.zip') as locked:
        year, month, day, hour, minute, sec = locked.getinfo('LOCK.TXT').date_time
        modified = (year-1980) << 25 | month << 21 | day << 16 | hour << 11 | minute << 5 | sec//2
        assert Fat32(disk.read_bytes()).resolve('/LOCK.TXT').modified == modified
    assert file('/PACK.TXT') == b'compressed data\n' * 1100
    path('f4', '/pick')
    keys('down', 'f2')
    text('password-again', 204, 498, 'Password', 'ade8f4')
    type_line('pass')
    text('single-decrypted', 204, 498, 'Extraction complete.')
    assert file('/PICK/LOCK.TXT') == b'locked payload\n'
    assert file('/PICK/PACK.TXT') is None
    print('PASS: ZIP and folder pickers, password masking, cancellation, retry, stored and Deflate')
    path('f3', '/sample.zip')
    text('archive', 204, 300, 'FIRST.TXT', bg='365672')
    path('f4', '/pick')
    text('target-path', 252, 258, '/pick', bg='263b4c')
    click(420, 340)
    text('row-selection', 204, 332, 'DOCS/NOTES.TXT', bg='365672')
    keys('f2')
    text('selected', 204, 498, 'Extraction complete.')
    assert file('/PICK/DOCS/NOTES.TXT') == DEFLATED
    assert file('/PICK/FIRST.TXT') is None
    keys('f2')
    text('collision', 204, 498, 'Extraction stopped.')
    assert file('/PICK/DOCS/NOTES.TXT') == DEFLATED
    print('PASS: classic menu launch, archive listing, mouse selection, single extract and collision protection')

    path('f4', '/all')
    text('target-all', 252, 258, '/all', bg='263b4c')
    keys('f5')
    text('batch', 204, 498, 'Extraction complete.')
    assert file('/ALL/FIRST.TXT') == STORED
    assert file('/ALL/DOCS/NOTES.TXT') == DEFLATED
    assert file('/ALL/DOCS/MIXED.BIN') == MIXED
    assert file('/ALL/EMPTY.TXT') == b''
    assert file('/ALL/N9.TXT') == b'\x09'
    assert Fat32(disk.read_bytes()).resolve('/ALL/DOCS/GAPS').attr & 0x10
    keys('pgdn', 'pgdn')
    text('scrolled', 204, 476, 'N9.TXT', bg='365672')
    print('PASS: page navigation, stored and DEFLATE entries, data descriptors, nested directories and empty files')

    path('f3', '/long.zip')
    text('long member', 204, 300, 'LONG/', bg='365672')
    keys('f2')
    text('long extraction', 204, 498, 'Extraction complete.')
    assert Fat32(disk.read_bytes(), long_names=True).read('/ALL/' + LONG_MEMBER) == DEFLATED
    path('f3', '/bad.zip')
    keys('f2')
    text('crc', 204, 498, 'Extraction stopped.')
    assert file('/ALL/BROKEN.TXT') is None
    keys('esc')
    print('PASS: failing CRC cancels the staged FAT32 file after a partial write')

    click(32, 754)
    click(100, 699)
    type_line('unz "/sample.zip"')
    text('run-argument', 332, 420, 'FIRST.TXT', bg='365672')
    keys('esc')
    print('PASS: Run opens a ZIP passed as a quoted native launch argument')

    click(32, 754)
    click(100, 699)
    type_line('unz -h -o /cliout -f "one two.txt" docs/notes.txt -f first.txt /cli.zip')
    wait('headless selected members', lambda: file('/CLIOUT/DOCS/NOTES.TXT') == DEFLATED
         and file('/CLIOUT/FIRST.TXT') == STORED)
    volume = Fat32(disk.read_bytes())
    destination = volume.resolve('/CLIOUT')
    files = [entry for entry in volume._scan(volume._dir_bytes(destination.cluster))
             if not entry.attr & 0x10 and entry.name not in ('KEEP.TXT', 'FIRST.TXT')]
    assert len(files) == 1
    assert volume.read('/CLIOUT/' + files[0].name) == SPACED
    assert file('/CLIOUT/SKIP.BIN') is None

    click(854, 160)
    click(854, 160)

    def terminal(label, value):
        expected = runtime['glyph_line'](value, bytes.fromhex('e9edf2'), bytes.fromhex('10171f'))

        def matches():
            try:
                frame = runtime['logical_capture'](art, f'unz-console-{label}.ppm')
            except (OSError, ValueError):
                return False
            return any(runtime['crop'](frame, 204, 234 + 16 * row, len(value) * 8, 16) == expected
                       for row in range(17))

        wait(label, matches)

    terminal('prompt', '0:/> ')
    type_line('run /programs/unz.bin -h -f first.txt /cli.zip')
    terminal('success', 'Exit status: 0')
    assert file('/CLI/FIRST.TXT') == STORED
    assert file('/CLI/SKIP.BIN') is None
    type_line('run /programs/unz.bin -h -o /miss -f n0.txt nope /sample.zip')
    terminal('missing-member', 'Exit status: 1')
    assert file('/MISS/N0.TXT') is None
    type_line('run /programs/unz.bin -h -x /sample.zip')
    terminal('syntax', 'Exit status: 2')
    print('PASS: headless quoted and repeated selectors, implicit directory, and shell exit status')

    type_line('clear')
    type_line('run /programs/unz.bin -h /local.zip')
    terminal('local-zip64', 'Exit status: 0')
    assert file('/LOCAL/LOCAL.TXT') == DEFLATED
    type_line('clear')
    type_line('run /programs/unz.bin -h /wide.zip')
    terminal('wide-zip64', 'Exit status: 0')
    assert file('/WIDE/FIRST.TXT') == STORED
    assert file('/WIDE/NOTES.TXT') == DEFLATED
    print('PASS: local-only ZIP64 sizes and streaming ZIP64 with a maximum-length archive comment')

    for name in ('huge', 'extra', 'volume', 'desc'):
        type_line('clear')
        type_line(f'run /programs/unz.bin -h /{name}.zip')
        terminal('invalid-' + name, 'Exit status: 1')
        assert file('/' + name.upper() + '/FIRST.TXT') is None
    print('PASS: out-of-range lengths, malformed extra fields, multi-volume markers and bad descriptors')

    type_line('clear')
    type_line('run /programs/unz.bin -h /names.zip')
    terminal('encoded-names', 'Exit status: 0')
    volume = Fat32(disk.read_bytes())
    destination = volume.resolve('/NAMES')
    written = {
        volume.read('/NAMES/' + entry.name): entry.name
        for entry in volume._scan(volume._dir_bytes(destination.cluster)) if not entry.is_dir
    }
    assert set(written) == set(ZIP_NAMES.values())
    verify_lfn = runpy.run_path(str(Path(__file__).with_name('check-native.py')))['check_long_record']
    for name, content in ZIP_NAMES.items():
        if name.isascii():
            assert written[content] == name
        else:
            verify_lfn(volume, '/NAMES', written[content], name, content)

    type_line('clear')
    type_line('run /programs/unz.bin -h /badutf.zip')
    terminal('invalid-utf8', 'Exit status: 1')
    assert 'BADUTF' not in {entry.name for entry in Fat32(disk.read_bytes()).root()}
    keys('esc')

    click(32, 754)
    click(100, 519)
    click(300, 726)
    path('f3', '/names.zip')
    text('legacy-glyph', 204, 300, 'CAFé.TXT', bg='365672')
    text('cyrillic-glyph', 204, 332, 'КНИГА.TXT')
    text('unicode-override-glyph', 204, 348, 'Révisé.TXT')
    keys('esc')
    print('PASS: CP437, UTF-8 and Info-ZIP names render and persist; stale or malformed fields fall back')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('disk', type=Path)
    parser.add_argument('--prepare', action='store_true')
    parser.add_argument('--art-dir', type=Path)
    args = parser.parse_args()
    if args.prepare:
        fixture(args.disk)
    elif args.art_dir:
        check(args.art_dir.resolve(), args.disk.resolve())
    else:
        parser.error('--art-dir is required when checking a guest')
