#!/usr/bin/env python3
"""Exercise MidAMP's native window and verify QEMU's PC speaker recording."""

import argparse
from pathlib import Path
import runpy
import struct
import tempfile
import time

import media_hid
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


LONG_MIDI = '/New Track ' + 'я' * 132 + '.MID'


def fixture():
    conductor = (b'\0\xff\x51\x03\x07\xa1\x20' +
                 vlq(192) + b'\xff\x51\x03\x03\xd0\x90' + b'\0\xff\x2f\0')
    melody = (b'\0\x92\x45\x62' +
              vlq(384) + b'\x45\0\0\x48\x62' +
              vlq(384) + b'\x48\0\0\x4c\x62' +
              vlq(384) + b'\x4c\0' + vlq(48) + b'\xff\x2f\0')
    return (b'MThd' + struct.pack('>IHHH', 6, 1, 2, 96) +
            b''.join(b'MTrk' + struct.pack('>I', len(track)) + track for track in (conductor, melody)))


def smpte_fixture():
    track = (b'\0\xff\x51\x03\0\x27\x10' + b'\0\x90\x3e\x62' +
             vlq(9600) + b'\x80\x3e\0\0\xff\x2f\0')
    return (b'MThd' + struct.pack('>IHHH', 6, 0, 1, 0xe350) +
            b'MTrk' + struct.pack('>I', len(track)) + track)


def prepare(disk):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as directory:
        root = Path(directory)
        files = {'/ORIGINAL/SONG.MID': fixture(), '/ORIGINAL/LONG.MIDI': fixture(), '/ORIGINAL/WRONG.MID': fixture()[:-3],
                 '/Drop Frame.KaR': smpte_fixture(), LONG_MIDI: fixture(),
                 '/IGNORE.MID/NESTED.KAR': fixture(),
                 '/NOTMIDI.TXT': fixture(), '/SETTINGS/MIDAMP.LST': b'/ORIGINAL/SONG.MID\r\n'}
        for index, (name, data) in enumerate(files.items()):
            path = root / str(index)
            path.write_bytes(data)
            manifest[name] = path
        disk.write_bytes(builder['build_image'](manifest=manifest,
                                               writable_paths=('/SETTINGS/MIDAMP.LST',))[0])


def check(art, disk):
    media_hid.ready(art)
    ui = desktop['Desktop'](art)
    glyphs = desktop['runtime']['glyph_line']
    keyboard = runpy.run_path(str(Path(__file__).with_name('check-classic-hotkeys.py')))['keyboard']
    run_command = runpy.run_path(str(Path(__file__).with_name('check-ac97snd.py')))['run_command']

    shade_points = ((CLIENT_X + 150, CLIENT_Y - 12), (CLIENT_X + 170, CLIENT_Y + 111))
    title_color = (212, 212, 212)

    def text(label, value, x=8, y=51, color='ade8f4', bg='182532'):
        expected = glyphs(value, bytes.fromhex(color), bytes.fromhex(bg))
        width = len(value)*24
        start = 3 * ((CLIENT_Y + y) * 1024 + CLIENT_X + x)
        ui.wait(label, lambda frame: all(frame[start + r*3072:start + r*3072 + width] ==
                                        expected[r*width:(r+1)*width] for r in range(16)))

    def list_y(row):
        return CLIENT_Y + 104 + row*21

    def select_with(modifier, row, label, expected):
        x, y = CLIENT_X + 120, list_y(row)
        ui.move(x, y)
        with keyboard(art) as key:
            key(modifier, True)
            try:
                ui.click(x, y)
                highlights(label, expected)
            finally:
                key(modifier, False)

    def highlights(label, expected):
        points = [(CLIENT_X + 410, list_y(row)) for row in range(len(expected))]
        marked, plain = (54, 86, 114), (38, 59, 76)
        colors = tuple(marked if state else plain for state in expected)
        ui.wait(label, lambda frame: desktop['pixels'](frame, points) == colors)

    backdrop = ui.wait('desktop before launching MidAMP',
                       lambda frame: desktop['pixels'](frame, shade_points))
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
    ui.click(CLIENT_X + 356, CLIENT_Y - 12)
    ui.wait('shaded title remains and client is hidden',
            lambda frame: desktop['pixels'](frame, shade_points) == (title_color, backdrop[1]))
    ui.click(CLIENT_X + 356, CLIENT_Y - 12)
    text('unshading preserves the paused player', 'Paused')
    ui.click(CLIENT_X + 24, CLIENT_Y + 77)
    ui.move(905, 596)
    text('remaining time', '-00:', y=73, color='e9edf2')
    ui.click(CLIENT_X + 24, CLIENT_Y + 77)
    ui.move(905, 596)
    text('elapsed time', '00:', y=73, color='e9edf2')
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
    media_hid.key(ui, 'audioplay')
    text('media starts playback', 'Playing')
    media_hid.key(ui, 'audioplay')
    text('media pauses playback', 'Paused')
    media_hid.key(ui, 'audiostop')
    text('media stops playback', 'Stopped')
    ui.key('f4')
    for ch in '/original/wrong.mid':
        ui.key({'/': 'slash', '.': 'dot'}.get(ch, ch))
    ui.key('ret')
    ui.key('ret')
    text('truncated file rejected', 'Cannot read this MIDI file.')
    ui.key('delete')
    assert Fat32(disk.read_bytes()).read('/SETTINGS/MIDAMP.LST') == b'/ORIGINAL/SONG.MID\n'
    ui.key('f5')
    ui.wait('folder picker', lambda frame: desktop['pixels'](frame, [(322,347),(322,393)]) ==
            ((24,37,50),(48,75,101)))
    ui.key('f4')                   # choose the displayed volume root
    text('folder import complete', 'Folder added.')
    playlist = Fat32(disk.read_bytes()).read('/SETTINGS/MIDAMP.LST').splitlines()
    imported = [path.removeprefix(b'0:') for path in playlist[1:]]
    assert playlist[:1] == [b'/ORIGINAL/SONG.MID'], playlist
    assert sorted(imported) == [b'/Drop Frame.KaR', LONG_MIDI.encode()], playlist
    drop_row = 1 + imported.index(b'/Drop Frame.KaR')
    ui.key('end')                  # undo the earlier semitone transposition
    ui.move(CLIENT_X + 120, list_y(drop_row))
    for state in (1, 0, 1, 0):
        desktop['runtime']['monitor'](art, f'mouse_button {state}')
        time.sleep(.06)
    text('double-click plays SMPTE file', 'Playing')
    text('SMPTE melody voice', 'Trk 00  Ch 00', 64, 73, 'e9edf2')
    ui.key('spc')
    text('SMPTE file paused', 'Paused')
    ui.click(CLIENT_X + 120, list_y(0))
    select_with('shift', 2, 'Shift selects a range', (True, True, True))
    select_with('ctrl', drop_row, 'Control deselects a single row',
                tuple(row != drop_row for row in range(3)))
    ui.key('delete')
    text('loaded track remains paused after batch removal', 'Paused')
    text('surviving track moved to the first row', 'Drop Frame.KaR', 16, 98, 'ade8f4', '365672')
    assert Fat32(disk.read_bytes()).read('/SETTINGS/MIDAMP.LST').splitlines() == [playlist[drop_row]]
    ui.key('spc')
    text('surviving SMPTE track resumes and finishes', 'Finished')
    ui.key('delete')
    text('removing loaded track clears playback', 'Stopped')
    assert Fat32(disk.read_bytes()).read('/SETTINGS/MIDAMP.LST') == b''
    ui.key('esc')
    ui.wait('MidAMP closes', lambda frame: desktop['pixels'](frame, shade_points) == backdrop)
    run_command(ui, 'open /original/long.midi')
    text('MIDI association parses melody', 'Trk 01  Ch 02', 64, 73, 'e9edf2')
    ui.key('esc')
    ui.wait('associated player closes', lambda frame: desktop['pixels'](frame, shade_points) == backdrop)
    run_command(ui, 'midamp w /original/song.mid')
    text('W loads MIDI and waits', 'Ready')
    text('W has parsed the melody track', 'Trk 01  Ch 02', 64, 73, 'e9edf2')
    ui.key('esc')
    ui.wait('W window closes', lambda frame: desktop['pixels'](frame, shade_points) == backdrop)
    run_command(ui, 'midamp h /original/song.mid')
    ui.wait('H starts shaded',
            lambda frame: desktop['pixels'](frame, shade_points) == (title_color, backdrop[1]))
    ui.wait('H closes after the tune',
            lambda frame: desktop['pixels'](frame, shade_points) == backdrop)
    assert Fat32(disk.read_bytes()).read('/SETTINGS/MIDAMP.LST') == b''
    print('PASS: MidAMP timing, folder import, double-click, Shift and Control selection, and batch removal')
    print('PASS: MidAMP title-bar shading, W load-only and H shaded playback with automatic exit')


def audio(path):
    measure = runpy.run_path(str(Path(__file__).with_name('check-piano.py')))['measure_tones']
    pitches = measure(path, .09)
    for expected in (440, 523.25, 659.26, 466.16, 293.66):
        assert any(abs(pitch / expected - 1) < .018 for pitch in pitches), (expected, pitches)
    print('PASS: recorded metrical and SMPTE MIDI pitches, including transposition')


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
