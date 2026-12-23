#!/usr/bin/env python3
"""WAVE PLAYER streaming, picker, transport, IRMan and recorded PCM."""
import argparse
import math
from pathlib import Path
import runpy
import socket
import struct
import subprocess
import tempfile
import time
from types import SimpleNamespace

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
audio = runpy.run_path(str(HERE / 'check-ac97snd.py'))
desktop = audio['volume']['desktop']
runner = desktop['runtime']['runner']
root = desktop['ROOT']
font = (root / 'kernel/desktop/assets/classic-font.raw').read_bytes()


def wave(channels, bits, rate, samples):
    stride = channels * bits // 8
    fmt = struct.pack('<HHIIHH', 1, channels, rate, rate*stride, stride, bits)
    def chunk(name, data):
        return name + struct.pack('<I', len(data)) + data + bytes(len(data) % 2)
    riff = b'WAVE' + chunk(b'JUNK', b'odd') + chunk(b'fmt ', fmt) + chunk(b'data', samples)
    return chunk(b'RIFF', riff)


def fixture(work):
    builder = runpy.run_path(str(root / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, root / 'user/desktop-manifest.json')
    manifest = {path: files[path] for path in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/SB.BIN', '/PROGRAMS/FILES.BIN')}
    mono = bytes(128+round(100*math.sin(2*math.pi*i/20)) for i in range(3200))
    stereo = b''.join(struct.pack('<hh', 16000 if i<30 else -16000, 8000 if i<30 else -8000)
                      for i in range(60))*9600
    for name, data in [('A.WAV', wave(1, 8, 8000, mono)), ('LONG.WAV', wave(2, 16, 48000, stereo)),
                       ('BAD.BIN', wave(2, 16, 48000, b'short')), ('BROKEN.BIN', wave(1, 8, 8000, mono)[:-1])]:
        f = work / name
        f.write_bytes(data)
        manifest['/'+name] = str(f)
    disk = work / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    return disk


def label(value, x=25, y=11, bg=bytes(3)):
    def observe(rgb):
        for i, ch in enumerate(value.encode()):
            for j in range(9):
                start = 3*((124+y+j)*1024+100+x+6*i)
                row = font[ch*9+j]
                for k in range(6):
                    expected = b'\xff'*3 if row & (1 << k) else bg
                    if rgb[start+3*k:start+3*k+3] != expected:
                        return False
        return True
    return observe


def controls(ui, peer):
    def click(x, y):
        ui.click(x+100, y+124)
        ui.move(540, 360)

    def active(rgb):
        return label('Playing')(rgb) and label('48000', 25, 21)(rgb)

    def progress(rgb):
        return sum(c == (128, 17, 170) for c in desktop['pixels'](rgb, [(125+i, 161) for i in range(215)]))

    def remote(code):
        peer.sendall(bytes([140, 0, 0, code]))

    audio['run_command'](ui, 'sb /long.wav')
    ui.wait('stereo autoplay', active)
    ui.wait('waveform', lambda rgb: sum(c == (34, 85, 170) for c in desktop['pixels'](
        rgb, [(361+i, 142+j) for i in range(41) for j in range(32)])) == 41)
    click(143, 64)
    ui.wait('2000 sectors forward', lambda f: progress(f) > 90)
    click(120, 64)
    ui.wait('2000 sectors backward', lambda f: progress(f) < 80)
    click(182, 41)
    ui.wait('seek progress', lambda f: 150 < progress(f) < 200)
    click(55, 64)
    ui.wait('stop', label('Stopped'))
    click(298, 56)
    ui.wait('volume', lambda f: desktop['pixels'](f, [(397, 178)]) == ((150, 223, 154),))
    # OVMF may have used COM2 for its console before boot.
    peer.setblocking(False)
    try:
        while peer.recv(65536):
            pass
    except BlockingIOError:
        pass
    click(281, 79)
    peer.settimeout(6)
    assert peer.recv(1) == b'I' and peer.recv(1) == b'R'
    remote(215)
    ui.wait('IRMan play', active)
    remote(127)
    ui.wait('IRMan forward', lambda f: progress(f) > 60)
    remote(191)
    ui.wait('IRMan back', lambda f: progress(f) < 60)
    remote(215)
    ui.wait('IRMan stop', label('Stopped'))
    for name in ('bad', 'broken'):
        ui.key('ret')
        for key in ('slash', *name, 'dot', 'b', 'i', 'n', 'ret'):
            ui.key(key)
        ui.wait('reject invalid WAVE', label('Invalid PCM WAVE'))
    click(189, 64)
    ui.wait('repeat', label('REPEAT:ON', 169, 61, bytes.fromhex('5577aa')))
    click(29, 95)
    time.sleep(.5)
    ui.key('end')
    ui.key('ret')
    ui.wait('picker stereo', active)
    ui.key('ret')
    for key in ('slash', 'a', 'dot', 'w', 'a', 'v', 'ret'):
        ui.key(key)
    ui.wait('8-bit mono', label('8000', 25, 21))
    time.sleep(1.4)
    ui.wait('still looping', label('Playing'))
    ui.key('r')
    ui.wait('drain', label('Finished'))
    ui.key('pgup')
    ui.wait('previous file', active)
    ui.key('esc')
    ui.wait('exit', lambda f: not active(f))


def verify(recording):
    rate, pcm = audio['recorded_samples'](recording)
    assert rate == 48000
    size = rate // 20
    mono = stereo = 0
    for i in range(0, len(pcm)-2*size, 2*size):
        left, right = pcm[i:i+2*size:2], pcm[i+1:i+2*size:2]
        if max(left)-min(left) < 900:
            continue
        crossings = sum(a <= 0 < b for a, b in zip(left, left[1:]))
        if abs(crossings-20) <= 1 and left == right:
            mono += 1
        if abs(crossings-40) <= 1 and max(abs(l-2*r) for l, r in zip(left, right)) < 5:
            stereo += 1
    assert mono >= 10 and stereo >= 5, (mono, stereo)
    print('PASS WAVE PLAYER, IRMan, controls, picker, resampled mono and stereo blocks', mono, stereo)


def check(work, bin_dir):
    disk = fixture(work)
    esp = runner['make_esp'](str(work), str(bin_dir))
    recording = work / 'audio.wav'
    opts = SimpleNamespace(qemu='qemu-system-x86_64', mem=128, cpu='qemu64,+popcnt',
                           disk=str(disk), desktop=True, display='none',
                           pcm_audio=f'wav,path={recording},out.frequency=48000')
    argv = runner['qemu_argv'](opts, str(work), esp)
    with socket.socket() as listener:
        listener.bind(('127.0.0.1', 0))
        listener.listen(1)
        listener.settimeout(8)
        argv += ['-serial', f'tcp:127.0.0.1:{listener.getsockname()[1]}']
        with subprocess.Popen(argv, cwd=work) as proc:
            try:
                with listener.accept()[0] as peer:
                    ui = desktop['Desktop'](work)
                    ui.wait('boot', lambda _: 'K64-FOUNDATION-OK' in (work/'serial.log').read_text())
                    controls(ui, peer)
            finally:
                proc.terminate()
                proc.wait(timeout=10)
    verify(recording)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=root / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-wave.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
