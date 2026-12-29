#!/usr/bin/env python3
"""Check the stock Volume entry, actual PCM gain, and saved mute state."""

import argparse
import array
from contextlib import contextmanager
import io
import math
import os
from pathlib import Path
import runpy
import struct
import subprocess
import sys
import time
from types import SimpleNamespace
import wave

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
desktop = runpy.run_path(str(HERE / 'demo-session.py'))
runner = desktop['runtime']['runner']
root = desktop['ROOT']
rate = 48000


def fixtures(art):
    build = runpy.run_path(str(root / 'tools/build-fat32-image.py'))
    files = fixture_manifest(build, root / 'user/desktop-manifest.json')
    ini = art / 'games.ini'
    entries = ['[Config]', 'title=PCM gain', 'default_icon=35', '[Samples]']
    for hz in (440, 660, 880):
        raw = art / f'{hz}.raw'
        raw.write_bytes(b''.join(struct.pack('<h', round(12000 * math.sin(2 * math.pi * hz * i / rate)))
                                 for i in range(rate // 2)))
        files[f'/{raw.name}'] = str(raw)
        entries.append(f'{hz} Hz=/PROGRAMS/PLAYNOTE.BIN|/{raw.name},35')
    ini.write_text('\n'.join(entries) + '\n')
    files['/SETTINGS/GAMES.INI'] = str(ini)
    hotkeys = art / 'mykey.dat'
    # An exact right-Ctrl + left-Alt + Left binding takes precedence over
    # the stock volume key. The left-Ctrl chord is still available.
    binding = struct.pack('<II128s128s', (24 << 19) | 0x14b, 0,
                          b'/PROGRAMS/TINYPAD.BIN', b'/README.TXT')
    hotkeys.write_bytes(struct.pack('<4sI', b'KHK3', 15) + binding + bytes(14 * 264 + 15 * 96))
    files['/MYKEY.DAT'] = str(hotkeys)
    disk = art / 'disk.img'
    disk.write_bytes(build['build_image'](manifest=files)[0])
    return disk


def wait_for_boot(proc, serial, timeout=45):
    # A serial marker needs no HMP screendump. In particular, OVMF may
    # still be switching display modes while the monitor is responsive.
    deadline = time.monotonic() + timeout
    while time.monotonic() < deadline:
        if proc.poll() is not None:
            raise RuntimeError(f'QEMU exited during boot ({proc.returncode})')
        if serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes():
            return
        time.sleep(.1)
    raise TimeoutError(f'no K64-FOUNDATION-OK in {serial} within {timeout}s')


def failure_logs(art):
    # Several callers run in a TemporaryDirectory. Save evidence before
    # it disappears, even when no screenshot could be obtained.
    failure_dir = os.environ.get('K64_TEST_FAILURE_DIR')
    for name in ('serial.log', 'qemu.log'):
        try:
            with (art/name).open('rb') as stream:
                stream.seek(max(0, os.fstat(stream.fileno()).st_size - 65536))
                tail = stream.read(65536)
            print(f'{name} tail', tail[-4096:].decode(errors='replace'), file=sys.stderr)
            if failure_dir:
                dest = Path(failure_dir) / art.name
                dest.mkdir(parents=True, exist_ok=True)
                (dest/name).write_bytes(tail)
        except OSError as error:
            print(f'Cannot preserve {name}', error, file=sys.stderr)


def stop_qemu(proc):
    if proc.poll() is not None:
        return
    proc.terminate()
    try:
        proc.wait(timeout=10)
    except subprocess.TimeoutExpired:
        proc.kill()
        proc.wait(timeout=5)
        raise


@contextmanager
def machine(art, bin_dir, disk, wav=None, pcm_device=None, *, pcm_timer_us=None, media=False):
    art.mkdir(parents=True, exist_ok=True)
    esp = runner['make_esp'](str(art), str(bin_dir))
    options = SimpleNamespace(qemu='qemu-system-x86_64', mem=128, cpu='qemu64,+popcnt',
                              disk=str(disk), desktop=True, display='none', hold_power=True,
                              pcm_device=pcm_device, pcm_audio=f'wav,path={wav},out.frequency={rate}' if wav else None)
    if wav and pcm_timer_us:
        options.pcm_audio += f',timer-period={pcm_timer_us}'
    command = runner['qemu_argv'](options, str(art), esp)
    if media:
        import media_hid
        media_hid.configure(command, art)
    serial = art / 'serial.log'
    serial.unlink(missing_ok=True)
    with (art / 'qemu.log').open('w') as log:
        proc = subprocess.Popen(command, cwd=art, stdout=log, stderr=subprocess.STDOUT)
        completed = False
        try:
            wait_for_boot(proc, serial)
            if media:
                media_hid.ready(art)
            yield desktop['Desktop'](art)
            completed = True
        finally:
            try:
                stop_qemu(proc)
            except (OSError, subprocess.TimeoutExpired) as error:
                if completed:
                    failure_logs(art)
                    raise
                # Keep the original boot or test failure as the cause.
                print('QEMU cleanup failed', error, file=sys.stderr)
            if not completed:
                failure_logs(art)


def show_volume(ui):
    ui.click(32, 754)
    ui.click(100, 623)
    ui.wait('System Panel', lambda rgb: desktop['pixels'](rgb, [(210, 260)]) == ((240, 240, 240),))
    ui.click(378, 389)
    ui.move(730, 510)


def check_volume(ui, level, muted=False):
    icons = (root / 'user/volume/icon.bgrx').read_bytes()
    index = 5 if muted else 1 + (level > 0) + (level >= 5) + (level >= 9)
    width, height = 30, 45
    expected = [tuple(icons[offset:offset + 3][::-1])
                for offset in range(index * width * height * 4, (index + 1) * width * height * 4, 4)]
    icon = [(513 + x, 368 + y) for y in range(height) for x in range(width)]
    bars = [(464 + index * 10, 435) for index in range(10)]
    fills = ((229, 229, 229),) * level + ((115, 115, 115),) * (10 - level)
    ui.wait(f'volume {level}, muted={muted}',
            lambda rgb: desktop['pixels'](rgb, bars) == fills
            and desktop['pixels'](rgb, icon) == tuple(expected))


def play(ui, index):
    ui.click(32, 754)
    ui.click(100, 596)
    ui.wait('sample launcher', lambda rgb: desktop['pixels'](rgb, [(145, 285)]) == ((240, 240, 240),))
    ui.key('home')
    for _ in range(index):
        ui.key('right')
    ui.key('ret')
    time.sleep(1)
    ui.key('esc')


def capture_gain(wav):
    raw = bytearray(wav.read_bytes())
    if raw[:8] == b'RIFF\0\0\0\0' and raw[36:44] == b'data\0\0\0\0':
        struct.pack_into('<I', raw, 4, len(raw) - 8)
        struct.pack_into('<I', raw, 40, len(raw) - 44)
    with wave.open(io.BytesIO(raw), 'rb') as stream:
        assert stream.getframerate() == rate and stream.getsampwidth() == 2
        samples = array.array('h', stream.readframes(stream.getnframes()))[::stream.getnchannels()]

    def amplitude(hz):
        size = rate // 10
        sin = [math.sin(2 * math.pi * hz * i / rate) for i in range(size)]
        cos = [math.cos(2 * math.pi * hz * i / rate) for i in range(size)]
        return max(math.hypot(sum(a*b for a, b in zip(block, sin)), sum(a*b for a, b in zip(block, cos)))
                   for pos in range(0, len(samples) - size, size // 2)
                   for block in (samples[pos:pos + size],)) * 2 / size

    middle, maximum, muted = (amplitude(hz) for hz in (440, 660, 880))
    assert maximum > 7000 and .058 < middle / maximum < .069, (middle, maximum)
    # Window edges may leak a few units from the other two frequencies.
    assert muted < 80, muted
    print('PASS: AC97 captures the original level-5 gain, unity gain and silence when muted')


def check(art, bin_dir):
    art.mkdir(parents=True, exist_ok=True)
    disk = fixtures(art)
    wav = art / 'gain.wav'
    with machine(art / 'settings', bin_dir, disk, wav) as ui:
        show_volume(ui)
        check_volume(ui, 5)
        ui.key('esc')
        ui.key('esc')
        play(ui, 0)

        show_volume(ui)
        ui.key('left')
        check_volume(ui, 4)
        for _ in range(6):
            ui.key('right')
        check_volume(ui, 10)
        ui.key('esc')
        ui.key('esc')
        play(ui, 1)

        show_volume(ui)
        ui.click(507, 380)
        ui.move(730, 515)
        check_volume(ui, 10, muted=True)
        ui.key('esc')
        ui.key('esc')
        play(ui, 2)
    capture_gain(wav)

    model = runpy.run_path(str(root / 'tests/stage2-fs/fat32_model.py'))['Fat32']
    assert model(disk.read_bytes()).read('/SETTINGS/VOLUME.DAT') == struct.pack('<II', 10, 1)
    with machine(art / 'reboot', bin_dir, disk) as ui:
        show_volume(ui)
        check_volume(ui, 10, muted=True)
        ui.key('home')
        check_volume(ui, 10)
        ui.key('esc')
        ui.key('esc')

        ui.key('ctrl-alt-left')
        check_volume(ui, 9)
        ui.key('ctrl-alt-left')
        check_volume(ui, 8)
        ui.key('ctrl-alt-down')
        check_volume(ui, 8, muted=True)
        ui.key('ctrl-alt-right')
        check_volume(ui, 9)
        ui.key('esc')
        ui.wait('one volume popup closed',
                lambda rgb: desktop['pixels'](rgb, [(464, 435)]) != ((229, 229, 229),), timeout=1)

        ui.key('ctrl_r-alt-left')
        ui.wait('MyKey overrides a stock chord', lambda rgb: desktop['editor_title'](rgb, '/README.TXT'))
        ui.key('esc')
        ui.key('ctrl-alt-right')
        check_volume(ui, 10)
    print('PASS: stock System Panel entry and icons, keyboard, mouse, and cold-boot volume state')
    print('PASS: stock global volume keys, one reusable popup, and MyKey override')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    parser.add_argument('--bin-dir', required=True, type=Path)
    args = parser.parse_args()
    check(args.art.resolve(), args.bin_dir.resolve())
