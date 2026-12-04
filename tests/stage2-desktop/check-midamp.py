#!/usr/bin/env python3
"""Exercise MidAMP's native window and verify QEMU's PC speaker recording."""

import argparse
from pathlib import Path
import runpy
import struct
import tempfile
import time

from fixture_manifest import fixture_manifest

desktop = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
ROOT = desktop['ROOT']
Fat32 = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))['Fat32']
CLIENT_X, CLIENT_Y = 160, 167


def vlq(value):
    bytes_out = [value & 127]
    while value >> 7:
        value >>= 7
        bytes_out.append(128 | (value & 127))
    return bytes(reversed(bytes_out))


def fixture():
    conductor = (b'\0\xff\x51\x03\x07\xa1\x20' +
                 vlq(192) + b'\xff\x51\x03\x03\xd0\x90' + b'\0\xff\x2f\0')
    melody = (b'\0\x92\x45\x62' +
              vlq(384) + b'\x45\0\0\x48\x62' +
              vlq(384) + b'\x48\0\0\x4c\x62' +
              vlq(384) + b'\x4c\0' + vlq(48) + b'\xff\x2f\0')
    return (b'MThd' + struct.pack('>IHHH', 6, 1, 2, 96) +
            b''.join(b'MTrk' + struct.pack('>I', len(track)) + track for track in (conductor, melody)))


def prepare(disk):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as directory:
        root = Path(directory)
        files = {'/SONG.MID': fixture(), '/WRONG.MID': fixture()[:-3],
                 '/SETTINGS/MIDAMP.LST': b'/SONG.MID\r\n'}
        for name, data in files.items():
            path = root / Path(name).name
            path.write_bytes(data)
            manifest[name] = path
        disk.write_bytes(builder['build_image'](manifest=manifest,
                                               writable_paths=('/SETTINGS/MIDAMP.LST',))[0])


def check(art, disk):
    ui = desktop['Desktop'](art)
    glyphs = desktop['runtime']['glyph_line']

    def text(label, value, x=8, y=51, color='ade8f4', bg='182532'):
        expected = glyphs(value, bytes.fromhex(color), bytes.fromhex(bg))
        width = len(value)*24
        start = 3 * ((CLIENT_Y + y) * 1024 + CLIENT_X + x)
        ui.wait(label, lambda frame: all(frame[start + r*3072:start + r*3072 + width] ==
                                        expected[r*width:(r+1)*width] for r in range(16)))

    ui.click(32, 754)
    ui.click(100, 440)              # Multimedia
    ui.click(300, 674)              # MidAMP
    ui.move(905, 596)
    text('playlist loaded', 'SONG.MID', 16, 98, 'e9edf2', '365672')
    ui.key('ret')
    text('playback starts', 'Playing')
    text('melody track and channel', 'Trk 01  Ch 02', 64, 73, 'e9edf2')
    ui.key('spc')
    text('playback pauses', 'Paused')
    time.sleep(.5)
    ui.key('spc')
    text('playback resumes', 'Playing')
    text('end of tune', 'Finished')
    ui.key('home')
    ui.key('ret')
    text('one semitone transposition', 'Tone +01', 184, 73, 'e9edf2')
    time.sleep(.35)
    ui.key('v')
    text('stop', 'Stopped')
    ui.key('f4')
    for ch in '/wrong.mid':
        ui.key({'/': 'slash', '.': 'dot'}.get(ch, ch))
    ui.key('ret')
    ui.key('ret')
    text('truncated file rejected', 'Cannot read this MIDI file.')
    ui.key('delete')
    assert Fat32(disk.read_bytes()).read('/SETTINGS/MIDAMP.LST') == b'/SONG.MID\n'
    print('PASS: MidAMP menu, playlist persistence, voice selection, pause/resume, transposition and malformed MIDI')


def audio(path):
    measure = runpy.run_path(str(Path(__file__).with_name('check-piano.py')))['measure_tones']
    pitches = measure(path, .09)
    for expected in (440, 523.25, 659.26, 466.16):
        assert any(abs(pitch / expected - 1) < .018 for pitch in pitches), (expected, pitches)
    print('PASS: recorded MIDI notes A4, C5 and E5 plus transposed A-sharp4')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('first', type=Path)
    parser.add_argument('disk', type=Path, nargs='?')
    parser.add_argument('--prepare', action='store_true')
    parser.add_argument('--audio', action='store_true')
    args = parser.parse_args()
    if args.prepare:
        prepare(args.first)
    elif args.audio:
        audio(args.first)
    else:
        check(args.first, args.disk)
