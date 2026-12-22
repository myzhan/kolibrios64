#!/usr/bin/env python3
"""Verify FAT32 image mounting with MBR, GPT and unpartitioned fixtures."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
desktop = runpy.run_path(str(HERE / 'demo-session.py'))
ROOT = desktop['ROOT']
model = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))
Fat32, Fat32Error = model['Fat32'], model['Fat32Error']
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
make_gpt = runpy.run_path(str(HERE / 'check-ata.py'))['make_gpt']
SECTOR = 512
PART_SECTORS = 34 * 2048
STARTS = (2048, 2048 + PART_SECTORS)
IMG_PATH = '/DUAL.IMG'


def make_inner(directory):
    raw = bytearray((STARTS[-1] + PART_SECTORS) * SECTOR)
    for i, (start, name, value) in enumerate(zip(STARTS, ('FIRST.TXT', 'SECOND.TXT'), (b'one', b'two'))):
        source = directory / name
        source.write_bytes(value)
        partition, _ = builder['build_image'](34, {'/' + name: source},
                                              include_roms=False, hidden_sectors=start)
        struct.pack_into('<B3xB3xII', raw, 446 + 16*i, 0, 0x0c, start, PART_SECTORS)
        raw[start*SECTOR:(start+PART_SECTORS)*SECTOR] = partition
    raw[510:512] = b'\x55\xaa'
    return raw


def fragment(image):
    volume = Fat32(image)
    original = volume.cluster_chain(volume.resolve(IMG_PATH).cluster)
    chain = original[:]
    # Cross the first leaf of the kernel's cluster map, and split the MBR
    # prefix from the first partition's data so contiguous reads cannot pass.
    for i, j in ((1, 9), (511, 4096), (2048, 16384)):
        a, b = volume.cluster_off(chain[i]), volume.cluster_off(chain[j])
        length = volume.cluster_bytes
        image[a:a+length], image[b:b+length] = image[b:b+length], image[a:a+length]
        chain[i], chain[j] = chain[j], chain[i]
    for offset in (volume.fat_start, volume.fat_start + volume.spf * SECTOR):
        for cluster, following in zip(chain, chain[1:] + [0x0fffffff]):
            struct.pack_into('<I', image, offset + 4*cluster, following)


def outer_size_mib(*fixtures):
    # Keep room for the complete desktop disk plus a MiB for directory
    # growth and guest writes. The larger outer disk has larger FATs too.
    mib = 1 << 20
    reserve = (builder['DESKTOP_SIZE_MIB'] + 1) * mib
    lengths = [path.stat().st_size for path in fixtures]
    size = (reserve + sum(lengths) + mib - 1) // mib
    while True:
        geometry = builder['pick_geometry'](size)
        cluster = geometry['cluster_bytes']
        used = sum((length + cluster - 1) // cluster for length in lengths)
        if (geometry['clusters'] - used) * cluster >= reserve:
            return size
        size += 1


def prepare(disk):
    manifest = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as directory:
        root = Path(directory)
        inner = make_inner(root)
        backing = root/'dual.img'
        backing.write_bytes(inner)
        manifest[IMG_PATH] = backing
        flat = root/'flat.img'
        flat.write_bytes(inner[STARTS[0]*SECTOR:STARTS[1]*SECTOR])
        manifest['/FLAT.IMG'] = flat
        gpt = root/'guid.img'
        with gpt.open('w+b') as stream:
            last, _ = make_gpt(stream, STARTS[1], PART_SECTORS)
            stream.truncate((last + 1) * SECTOR)
            mbr = bytearray(SECTOR)
            struct.pack_into('<B3xB3xII', mbr, 446, 0, 0xee, 1, last)
            mbr[510:512] = b'\x55\xaa'
            stream.seek(0)
            stream.write(mbr)
            stream.seek(STARTS[0]*SECTOR)
            stream.write(inner[STARTS[0]*SECTOR:])
        manifest['/GUID.IMG'] = gpt
        script = root/'vdroot.shs'
        script.write_text('#SHS\ncd /vd0\ncp first.txt 0:/VDFIRST.TXT\n'
                          'cd /vd0/2\ncp second.txt 0:/VDSECOND.TXT\n', encoding='ascii')
        manifest['/VDROOT.SHS'] = script
        size = outer_size_mib(backing, flat, gpt, script)
        outer, _ = builder['build_image'](size, manifest, writable_paths=(IMG_PATH, '/SETTINGS/SYSTEM.INI'))
        outer = bytearray(outer)
        fragment(outer)
        assert Fat32(outer).read(IMG_PATH) == inner
        disk.write_bytes(outer)


class ImageDesktop(desktop['Desktop']):
    def text(self, label, x, y, content, fg='e9edf2', bg='182532'):
        glyph_line = desktop['runtime']['glyph_line']
        expected = glyph_line(content, bytes.fromhex(fg), bytes.fromhex(bg))
        width = len(content)*24
        start = (1024*y+x)*3
        self.wait(label, lambda rgb: all(rgb[start+i*3072:start+i*3072+width] ==
                                         expected[i*width:(i+1)*width] for i in range(16)))

    def keys(self, *values):
        for key in values:
            self.key(key)

    def type_line(self, line):
        mapping = {'/':'slash', '.':'dot', ' ':'spc', '-':'minus', ':':'shift-semicolon',
                   '_':'shift-minus'}
        self.keys(*(mapping.get(ch, ch) for ch in line))

    def browse(self, part, device=0):
        self.text('Partition is visible',332,352,f'/vd{device}/{part}/','ade8f4')


def check(art, disk):
    ui = ImageDesktop(art)
    text, keys, type_line, browse = ui.text, ui.keys, ui.type_line, ui.browse

    def original():
        return Fat32(disk.read_bytes()).read(IMG_PATH)

    before = original()
    ui.click(32,754)
    ui.click(100,699)
    type_line('virtdisk -a /dual.img -s 512 -t raw -f ro')
    keys('ret')
    ui.move(990,700)
    text('CLI mounted the image read-only',410,389,'RO','acbccd','365672')
    ui.click(32,754)
    ui.click(100,699)
    type_line('term /vdroot.shs')
    keys('ret')

    def shell_copied_both_partitions(_):
        volume = Fat32(disk.read_bytes())
        try:
            return (volume.read('/VDFIRST.TXT'), volume.read('/VDSECOND.TXT')) == (b'one', b'two')
        except Fat32Error:
            return False

    ui.wait('Shell can enter both image partition roots without a trailing slash',
            shell_copied_both_partitions)
    keys('esc')
    keys('ret')
    browse(1)
    text('First FAT32 partition',396,385,'FIRST.TXT',bg='304b65')
    keys('f6')
    browse(2)
    text('Second FAT32 partition',396,385,'SECOND.TXT',bg='304b65')
    keys('f4')
    type_line('blocked.txt')
    keys('ret')
    type_line('no')
    keys('ret')
    text('Read-only write was refused',332,607,'Operation failed.','ade8f4')

    # Cycling off the image returns Files to the outer disk. Removing its
    # mounted backing file through the ordinary FAT32 API must fail.
    keys('f6')
    text('Outer filesystem',332,352,'/','ade8f4')
    entries = [entry.name for entry in Fat32(disk.read_bytes()).root()]
    index = entries.index('DUAL.IMG')
    keys(*(('right',) * (index//11)), *(('down',) * (index%11)))
    keys('delete','ret')
    text('Mounted backing file is pinned',332,607,'Operation failed.','ade8f4')
    assert original() == before
    keys('esc','delete','ret')
    text('First mount detached',344,636,'Image detached.','ade8f4')

    keys('f2')
    type_line('/dual.img')
    keys('f4','ret')
    text('Second mount is read/write',410,389,'RW','acbccd','365672')
    keys('ret')
    browse(1)
    keys('f4')
    type_line('written.txt')
    keys('ret')
    type_line('saved')
    keys('ret')
    text('Write through mounted file',396,405,'WRITTEN.TXT')
    keys('esc','delete','ret')
    text('Writable mount detached',344,636,'Image detached.','ade8f4')

    result = original()
    assert before[:STARTS[0]*SECTOR] == result[:STARTS[0]*SECTOR]
    assert before[STARTS[1]*SECTOR:] == result[STARTS[1]*SECTOR:]
    start, end = (s*SECTOR for s in STARTS)
    expected = Fat32(result[start:end])
    assert expected.read('/FIRST.TXT') == b'one'
    assert expected.read('/WRITTEN.TXT') == b'saved'

    for filename, device, marker in (('flat', 0, 'FIRST.TXT'), ('guid', 1, 'SECOND.TXT')):
        keys('f2')
        type_line(f'/{filename}.img')
        keys('ret')
        text(f'Attached {filename} image',344,636,'Image attached.','ade8f4')
        keys('ret')
        browse(1, device)
        text(f'FAT32 volume in {filename} image',396,385,marker,bg='304b65')
        keys('esc')
    keys('delete','ret')
    text('Detached GPT image alone',344,636,'Image detached.','ade8f4')
    keys('up','ret')
    browse(1)
    text('Unpartitioned volume remains mounted',396,385,'FIRST.TXT',bg='304b65')

    print('PASS: CLI and GUI image mounting, fragmented backing file, MBR/GPT/unpartitioned FAT32, source protection and persistent RW data')


ISO_BLOCK = 2048
OPTICAL_PAYLOAD = b'Optical read across sector boundaries.\r\n' * 101
UNICODE_NAME = 'Read me 日本.txt'


def iso_number(number, width):
    return number.to_bytes(width, 'little') + number.to_bytes(width, 'big')


def iso_record(extent, size, name, directory=False, *, continued=False, unit=0, gap=0, xar=0):
    record = bytearray(33 + len(name) + (1 - len(name) % 2))
    record[0] = len(record)
    record[1] = xar
    record[2:10] = iso_number(extent, 4)
    record[10:18] = iso_number(size, 4)
    record[18:25] = bytes((126, 1, 1, 0, 0, 0, 0))
    record[25] = (2 if directory else 0) | (0x80 if continued else 0)
    record[26:28] = bytes((unit, gap))
    record[28:32] = iso_number(1, 2)
    record[32] = len(name)
    record[33:33+len(name)] = name
    return record


def make_iso(joliet=False, *, session_lba=0, inherited_lba=None, payload=OPTICAL_PAYLOAD):
    blocks = 32
    image = bytearray(blocks * ISO_BLOCK)

    def put(block, payload):
        start = block * ISO_BLOCK
        image[start:start+len(payload)] = payload

    def tree(descriptor_block, root, directory, encoded=False):
        encode = 'utf-16-be' if encoded else 'ascii'
        root_record = iso_record(session_lba+root, ISO_BLOCK*2, b'\0', True)
        subdirectory = iso_record(session_lba+directory, ISO_BLOCK, 'DOCS'.encode(encode), True)
        descriptor = bytearray(ISO_BLOCK)
        descriptor[:7] = bytes([2 if encoded else 1]) + b'CD001\x01'
        descriptor[80:88] = iso_number(blocks, 4)
        descriptor[120:124] = iso_number(1, 2)
        descriptor[124:128] = iso_number(1, 2)
        descriptor[128:132] = iso_number(ISO_BLOCK, 2)
        descriptor[156:190] = root_record
        descriptor[881] = 1
        if encoded:
            descriptor[88:91] = b'%/E'
        put(descriptor_block, descriptor)
        put(root, root_record + iso_record(session_lba+root, ISO_BLOCK*2, b'\x01', True) + subdirectory)
        filename = 'JOLIET.TXT;1' if encoded else 'NOTICE.TXT;1'
        # The end of the first logical block is zero padding.
        extent = session_lba+29 if inherited_lba is None else inherited_lba
        size = len(payload) if inherited_lba is None else len(OPTICAL_PAYLOAD)
        put(root + 1, iso_record(extent, size, filename.encode(encode)))
        name = UNICODE_NAME + ';1' if encoded else 'NESTED.TXT;1'
        put(directory, iso_record(session_lba+directory, ISO_BLOCK, b'\0', True) +
            iso_record(session_lba+root, ISO_BLOCK*2, b'\x01', True) +
            iso_record(session_lba+29, len(payload), name.encode(encode)))

    tree(16, 20, 22)
    if joliet:
        tree(17, 24, 26, True)
    put(18 if joliet else 17, b'\xffCD001\x01')
    put(29, payload)
    return image


SPLIT_SECTIONS = (b'A' * 2003, b'B' * 1977, b'C' * 256)
SPLIT_DATA = b''.join(SPLIT_SECTIONS)


def make_split_iso(broken=False):
    volume = make_iso() + bytearray(8 * ISO_BLOCK)
    volume[16*ISO_BLOCK+80:16*ISO_BLOCK+88] = iso_number(len(volume)//ISO_BLOCK, 4)

    def put(block, records):
        start = block * ISO_BLOCK
        volume[start:start+ISO_BLOCK] = records.ljust(ISO_BLOCK, b'\0')

    name = b'SPLIT.TXT;1'
    first = iso_record(29, len(SPLIT_SECTIONS[0]), name, continued=True)
    second = iso_record(33, len(SPLIT_SECTIONS[1]), b'ALIEN.TXT;1' if broken else name, continued=True)
    third = iso_record(37, len(SPLIT_SECTIONS[2]), name)
    put(20, iso_record(20, 2*ISO_BLOCK, b'\0', True) +
        iso_record(20, 2*ISO_BLOCK, b'\1', True) +
        iso_record(22, ISO_BLOCK, b'DOCS', True) + first)
    # Force the continuation to cross zero padding in the directory.
    put(21, second + third + iso_record(37, 4, b'NEXT.TXT;1'))
    put(22, iso_record(22, ISO_BLOCK, b'\0', True) +
        iso_record(20, 2*ISO_BLOCK, b'\1', True) + first + second + third)
    for block, section in zip((29, 33, 37), SPLIT_SECTIONS):
        put(block, section)
    return volume


WEAVE_DATA = b'A' * 4096 + b'B' * 907
MIXED_DATA = WEAVE_DATA + b'C' * 701 + b'D' * 2048 + b'E' * 559


def make_weave_iso(broken=False):
    blocks = 64
    image = make_iso(True)
    image.extend(bytes(blocks * ISO_BLOCK - len(image)))
    for descriptor in (16, 17):
        start = descriptor * ISO_BLOCK + 80
        image[start:start+8] = iso_number(blocks, 4)

    def put(block, payload):
        start = block * ISO_BLOCK
        image[start:start+ISO_BLOCK] = payload.ljust(ISO_BLOCK, b'~')

    # A two-block extended attribute unit at 32 is followed by a gap.
    # Two data units start at 35 and 38. The final section uses a different
    # layout to make a reader that reuses the first section's layout fail.
    for block in range(32, 50):
        put(block, b'!' * ISO_BLOCK)
    for block in (32, 33):
        put(block, b'X' * ISO_BLOCK)
    for block, payload in ((35, WEAVE_DATA[:2048]), (36, WEAVE_DATA[2048:4096]),
                           (38, WEAVE_DATA[4096:]), (42, b'C' * 701),
                           (45, b'D' * 2048), (48, b'E' * 559)):
        put(block, payload)

    for root, directory, encoding in ((20, 22, 'ascii'), (24, 26, 'utf-16-be')):
        mixed = 'MIXED.TXT;1'.encode(encoding)
        single = 'WEAVE.TXT;1'.encode(encoding)
        records = (iso_record(32, len(WEAVE_DATA), mixed, continued=True, unit=2, gap=1, xar=2) +
                   iso_record(42, 701, mixed, continued=True) +
                   iso_record(45, 2607, mixed, unit=1, gap=2) +
                   iso_record(61 if broken else 32, len(WEAVE_DATA), single, unit=2, gap=1,
                              xar=0 if broken else 2))
        image[(root+1)*ISO_BLOCK:(root+2)*ISO_BLOCK] = records.ljust(ISO_BLOCK, b'\0')
        entries = (iso_record(directory, ISO_BLOCK, b'\0', True) +
                   iso_record(root, ISO_BLOCK*2, b'\1', True) + records)
        image[directory*ISO_BLOCK:(directory+1)*ISO_BLOCK] = entries.ljust(ISO_BLOCK, b'\0')
    return image


def prepare_iso(disk):
    manifest = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as directory:
        root = Path(directory)
        plain = make_iso()
        broken = bytearray(plain)
        broken[16*ISO_BLOCK+162:16*ISO_BLOCK+166] = bytes(4)
        for name, image in (('PLAIN.ISO', plain), ('UNICODE.ISO', make_iso(True)),
                            ('BROKEN.ISO', broken), ('SPLIT.ISO', make_split_iso()),
                            ('BADCHAIN.ISO', make_split_iso(broken=True)),
                            ('WEAVE.ISO', make_weave_iso()), ('BADWEAVE.ISO', make_weave_iso(broken=True))):
            path = root / name
            path.write_bytes(image)
            manifest['/'+name] = path
        size = outer_size_mib(*root.glob('*.ISO'))
        disk.write_bytes(builder['build_image'](size, manifest)[0])


def check_iso(art, disk):
    ui = ImageDesktop(art)
    text, keys, type_line = ui.text, ui.keys, ui.type_line

    def attach(name, *extra_keys):
        keys('f2')
        type_line('/'+name+'.iso')
        keys(*extra_keys, 'ret')

    def wait_for_copy(path, expected=OPTICAL_PAYLOAD):
        def contents_match(_):
            volume = Fat32(disk.read_bytes(), long_names=True)
            try:
                return volume.read(path) == expected
            except Fat32Error:
                return False
        ui.wait('FAT32 copy matches the optical data', contents_match)

    ui.click(32,754)
    ui.click(100,699)
    type_line('virtdisk -a /plain.iso -s 2048 -t raw -f rw')
    keys('ret')
    ui.move(990,700)
    text('ISO always mounts read-only',410,389,'RO','acbccd','365672')
    keys('ret')
    ui.browse(1)
    text('ISO directory',396,385,'DOCS',bg='304b65')
    text('ISO version suffix is stripped',396,405,'NOTICE.TXT')
    keys('down','f3')
    text('ISO file opens in Files',332,352,'/vd0/1/NOTICE.TXT','ade8f4')
    text('ISO data preview',732,380,OPTICAL_PAYLOAD[:16].decode('ascii'))
    keys('end')
    last = (len(OPTICAL_PAYLOAD)-1)//160*160
    expected = ''.join(chr(b) if 32 <= b <= 126 else '.' for b in OPTICAL_PAYLOAD[last:last+16])
    text('ISO seek and read near EOF',732,380,expected)
    keys('backspace','down','f5')
    type_line('/copy.txt')
    keys('ret')
    wait_for_copy('/COPY.TXT')
    keys('f4')
    type_line('blocked.txt')
    keys('ret')
    type_line('no')
    keys('ret')
    text('Writes stay blocked',332,607,'Operation failed.','ade8f4')
    keys('esc','delete','ret')
    text('First image detached',344,636,'Image detached.','ade8f4')

    attach('broken')
    text('Reject mismatched directory extent',344,636,'Could not mount the image.','ade8f4')
    keys('esc')
    attach('unicode')
    text('Joliet image mounted',344,636,'Image attached.','ade8f4')
    keys('ret')
    ui.browse(1)
    text('Joliet preferred over primary tree',396,405,'JOLIET.TXT')
    keys('f5')
    type_line('/tree')
    keys('ret')
    wait_for_copy('/TREE/'+UNICODE_NAME)
    keys('ret')
    text('Subdirectory resolves in Joliet',332,352,'/vd0/1/DOCS','ade8f4')
    keys('f3')
    text('Read Unicode path from the Joliet directory',732,380,OPTICAL_PAYLOAD[:16].decode('ascii'))
    keys('esc','delete','ret')
    text('Joliet image detached',344,636,'Image detached.','ade8f4')

    attach('split')
    text('Multi-section image mounted',344,636,'Image attached.','ade8f4')
    keys('ret')
    ui.browse(1)
    text('A multi-section file is listed once',396,405,'SPLIT.TXT')
    text('Next file follows all three sections',396,425,'NEXT.TXT')
    keys('down','f3',*(['right'] * 12))
    text('Preview before the boundary',732,464,'A'*16)
    text('Same read omits section padding',732,485,'AAA'+'B'*13)
    keys('end')
    text('Seek into the final section',732,380,'C'*16)
    keys('backspace','f5')
    type_line('/split.txt')
    keys('ret')
    wait_for_copy('/SPLIT.TXT', SPLIT_DATA)
    keys('f5')
    type_line('/spltree')
    keys('ret')
    wait_for_copy('/SPLTREE/SPLIT.TXT', SPLIT_DATA)
    keys('esc','delete','ret')
    text('Multi-section image detached',344,636,'Image detached.','ade8f4')

    attach('weave')
    text('Interleaved image mounted',344,636,'Image attached.','ade8f4')
    keys('ret')
    ui.browse(1)
    text('Mixed file is listed once',396,405,'MIXED.TXT')
    text('Single interleaved section is listed',396,425,'WEAVE.TXT')
    keys('down','f3')
    text('Extended attribute unit and its gap are skipped',732,380,'A'*16)
    keys('end')
    text('Seek past the gap in the final section',732,380,'E'*16)
    keys('backspace','f5')
    type_line('/mixed.txt')
    keys('ret')
    wait_for_copy('/MIXED.TXT', MIXED_DATA)
    keys('f5')
    type_line('/weavetree')
    keys('ret')
    wait_for_copy('/WEAVETREE/MIXED.TXT', MIXED_DATA)
    wait_for_copy('/WEAVETREE/WEAVE.TXT', WEAVE_DATA)
    keys('esc','delete','ret')
    text('Interleaved image detached',344,636,'Image detached.','ade8f4')

    attach('badweave')
    text('Image with out-of-volume interleave mounted',344,636,'Image attached.','ade8f4')
    keys('ret')
    ui.browse(1)
    text('Interleave outside declared volume is rejected',332,607,'Could not read this path.','ade8f4')
    keys('esc','delete','ret')
    text('Image with invalid interleave detached',344,636,'Image detached.','ade8f4')

    attach('badchain')
    text('Malformed directory image mounted',344,636,'Image attached.','ade8f4')
    keys('ret')
    ui.browse(1)
    text('Mismatched section identifier is rejected',332,607,'Could not read this path.','ade8f4')
    keys('esc','delete','ret')
    text('Malformed directory image detached',344,636,'Image detached.','ade8f4')

    volume = Fat32(disk.read_bytes())
    assert volume.read('/PLAIN.ISO') == make_iso()
    assert volume.read('/UNICODE.ISO') == make_iso(True)

    keys('esc')
    ui.click(32,754)
    ui.click(100,699)
    type_line('files /')
    keys('ret')
    text('Open Files at the host volume',332,352,'/','ade8f4')
    index = [entry.name for entry in volume.root()].index('UNICODE.ISO')
    keys(*(['right'] * (index//11)), *(['down'] * (index%11)), 'ret')
    text('Files hands the ISO to Disk images',344,536,'Absolute path to a RAW or ISO image','ade8f4')
    keys('ret')
    text('Files association mounts the chosen ISO',344,636,'Image attached.','ade8f4')
    print('PASS: ISO 9660/Joliet, interleaved and multi-section seek/copy, invalid chains, Unicode folders and read-only access')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('path',type=Path)
    parser.add_argument('disk',type=Path,nargs='?')
    parser.add_argument('--prepare',action='store_true')
    parser.add_argument('--iso',action='store_true')
    args=parser.parse_args()
    if args.prepare:
        (prepare_iso if args.iso else prepare)(args.path)
    else:
        (check_iso if args.iso else check)(args.path,args.disk)
