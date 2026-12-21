#!/usr/bin/env python3
"""Exercise Open and measure CHIP-8 sound timers and the legacy Beep note."""

import argparse
from pathlib import Path
import runpy
import tempfile
import time

from fixture_manifest import fixture_manifest


HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))
PIANO = runpy.run_path(str(HERE / 'check-piano.py'))
ROOT = HW['REPO']


def sound_rom():
    """Exercise expiry, explicit FX18 zero and process cleanup during a tone."""
    words = []

    def delay(ticks):
        loop = 0x200 + 2*len(words) + 4
        words.extend((0x6100 | ticks, 0xf115, 0xf107, 0x3100, 0x1000 | loop))

    words.extend((0x6012, 0xf018))  # 18/60 s
    delay(36)
    words.extend((0x60ff, 0xf018))  # 255/60 s, cut short by FX18
    delay(18)
    words.extend((0x6000, 0xf018))
    delay(18)
    words.extend((0x60ff, 0xf018, 0x6200, 0x6300, 0xa300, 0xd231))
    words.append(0x1200 + len(words)*2)
    return b''.join(word.to_bytes(2, 'big') for word in words).ljust(256, b'\0') + b'\x80'


def check(art, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    document = art / 'source.txt'
    document.write_text('Association routed this document.\n', encoding='ascii')
    ini = art / 'assoc.ini'
    ini.write_bytes(b'[Assoc]\r\nch8=/kolibrios/emul/chip8/chip8\r\nn64=$Missing\r\n/=$Folder\r\n[Missing]\r\n'
                    b'exec=/PROGRAMS/NOFILE.BIN\r\nnext=$Editor\r\n'
                    b'[Editor]\r\nexec=/sys/tinypad\r\n'
                    b'[Folder]\r\nexec=/PROGRAMS/CPUID.BIN\r\n')
    manifest.update({'/DATA/HELLO WORLD.N64': document, '/SETTINGS/ASSOC.INI': ini})
    tone = art / 'tone.ch8'
    tone.write_bytes(sound_rom())
    manifest['/TONE.CH8'] = tone
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    serial = art / 'serial.log'
    recording = art / 'beep.wav'
    with HW['machine'](art, bin_dir, disk, serial=f'file:{serial}', speaker_audio=recording):
        HW['wait_frame'](art, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        ui = DESKTOP['Desktop'](art)

        def run(command):
            ui.click(32, 754)
            ui.click(100, 699)
            keys = {'@': 'shift-2', ' ': 'spc', '/': 'slash', '.': 'dot', '"': 'shift-apostrophe',
                    '~': 'shift-grave_accent'}
            for char in command:
                ui.key(keys.get(char, char))
            ui.key('ret')

        def text(name, label, x, y, fg, bg, rows=16):
            width = len(label)*8
            pixels = HW['glyph_line'](label, bytes.fromhex(fg), bytes.fromhex(bg))
            HW['wait_frame'](art, name, lambda frame: any(
                HW['crop'](frame, left+x, top+y, width, rows) == pixels[:width*3*rows]
                for left, top in ((192, 224), (320, 344))))

        def opens_document(name):
            text(name, 'ssociation routed this document.', 22, 45, 'e9edf2', '263b4c', 14)

        run('/sys/@open "/data/hello world.n64"')
        opens_document('configured-file-handler')
        ui.key('esc')
        run('open ~"/data/hello world.n64"')
        text('forced-chooser', 'Open with', 24, 12, 'ade8f4', '182532')
        text('full-target-path', '/data/hello world.n64', 24, 32, 'acbccd', '182532')
        ui.key('down')                 # configured second candidate is Tinypad
        ui.key('ret')
        opens_document('chosen-file-handler')
        ui.key('esc')
        ui.key('esc')
        run('open /data/')
        text('configured-directory-handler', 'CPUID - Processor Information', 16, 7, '161616', 'f0f0f0')
        ui.key('esc')
        run('open /programs/cpuid.bin')
        text('native-executable', 'CPUID - Processor Information', 16, 7, '161616', 'f0f0f0')
        ui.key('esc')
        model = runpy.run_path(str(ROOT / 'tests/stage2-app/chip8_model.py'))
        machine = model['Chip8']((ROOT / 'user/chip8/roms/ibm.ch8').read_bytes())
        machine.run(model['IBM_STEPS'])
        expected = b''.join(bytes.fromhex('ade8f4') if bit else bytes(3) for bit in machine.gfx)

        def logo(rgb):
            for left, top in ((192, 224), (320, 344)):
                samples = [3*((top+10*y+5)*1024+left+10*x+5) for y in range(32) for x in range(64)]
                if b''.join(rgb[i:i+3] for i in samples) == expected:
                    return True
            return False

        # Both the historical launch path and the upstream installation
        # path now use K64APP01, with distinct no-argument and ROM modes.
        for command in ('chip8', 'open /roms/ibm.ch8'):
            run(command)
            ui.wait(command, logo)
            ui.key('esc')
            ui.wait('CHIP-8 closed', lambda rgb: not logo(rgb))
        run('chip8 /tone.ch8')
        # The last instruction draws one cell in the upper left.
        def marker(rgb):
            for left, top in ((192, 224), (320, 344)):
                start = 3*((top+4)*1024 + left)
                if rgb[start:start+60] == bytes.fromhex('ade8f4')*10 + bytes(30):
                    return left, top
        left, top = ui.wait('CHIP-8 delay and sound timers', marker)
        time.sleep(.30)
        ui.click(left+630, top-12)
        ui.wait('close CHIP-8 during sound', lambda rgb: not marker(rgb))
        run('beep')
        time.sleep(3.5)
    target_hz = 1193182 / (0x3264 >> 3)
    pitches = PIANO['measure_tones'](recording, .095)
    # The WAV backend omits silence. Count overlapping windows rather
    # than comparing wall time to file length. An orphaned final tone
    # would play for 4.25 s and also prevent the first Beep pulses.
    tones = [p for p in pitches if abs(p/440-1) < .025]
    assert 35 <= len(tones) <= 200, f'unexpected CHIP-8 tone duration ({len(tones)} windows)'
    matches = [pitch for pitch in pitches if abs(pitch/target_hz-1) < .025]
    assert len(matches) >= 8, f'missing repeated Beep tones near {target_hz:.1f} Hz'
    print('PASS: Open association fallback, forced chooser, folders, native programs, CHIP-8 timers and Beep speaker audio')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-open.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
