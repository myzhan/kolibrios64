#!/usr/bin/env python3
"""Compare the original KTCC logo canvas and exercise the shared LibImg module in QEMU."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile
import zlib

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
png = runpy.run_path(str(ROOT / 'tools/gen-wallpaper.py'))
samples = '/KOLIBRIOS/DEVELOP/TCC/SAMPLES/CLAYER/'
module = '/LIB/LIBIMG.K64'


def check_imports(image):
    expected = {b'img_create', b'img_count', b'img_scale', b'img_flip', b'img_rotate',
                b'img_convert', b'img_to_rgb2', b'img_destroy'}
    magic, header, _, flags, deps, count, end, reserved = struct.unpack_from('<8sIIQIIII', image)
    assert (magic, header, flags, deps, count, reserved) == (b'K64APP01', 40, 3, 1, len(expected), 0)
    records = header + 4
    strings = records + 12 * count
    assert strings < end <= 4096

    def string(offset):
        assert strings <= offset < end
        return image[offset:image.index(b'\0', offset, end)]

    assert string(struct.unpack_from('<I', image, header)[0]).upper() == module.encode()
    imports = set()
    for index in range(count):
        patch, dependency, name = struct.unpack_from('<III', image, records + 12 * index)
        assert dependency == 0 and patch % 8 == 0 and end <= patch <= len(image) - 8
        assert image[patch:patch + 8] == bytes(8)
        imports.add(string(name))
    assert imports == expected, imports


def rgba(data):
    chunks = list(png['png_chunks'](data))
    assert chunks[0] == (b'IHDR', struct.pack('>IIBBBBB', 256, 256, 8, 6, 0, 0, 0))
    raw = zlib.decompress(b''.join(payload for key, payload in chunks if key == b'IDAT'))
    assert len(raw) == 1025 * 256
    prev = bytes(1024)
    rows = []
    for offset in range(0, len(raw), 1025):
        mode = raw[offset]
        row = bytearray(raw[offset + 1:offset + 1025])
        for i, value in enumerate(row):
            left = row[i - 4] if i >= 4 else 0
            above = prev[i]
            diagonal = prev[i - 4] if i >= 4 else 0
            delta = (0, left, above, (left + above) // 2, png['paeth'](left, above, diagonal))[mode]
            row[i] = (value + delta) & 255
        prev = row
        rows.append(list(struct.iter_unpack('4B', row)))
    return rows


def reference(rows, background):
    # Original blend_mmx.asm with the theme's zero high byte. The combined
    # opacity is a+1 except for 255. The MMX color weights sum to 256.
    def blend(pixel):
        a = pixel[3]
        weight = 255 if a == 255 else a * 256 // (a + 1)
        return bytes(b + (c - b) * weight // 256 for c, b in zip(pixel, background))

    # scale.asm uses the high word of n * floor(0xffffffff / 128).
    # In the channel range 0..255 this equals max(0, (n-1) // 128).
    def interpolate(a, b, rem):
        return tuple(max(0, (p * (128 - rem) + q * rem - 1) // 128) for p, q in zip(a, b))

    canvas = bytearray()
    for y, row in enumerate(rows):
        for pixel in row:
            canvas.extend(blend(pixel))
        if y >= 128:
            canvas.extend(background * 128)
            continue
        j, t = divmod(255 * y, 128)
        for x in range(128):
            i, s = divmod(255 * x, 128)
            p = interpolate(rows[j][i], rows[j][i + 1], s)
            q = interpolate(rows[j + 1][i], rows[j + 1][i + 1], s)
            canvas.extend(blend(interpolate(p, q, t)))
    return bytes(canvas)


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN',
             '/LIB/CNV_PNG.K64', samples + 'LOGO.PNG', module,
             '/KOLIBRIOS/DEVELOP/TCC/LIB/LIBIMG.DEF', '/KOLIBRIOS/DEVELOP/TCC/LIB/LIBIMG.A')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or p in paths}
    manifest['/I.C'] = files[samples + 'LIBIMG.C']
    manifest['/P.C'] = HERE / 'ktcc-libimg.c'
    manifest['/D.C'] = HERE / 'ktcc-libimg-shared.c'
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    volume = setup['FAT'](disk.read_bytes(), long_names=True)
    rows = rgba(volume.read(samples + 'LOGO.PNG'))
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)
        for name, options in (('i', ''), ('p', ''), ('d', ' -llibimg')):
            run(f'tcc -Werror -o /{name}.bin /{name}.c' + options)
            line(f'TCC: /{name}.bin')
            line('[Program exited] Status 0')
            ui.key('esc')
        run('term --exec /p.bin')
        line('Libimg checks OK')
        line('[Program exited] Status 0')
        ui.key('esc')
        print('PASS Libimg invalid input, BGR conversion, cropped scaling and bounds')

        volume = setup['FAT'](disk.read_bytes(), long_names=True)
        check_imports(volume.read('/D.BIN'))
        run('term --exec /d.bin')
        line('Shared LibImg OK')
        line('[Program exited] Status 0')
        ui.key('esc')
        print('PASS KTCC -llibimg named imports, crop, flip, rotation, conversion and layer traversal')

        def visible(frame):
            return setup['RUNTIME']['caption_at'](frame, 'Libimg', 18, 44)

        def canvas(frame):
            if not visible(frame):
                return None
            start = (74 * 1024 + 20) * 3
            return b''.join(frame[p:p + 384 * 3] for p in range(start, start + 256 * 3072, 3072))

        run('/i.bin')
        # The caption can become visible before the first client draw.
        def painted(frame):
            area = canvas(frame)
            if area and len(set(area)) > 32:
                return frame

        frame = ui.wait('Libimg window with logo', painted)
        at = (68 * 1024 + 14) * 3
        expected = reference(rows, frame[at:at + 3])
        ui.wait('full 384x256 logo canvas and bilinear preview', lambda f: canvas(f) == expected)
        ui.key('a')
        ui.click(432, 50)
        ui.wait('Libimg closed', lambda f: not visible(f))
        print('PASS KTCC Libimg RGB comparison of all 384x256 pixels and close button')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktimg.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
