#!/usr/bin/env python3
"""Exercise LibImg scaling via the guest header, static library and shared module."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE / 'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']


def bilinear_hash(sw, sh, w, h):
    """Use the two reciprocal multiplies in the original scale.asm."""
    def interp(a, b, frac, span):
        return ((a * (span - frac) + b * frac) * (0xffffffff // span)) >> 32

    def sample(x, y, c):
        return (((y * sw + x) * 4 + c) * 37 + 5) & 255

    checksum = 0
    for y in range(h):
        top, fy = divmod(y * (sh - 1), h)
        bottom = min(top + 1, sh - 1)
        for x in range(w):
            left, fx = divmod(x * (sw - 1), w)
            right = min(left + 1, sw - 1)
            for c in range(4):
                a = interp(sample(left, top, c), sample(right, top, c), fx, w)
                b = interp(sample(left, bottom, c), sample(right, bottom, c), fx, w)
                checksum = (checksum * 33 + interp(a, b, fy, h)) & 0xffffffff
    return checksum


def clients():
    """Execute the original KTCC logo, Weather and QR Tool calls if present."""
    reference = suite['REFERENCE'].resolve()
    programs = reference.parents[1]
    code = ['#include <clayer/libimg.h>', 'int main(void) {']
    calls = []
    for path, name, result, sw, sh, w, h in (
            (reference/'libc.obj/samples/clayer/libimg.c', 'image', 'image', 256, 256, 128, 128),
            (programs/'other/Weather/weather.c', 'image', 'image2', 50, 50, 64, 64),
            (programs/'media/qr_tool/qr_tool.c', 'img1', 'img1', 37, 37, 256, 256)):
        if not path.is_file():
            continue
        text = path.read_bytes()
        lines = [line.split(b';')[0] + b';' for line in text.splitlines() if b'= img_scale(' in line]
        assert len(lines) == 1, path
        defines = [line for line in text.splitlines() if line.startswith(
            (b'#define IMG_W ', b'#define IMG_H ', b'#define NEW_IMG_', b'#define IMG1_DISPLAY_'))]
        code.extend(line.decode('ascii') for line in defines)
        calls.append((name, result, sw, sh, w, h, lines[0].decode('ascii')))
    count = len(calls)
    for sw, sh, w, h in ((1, 7, 8, 3), (7, 1, 3, 8), (2, 2, 1, 1), (19, 13, 7, 22)):
        calls.append(('image', 'image', sw, sh, w, h,
                      f'image = img_scale(image, 0, 0, {sw}, {sh}, NULL, LIBIMG_SCALE_STRETCH, '
                      f'LIBIMG_INTER_BILINEAR, {w}, {h});'))
    for i, (name, result, sw, sh, w, h, call) in enumerate(calls):
        code.append(f'''
    {{
        Image *src = img_create({sw}, {sh}, IMAGE_BPP32);
        if (!src) return 1;
        Image *{name} = src;
        unsigned char *bytes = (unsigned char *)src->Data;
        for (unsigned i = 0; i < {sw*sh*4}; i++) bytes[i] = i*37 + 5;
        {call}
        if (!{result} || {result}->Width != {w} || {result}->Height != {h}) return {10+i};
        unsigned sum = 0;
        bytes = (unsigned char *){result}->Data;
        for (unsigned i = 0; i < {w*h*4}; i++) sum = sum*33 + bytes[i];
        if (sum != {bilinear_hash(sw, sh, w, h)}u) return {20+i};
        img_destroy({result});
        img_destroy(src);
    }}''')
    code.append('    puts("PASS img_scale clients"); return 0; }')
    return '\n'.join(code), count


def check(work, bin_dir, require_upstream=False):
    files = suite['fixture_manifest'](suite['builder'], ROOT / 'user/desktop-manifest.json')
    extra = {p: files[p] for p in (SDK + 'LIB/LIBIMG.A', SDK + 'LIB/LIBIMG.DEF', '/LIB/LIBIMG.K64')}
    extra['/S.C'] = HERE / 'ktcc-img-scale.c'
    data, count = clients()
    if require_upstream and count != 3:
        raise ValueError(f"found {count} of 3 original LibImg callers")
    extra['/C.C'] = work/'clients.c'
    extra['/C.C'].write_text(data)
    commands = []
    for name, options in [('i', ''), ('a', '-DK64_LIBIMG_EXTERNAL -limg'),
                          ('d', '-DK64_LIBIMG_EXTERNAL -DSHARED -llibimg')]:
        for source in ('s', 'c'):
            commands.extend([f'-Werror -o /{name}.bin /{source}.c {options}'.rstrip(), f'!/{name}.bin'])
    results = suite['run_batch'](work, bin_dir, extra, commands)
    for cmd, (status, output) in zip(commands, results):
        if status or (cmd.startswith('!') and b'PASS img_scale' not in output):
            raise AssertionError((cmd, status, output[:512]))
    print('PASS KTCC LibImg inline/static/shared sizes, crop, tile, integer, fits, signatures and animation')
    print('PASS bilinear pixel checks including', count, 'original KolibriOS C clients')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--require-upstream', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='ktcc-img-scale-') as folder:
        check(Path(folder), args.bin_dir.resolve(), args.require_upstream)
