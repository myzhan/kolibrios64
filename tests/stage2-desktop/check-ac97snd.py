#!/usr/bin/env python3
"""Record native AC97snd playback of MP3, stereo WAV and two XM patterns."""

import argparse
import array
import io
import math
from pathlib import Path
import runpy
import struct
import time
import wave

import media_hid
from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
volume = runpy.run_path(str(HERE / 'check-volume.py'))
mp3info = runpy.run_path(str(HERE / 'check-mp3info.py'))
ROOT = volume['root']


def xm_tones(stripped=False, *, strong_square=False):
    module = bytearray(b'Extended Module: ' + b'Two tones'.ljust(20, b' ') + b'\x1a'
                       + b'KolibriOS fixture'.ljust(20, b' ') + struct.pack('<H', 0x0104))
    module += struct.pack('<I8H', 22 if stripped else 276, 2, 0, 1, 2, 2, 1, 6, 125)
    module += bytes([0, 1])
    if not stripped:
        module += bytes(254)
    for instrument_id, note in enumerate((49, 61), start=1):
        rows = bytes([note, instrument_id, 0, 0, 0]) + bytes(5 * 19)
        module += struct.pack('<IBHH', 9, 0, 20, 1 if stripped else len(rows)) + rows
    instrument = bytearray(241 if stripped else 263)
    sample_header_size = 18 if stripped else 40
    struct.pack_into('<I22sBHI', instrument, 0, len(instrument), b'Tone', 0, 1, sample_header_size)
    module += instrument
    samples = [round(100 * math.sin(2 * math.pi * i / 32)) for i in range(32)]
    sample_header = struct.pack('<IIIBbBBbB22s', len(samples), 0, len(samples), 64, 0, 1, 128, 0, 0, b'Sine')
    module += sample_header[:sample_header_size]
    module += bytes((sample - previous) & 255 for sample, previous in zip(samples, [0] + samples))
    module += instrument
    sample_header = struct.pack('<IIIBbBBbB22s', 32, 0, 32, 64, 0, 1, 128, 0, 0xAD, b'Square')
    module += sample_header[:sample_header_size]
    # The table codes hold, +40 and -80. The low nibble comes first.
    if strong_square:
        # uFMOD's mixer attenuates a single channel. Use +96, then two
        # -96 steps so the loop reaches both peaks without int8 overflow.
        module += bytes([0, 96, 160]) + bytes(13)
        module += bytes([1]) + bytes(7) + bytes([0x22]) + bytes(7)
    else:
        module += bytes([0, 40, 176]) + bytes(13)
        module += bytes([1]) + bytes(7) + bytes([2]) + bytes(7)
    return module


def fixture(art, legacy_list=False):
    art.mkdir(parents=True, exist_ok=True)
    build = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(build, ROOT / 'user/desktop-manifest.json')
    playlist = art / 'play.m3u'
    playlist.write_bytes(b'\xef\xbb\xbf#EXTM3U\r\n#EXTINF:5,Original tone\r\n'
                         b'SINE.MP3\nWALK.WAV\nTRACK.XM\nZSTRIP.XM\nZZBAD.XM\n')
    audio = art / 'walk.wav'
    rate = 32000
    samples = bytearray()
    for i in range(2 * rate):
        left = round(18000 * math.sin(2 * math.pi * 960 * i / rate))
        samples += struct.pack('<hh', left, -left)
    # The data chunk starts after a padded metadata chunk.
    chunks = (b'fmt ' + struct.pack('<IHHIIHH', 16, 1, 2, rate, rate * 4, 4, 16)
              + b'JUNK\x03\0\0\0abc\0' + b'data' + struct.pack('<I', len(samples)) + samples)
    audio.write_bytes(b'RIFF' + struct.pack('<I', len(chunks) + 4) + b'WAVE' + chunks)
    tracker = art / 'track.xm'
    stripped = art / 'zstrip.xm'
    damaged = art / 'zzbad.xm'
    xm = xm_tones()
    tracker.write_bytes(xm)
    stripped.write_bytes(xm_tones(stripped=True))
    damaged.write_bytes(xm[:-1])
    assets = {'/PLAY.M3U': str(playlist), '/SINE.MP3': str(HERE / 'fixtures/sine.mp3'),
              '/WALK.WAV': str(audio), '/TRACK.XM': str(tracker), '/ZSTRIP.XM': str(stripped),
              '/ZZBAD.XM': str(damaged)}
    loop_file = art / 'loop.m3u'
    long_dir = 'PROGRAMS/' + 'я' * 132 + '/'
    loop_file.write_text(f'#EXTM3U\nLOOP1.WAV\n{long_dir}LOOP2.WAV\n', encoding='utf-8')
    assets['/LOOP.M3U'] = str(loop_file)
    for index, frequency in enumerate((1200, 1500), start=1):
        wav = art / f'loop{index}.wav'
        with wave.open(str(wav), 'wb') as stream:
            stream.setparams((2, 2, rate, 0, 'NONE', 'not compressed'))
            pcm = bytearray()
            for i in range(rate * 9 // 4):
                tone = round(18000 * math.sin(2 * math.pi * frequency * i / rate))
                pcm += struct.pack('<hh', tone, tone)
            stream.writeframes(pcm)
        prefix = long_dir if index == 2 else ''
        assets[f'/{prefix}LOOP{index}.WAV'] = str(wav)
    if legacy_list:
        legacy = art / 'legacy.lap'
        legacy.write_bytes('# Winamp playlist\r\n"c:\\SINE.MP3"\r\nMUSIC\\WALK ё.WAV'.encode('cp1251'))
        assets.update({'/LEGACY.LAP': str(legacy), '/MUSIC/WALK ё.WAV': str(audio)})
    image = art / 'disk.img'
    image.write_bytes(build['build_image'](manifest=assets | files)[0])
    return image


def recorded_samples(path):
    data = bytearray(path.read_bytes())
    if data[:8] == b'RIFF\0\0\0\0' and data[36:44] == b'data\0\0\0\0':
        struct.pack_into('<I', data, 4, len(data) - 8)
        struct.pack_into('<I', data, 40, len(data) - 44)
    with wave.open(io.BytesIO(data), 'rb') as source:
        assert source.getnchannels() == 2 and source.getsampwidth() == 2
        return source.getframerate(), array.array('h', source.readframes(source.getnframes()))


def matching_audio_blocks(path):
    rate, pcm = recorded_samples(path)
    size = rate // 20
    counts = [0, 0, 0, 0]
    for pos in range(0, len(pcm) - 2 * size, 2 * size):
        left = pcm[pos:pos + 2 * size:2]
        right = pcm[pos + 1:pos + 2 * size:2]
        if max(left) - min(left) < 500:
            continue
        crossings = sum(a <= 0 < b for a, b in zip(left, left[1:]))
        if abs(crossings - 32) <= 1 and max(abs(a - b) for a, b in zip(left, right)) < 10:
            counts[0] += 1
        if abs(crossings - 48) <= 1 and max(abs(a + b) for a, b in zip(left, right)) < 10:
            counts[1] += 1
        if max(abs(a - b) for a, b in zip(left, right)) < 1000:
            if abs(crossings - 13) <= 1:
                counts[2] += 1
            if abs(crossings - 26) <= 1:
                counts[3] += 1
    return counts


def verify_audio(path):
    counts = matching_audio_blocks(path)
    assert all(actual >= minimum for actual, minimum in zip(counts, [24, 8, 5, 10])), counts
    print('PASS: original MP3, stereo WAV and both XM sample encodings recorded through native PCM')


def verify_balance(path):
    rate, pcm = recorded_samples(path)
    size = rate // 20
    observed = set()
    attenuation = 2 ** (-1 / 6)
    for pos in range(0, len(pcm) - 2 * size, 2 * size):
        left = pcm[pos:pos + 2 * size:2]
        right = pcm[pos + 1:pos + 2 * size:2]
        left_span, right_span = max(left) - min(left), max(right) - min(right)
        if min(left_span, right_span) < 500:
            continue
        crossings = sum(a <= 0 < b for a, b in zip(left, left[1:]))
        for expected in (60, 75):
            if abs(crossings - expected) > 1:
                continue
            if abs(right_span / left_span - attenuation) < .025:
                observed.add((expected, 'left'))
            if abs(left_span / right_span - attenuation) < .025:
                observed.add((expected, 'right'))
    assert {(60, 'left'), (60, 'right'), (75, 'right')} <= observed, observed
    print('PASS: native PCM matches left/right attenuation and preserves balance across tracks')


def run_command(ui, command):
    ui.click(32, 754)
    ui.click(100, 699)
    ui.wait('Run', lambda frame: any(mp3info['matches'](frame, x, y, 'Open a program',
                                                       bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
                                     for x, y in ((214, 252), (342, 372))))
    keys = {'/': 'slash', '.': 'dot', ' ': 'spc', '-': 'minus', '_': 'shift-minus'}
    for char in command:
        ui.key(keys.get(char, char))
    ui.key('ret')


def check(art, bin_dir):
    with media_hid.kernel(bin_dir) as fixture_bin:
        check_player(art, bin_dir, fixture_bin)
        check_listplay(art, fixture_bin)


def check_player(art, bin_dir, fixture_bin):
    art.mkdir(parents=True, exist_ok=True)
    disk = fixture(art)
    capture = art / 'playback.wav'
    with volume['machine'](art / 'vm', fixture_bin, disk, capture, media=True) as ui:
        ink = bytes.fromhex('e9edf2')
        back = bytes.fromhex('182532')
        status_ink = bytes.fromhex('acbccd')
        matches = mp3info['matches']

        def player(name, status=None):
            ui.wait(name, lambda frame: matches(frame, 192, 250, name, ink, back) and
                    (status is None or matches(frame, 192, 270, status, status_ink, back)))

        def list_item(name, row, active=False):
            expected_ink = bytes.fromhex('a0ffa0') if active else ink
            panel = bytes.fromhex('365672' if active else '263b4c')
            return lambda frame: matches(frame, 200, 359 + 18 * row, name, expected_ink, panel)

        ui.launch_files()
        ui.wait('Files opens M3U', lambda frame: matches(frame, 268, 305, 'PLAY.M3U', ink, back))
        ui.click(292, 311)
        ui.key('ret')
        player('SINE.MP3', 'Playing')
        time.sleep(.6)
        ui.key('p')
        ui.wait('separate playlist lists active MP3', list_item('SINE.MP3', 0, True))
        ui.key('c')
        player('SINE.MP3', 'Paused')
        ui.key('esc')
        ui.wait('playlist closed independently', lambda frame: not list_item('SINE.MP3', 0, True)(frame))
        ui.key('x')
        player('SINE.MP3', 'Playing')
        player('WALK.WAV', 'Playing')
        time.sleep(.7)
        ui.key('v')
        player('WALK.WAV', 'Stopped')
        ui.key('p')
        ui.wait('reopened playlist lists active WAV', list_item('WALK.WAV', 1, True))
        media_hid.key(ui, 'audioplay')
        player('WALK.WAV', 'Playing')
        media_hid.key(ui, 'audioplay')
        player('WALK.WAV', 'Paused')
        media_hid.key(ui, 'audiostop')
        player('WALK.WAV', 'Stopped')
        ui.key('up')
        ui.key('ret')
        player('SINE.MP3', 'Playing')
        ui.wait('playlist tracks current selection', list_item('SINE.MP3', 0, True))
        ui.click(649, 338)
        ui.wait('playlist title-bar close', lambda frame: not list_item('SINE.MP3', 0, True)(frame))
        ui.key('b')
        player('WALK.WAV', 'Playing')
        ui.key('b')
        player('TRACK.XM', 'Playing')
        time.sleep(.45)
        ui.key('c')
        player('TRACK.XM', 'Paused')
        ui.key('end')
        ui.key('x')
        player('TRACK.XM', 'Playing')
        player('ZSTRIP.XM', 'Playing')
        ui.key('end')
        player('ZZBAD.XM', 'Unsupported or damaged audio file.')
        ui.key('p')
        ui.wait('playlist open as parent closes', list_item('ZZBAD.XM', 4, True))
        ui.click(649, 180)
        ui.wait('closing player also closes playlist', lambda frame:
                not matches(frame, 192, 250, 'ZZBAD.XM', ink, back) and
                not list_item('ZZBAD.XM', 4, True)(frame))

        run_command(ui, 'ac97snd /loop.m3u')
        player('LOOP1.WAV', 'Playing')
        ui.key('r')
        ui.key('delete')
        ui.wait('left balance', lambda frame: matches(frame, 600, 295, 'L 001', ink, back))
        time.sleep(.3)
        ui.key('p')
        ui.wait('repeat list window', list_item('LOOP1.WAV', 0, True))
        ui.key('pgdn')
        ui.key('pgdn')
        ui.wait('playlist adjusts right balance', lambda frame: matches(frame, 600, 295, 'R 001', ink, back))
        ui.key('esc')
        player('LOOP2.WAV', 'Playing')
        player('LOOP1.WAV', 'Playing')
        ui.key('r')
        player('LOOP2.WAV', 'Playing')
        player('LOOP2.WAV', 'Stopped')
        def picker_row(frame):
            return matches(frame, 396, 425, 'PLAY.M3U', ink, back)

        ui.key('f3')
        ui.wait('file picker opens while idle', picker_row)
        ui.key('esc')
        ui.wait('file picker cancels', lambda frame: not picker_row(frame))
        player('LOOP2.WAV', 'Stopped')
        ui.key('f3')
        ui.wait('file picker reopens after cancellation', picker_row)
        ui.click(424, 432)
        ui.key('ret')
        player('SINE.MP3', 'Playing')
        ui.key('esc')
    verify_audio(capture)
    verify_balance(capture)
    print('PASS: mixed M3U, XM and XMStrip, pattern seek, and independent playlist controls and lifetime')
    print('PASS: repeat walks the full M3U, wraps once enabled and stops with repeat disabled')
    print('PASS: an idle player wakes on file selection and can reopen a cancelled picker')

    hidden_capture = art / 'hidden.wav'
    with volume['machine'](art / 'hidden-vm', bin_dir, disk, hidden_capture) as ui:
        def player_area(frame):
            return b''.join(frame[(y * 1024 + x) * 3:(y * 1024 + x + width) * 3]
                            for low, high, x, width in ((168, 680, 184, 784), (742, 765, 130, 700))
                            for y in range(low, high))

        ui.move(100, 699)
        baseline = ui.wait('idle desktop', player_area)
        run_command(ui, 'ac97snd -h /walk.wav')
        for _ in range(8):
            ui.wait('hidden playback keeps desktop and taskbar clear',
                    lambda frame: player_area(frame) == baseline, timeout=2)
            time.sleep(.18)
        time.sleep(1)
    counts = matching_audio_blocks(hidden_capture)
    assert 38 <= counts[1] <= 40 and counts[0] == counts[2] == counts[3] == 0, counts
    print('PASS: -h plays one track through PCM without a window or taskbar button')

def check_listplay(art, bin_dir):
    ink = bytes.fromhex('e9edf2')
    matches = mp3info['matches']
    list_capture = art / 'listplay.wav'
    list_disk = fixture(art / 'legacy-fixture', legacy_list=True)
    with volume['machine'](art / 'listplay-vm', bin_dir, list_disk, list_capture, media=True) as ui:
        def row(frame, index, text, cursor=False, active=False):
            return matches(frame, 200, 201 + 18 * index, text,
                           bytes.fromhex('a0ffa0') if active else ink,
                           bytes.fromhex('365672' if cursor else '263b4c'))

        run_command(ui, 'open /legacy.lap')
        ui.wait('ListPlay opens via LAP association', lambda frame:
                row(frame, 0, 'SINE.MP3', cursor=True) and row(frame, 1, 'WALK '))
        ui.key('ret')
        ui.wait('DOS absolute path starts MP3', lambda frame:
                row(frame, 0, 'SINE.MP3', cursor=True, active=True))
        ui.wait('advances to CP1251 relative WAV', lambda frame:
                row(frame, 1, 'WALK ', cursor=True, active=True))
        ui.wait('playlist wraps to its first track', lambda frame:
                row(frame, 0, 'SINE.MP3', cursor=True, active=True))
        ui.key('v')
        ui.wait('stop leaves the list visible', lambda frame: row(frame, 0, 'SINE.MP3', cursor=True))
        media_hid.key(ui, 'audioplay')
        ui.wait('media starts highlighted track', lambda f: row(f, 0, 'SINE.MP3', True, True))
        media_hid.key(ui, 'audioplay')
        ui.wait('media pauses ListPlay', lambda f: matches(f, 192, 508, 'Paused',
                bytes.fromhex('acbccd'), bytes.fromhex('182532')))
        media_hid.key(ui, 'audionext')
        ui.wait('media next selects WAV', lambda f: row(f, 1, 'WALK ', True, True))
        media_hid.key(ui, 'audioprev')
        ui.wait('media previous selects MP3', lambda f: row(f, 0, 'SINE.MP3', True, True))
        media_hid.key(ui, 'audiostop')
        ui.wait('media stops ListPlay', lambda f: row(f, 0, 'SINE.MP3', True))
        ui.click(400, 226)
        ui.wait('click selects the WAV again', lambda frame: row(frame, 1, 'WALK ', cursor=True, active=True))
        ui.key('esc')
        ui.wait('Escape closes ListPlay', lambda frame: not row(frame, 1, 'WALK ', cursor=True, active=True))
    counts = matching_audio_blocks(list_capture)
    assert counts[0] >= 24 and counts[1] >= 25, counts
    print('PASS: ListPlay resolves legacy DOS and CP1251 paths, selects tracks and loops through native PCM')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    parser.add_argument('--bin-dir', required=True, type=Path)
    options = parser.parse_args()
    check(options.art.resolve(), options.bin_dir.resolve())
