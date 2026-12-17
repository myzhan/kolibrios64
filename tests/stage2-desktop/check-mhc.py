#!/usr/bin/env python3
"""Compare MHC archives and native window actions with a separate order-2 LZP encoder."""
import argparse
from pathlib import Path
import random
import runpy
import subprocess
import tempfile
from types import SimpleNamespace

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
desktop = runpy.run_path(str(HERE / 'demo-session.py'))
ROOT = desktop['ROOT']
launcher = desktop['runtime']['runner']
FONT = (ROOT / 'kernel/desktop/assets/classic-font.raw').read_bytes()
Fat32 = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))['Fat32']


def encode(data):
    # Tags are placed as soon as the previous tag fills. Matches use
    # the most recent position with this two-byte context, or offset 0.
    size = len(data)
    pad = bytes.fromhex('3fa0d9f7')
    data += bytes(pad[i % 4] for i in range(size, size + 16))
    out = bytearray(b'\0' + size.to_bytes(4, 'little') + data[:3] + b'\0')
    table = {}
    tag, bit = 8, 0

    def bits(code):
        nonlocal tag, bit
        for char in code:
            out[tag] |= int(char) << bit
            bit += 1
            if bit == 8:
                bit, tag = 0, len(out)
                out.append(0)

    def predict(pos):
        key = data[pos-2:pos]
        old = table.get(key, 0)
        table[key] = pos
        return old

    pos = 3
    while pos < size:
        ref = predict(pos)
        if data[pos] == data[ref]:
            bits('11')
        else:
            pos += 1
            ref = predict(pos)
            if data[pos] != data[ref]:
                bits('0')
                out.extend(data[pos-1:pos+1])
                pos += 1
                continue
            bits('10')
            out.append(data[pos-1])
        n = 1
        while (n < 12 or pos + n < size) and data[pos+n] == data[ref+n]:
            n += 1
        if n == 1:
            bits('0')
        elif n <= 4:
            bits('1' + format(n-2, '02b'))
        elif n < 12:
            bits('111' + format(n-5, '03b'))
        else:
            bits('111111')
            blocks, rest = divmod(n-12, 255)
            out.extend(b'\xff' * blocks + bytes([rest]))
        pos += n
    return bytes(out)


def message(text):
    rows = [b''.join(bytes(3) if FONT[ord(c)*9+r] & (1 << i) else b'\xaa'*3
                     for c in text for i in range(6)) for r in range(9)]

    def match(rgb):
        for row, expected in enumerate(rows):
            start = ((210 + row) * 1024 + 116) * 3
            if rgb[start:start+len(expected)] != expected:
                return False
        return True

    return match


def check(work, bin_dir):
    run = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    source = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: source[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/MHC.BIN')}
    rng = random.Random(9)
    raw = rng.randbytes(35517) + b'KolibriOS\r\n'*4000 + bytes(range(256))*50
    raw += b'x' * (1000000-len(raw))
    packed = encode(raw)
    corpus = b''.join(bytes([i])*i + b'-xyz-' + bytes([i])*i for i in range(1, 180))
    samples = {'FILENAME.XYZ': raw, 'G.MHC': encode(corpus), 'S': b'\0\xff',
               'T.MHC': packed[:-1], 'E': b'', 'BAD.MHC': b'\1' + packed[1:],
               'BIG.MHC': b'\0' + (1000001).to_bytes(4, 'little') + bytes(4),
               'X.MHC': b'\0\x04\0\0\0abc\xff\0\xff', 'L': raw+b'!'}
    for name, data in samples.items():
        path = work / name
        path.write_bytes(data)
        manifest['/' + name] = path
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, writable_paths=('/FILENAME.XYZ',))[0])
    esp = launcher['make_esp'](str(work), str(bin_dir))
    opts = SimpleNamespace(qemu='qemu-system-x86_64', mem=192, cpu='qemu64,+popcnt',
                           disk=str(disk), desktop=True, display='none')
    argv = launcher['qemu_argv'](opts, str(work), esp)
    with (work / 'qemu.log').open('w') as log:
        vm = subprocess.Popen(argv, cwd=work, stdout=log, stderr=subprocess.STDOUT)
        try:
            ui = desktop['Desktop'](work)
            ui.wait('desktop', lambda _: 'K64-FOUNDATION-OK' in (work / 'serial.log').read_text())
            run(ui, 'mhc')
            ui.wait('MHC', lambda f: desktop['runtime']['caption_at'](f, 'MHC 0.09', 108, 104))

            def volume():
                return Fat32(disk.read_bytes(), long_names=True)

            def field(index, name):
                ui.click(319, 138 + index*18)
                for c in name:
                    ui.key('dot' if c == '.' else c.lower())
                ui.key('ret')

            def action(index, result):
                ui.click(158 + index%2*110, 176 + index//2*16)
                ui.wait(result, message(result))

            action(0, 'FILE SAVED')
            assert volume().read('/FILENAME.MHC') == packed
            action(2, 'CLICK AGAIN TO DELETE FILE')
            assert volume().read('/FILENAME.XYZ') == raw
            action(2, 'FILE DELETED')
            assert 'FILENAME.XYZ' not in {f.name for f in volume().readdir()}
            action(1, 'FILE SAVED')
            assert volume().read('/FILENAME.XYZ') == raw
            action(3, 'CLICK AGAIN TO DELETE FILE')
            action(3, 'FILE DELETED')
            assert 'FILENAME.MHC' not in {f.name for f in volume().readdir()}
            for name in ('T.MHC', 'X.MHC', 'BIG.MHC', 'BAD.MHC'):
                field(0, name)
                action(1, 'INVALID METHOD!' if name == 'BAD.MHC' else 'INVALID MHC DATA!')
                assert volume().read('/FILENAME.XYZ') == raw
            field(0, 'G.MHC')
            action(1, 'CLICK AGAIN TO REPLACE FILE')
            assert volume().read('/FILENAME.XYZ') == raw
            action(1, 'FILE SAVED')
            assert volume().read('/FILENAME.XYZ') == corpus
            for name in ('S', 'E'):
                field(0, name + '.MHC')
                field(1, name)
                action(0, 'FILE SAVED')
                assert volume().read('/'+name+'.MHC') == encode(samples[name])
            field(1, 'L')
            action(0, 'FILE TOO LARGE!')
            field(0, 'L')
            action(1, 'CHECK FILENAMES!')
            ui.key('esc')
        finally:
            if vm.poll() is None:
                vm.terminate()
                vm.wait(timeout=10)
    print('PASS MHC native compression, legacy input, bounded decoding, replacement and deletion')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-mhc-test-', dir='/tmp') as directory:
        check(Path(directory), args.bin_dir.resolve())
