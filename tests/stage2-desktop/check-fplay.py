#!/usr/bin/env python3
"""Exercise Fplay's classic menu entry, AVI playback and Files association."""
import argparse
import io
import math
from pathlib import Path
import runpy
import struct
import tempfile
import time
import wave

from PIL import Image

import media_hid
from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
volume = runpy.run_path(str(HERE / 'check-volume.py'))
ROOT = volume['root']
runtime = volume['desktop']['runtime']
Fat32 = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))['Fat32']
BUILDER = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))


def chunk(tag, data):
    return tag + struct.pack('<I', len(data)) + data + (b'\0' if len(data) & 1 else b'')


def without_huffman_tables(jpeg):
    output = bytearray(jpeg[:2])
    at = 2
    while jpeg[at+1] != 0xda:
        end = at + 2 + int.from_bytes(jpeg[at+2:at+4], 'big')
        if jpeg[at+1] != 0xc4:
            output.extend(jpeg[at:end])
        at = end
    return bytes(output) + jpeg[at:]


def g711_samples(codec, tones, rate=8000):
    positive = {6: 0x95, 7: 0xaf}[codec]
    return bytes(positive ^ (0x80 if sample*2*hz//rate & 1 else 0)
                 for frequencies in tones for sample in range(rate) for hz in frequencies)


def make_avi(video=b'DIB ', audio_codec=0):
    width, height = (65 if video in (b'DIB ', b'MJPG') else 64), 48
    stride = (width*3 + 3) & ~3
    header = bytearray(56)
    header[:8] = b'vids' + video
    struct.pack_into('<IIII', header, 20, 2, 1, 0, 5)
    compression = b'\0'*4 if video == b'DIB ' else video
    bits = 16 if video == b'UYVY' else 12 if video == b'NV12' else 24
    size = width*height*bits//8 if video != b'DIB ' else stride*height
    fmt = struct.pack('<IiiHH4sIIIII', 40, width, height, 1, bits,
                      compression, size, 0, 0, 0, 0)
    layout = chunk(b'LIST', b'strl' + chunk(b'strh', header) + chunk(b'strf', fmt))
    if audio_codec:
        if audio_codec == 1:
            rate, channels, block, bits = 32000, 1, 2, 16
            samples = b''.join(struct.pack('<h', round(10000*math.sin(2*math.pi*440*i/rate)))
                               for i in range(2*rate))
            bytes_per_second, packet_size = rate*block, 8192
        elif audio_codec in (6, 7):
            rate, channels, block, bits = 8000, 2, 2, 8
            samples = g711_samples(audio_codec, ((400, 600), (800, 1000), (800, 1000)))
            bytes_per_second, packet_size = rate*block, 502
        else:
            rate, channels, block, bits = 8000, 2, 1, 0
            samples = (HERE / 'fixtures/sine.mp3').read_bytes()
            bytes_per_second, packet_size = 1000, 97  # MPEG frame headers cross AVI packet boundaries.
        audio = bytearray(56)
        audio[:4] = b'auds'
        struct.pack_into('<IIII', audio, 20, block, bytes_per_second, 0, len(samples)//block)
        audio_format = struct.pack('<HHIIHH', audio_codec, channels, rate, bytes_per_second, block, bits)
        layout += chunk(b'LIST', b'strl' + chunk(b'strh', audio) + chunk(b'strf', audio_format))
        packets = [chunk(b'01wb', samples[at:at+packet_size]) for at in range(0, len(samples), packet_size)]
    else:
        packets = []

    if video == b'MJPG':
        image = Image.new('RGB', (width, height), (32, 160, 224))
        packet = io.BytesIO()
        image.save(packet, format='JPEG', quality=95)
        frames = [chunk(b'00dc', without_huffman_tables(packet.getvalue()))]*5
    elif video == b'UYVY':
        red, green = bytes((90, 81, 240, 81)), bytes((54, 145, 34, 145))
        frames = [chunk(b'00db', (red+green)*(width//4)*height)]*5
    elif video == b'NV12':
        luma = bytes((81,))*(width*height//2) + bytes((145,))*(width*height//2)
        chroma = bytes((90, 240))*(width*height//8) + bytes((54, 34))*(width*height//8)
        frames = [chunk(b'00db', luma+chroma)]*5
    else:
        def row(rgb):
            return bytes(rgb[::-1])*width + bytes(stride-width*3)

        # Stored bottom-up, with an odd pixel width and one byte of row padding.
        split = row((0, 255, 0)) * 24 + row((255, 0, 0)) * 24
        blue = row((0, 0, 255)) * height
        frames = [chunk(b'00db', image) for image in (split, split, blue, blue, blue)]
    frames = [frames[0], *packets, *frames[1:]]
    return chunk(b'RIFF', b'AVI ' + chunk(b'LIST', b'hdrl' + layout) +
                 chunk(b'LIST', b'movi' + chunk(b'LIST', b'rec ' + b''.join(frames))))


def recorded_pcm(path, after=0, channel=0):
    if not path.is_file() or path.stat().st_size < 44:
        return ()
    raw = bytearray(path.read_bytes())
    if raw[:8] == b'RIFF\0\0\0\0' and raw[36:44] == b'data\0\0\0\0':
        struct.pack_into('<I', raw, 4, len(raw)-8)
        struct.pack_into('<I', raw, 40, len(raw)-44)
    with wave.open(io.BytesIO(raw), 'rb') as recording:
        assert recording.getframerate() == 48000
        assert recording.getsampwidth() == 2
        channels = recording.getnchannels()
        frames = tuple(sample[0] for sample in struct.iter_unpack('<h', recording.readframes(recording.getnframes())))
        return frames[channel::channels][after:]


def heard_pcm(path, frequency, after=0, *, channel=0, minimum_span=1000):
    left = recorded_pcm(path, after, channel)
    for offset in range(0, len(left)-4800, 2400):
        window = left[offset:offset+4800]
        crossings = sum(a <= 0 < b for a, b in zip(window, window[1:]))
        if max(window)-min(window) > minimum_span and abs(crossings-frequency/10) <= 2:
            return True
    return False


def heard_g711(path, codec, frequencies, after):
    magnitude = {6: 2112, 7: 4092}[codec]
    for channel, hz in enumerate(frequencies):
        samples = recorded_pcm(path, after, channel)
        if not heard_pcm(path, hz, after, channel=channel):
            return False
        if any(sum(abs(value-expected) <= 4 for value in samples) < 1000
               for expected in (magnitude, -magnitude)):
            return False
    return True


def capture_at_unity(work, manifest):
    settings = work / 'volume.dat'
    settings.write_bytes(struct.pack('<II', 10, 0))
    manifest['/SETTINGS/VOLUME.DAT'] = settings


def check(work, bin_dir):
    manifest = fixture_manifest(BUILDER, ROOT / 'user/desktop-manifest.json')
    capture_at_unity(work, manifest)
    for name, data in {'RAW.AVI': make_avi(), 'MOTION.AVI': make_avi(b'MJPG', 1),
                       'PACKED.AVI': make_avi(b'UYVY', 0x55),
                       'PLANAR.AVI': make_avi(b'NV12'), 'BROKEN.AVI': make_avi()[:-3],
                       'ALAW.AVI': make_avi(audio_codec=6),
                       'MULAW.AVI': make_avi(audio_codec=7)}.items():
        source = work / name
        source.write_bytes(data)
        manifest['/' + name] = source
    disk = work / 'desktop.img'
    disk.write_bytes(BUILDER['build_image'](manifest=manifest)[0])

    output = work / 'playback.wav'
    with media_hid.kernel(bin_dir) as fixture, volume['machine'](
            work / 'guest', fixture, disk, output, media=True) as ui:
        def matches(frame, value, x, y, fg, bg):
            expected = runtime['glyph_line'](value, bytes.fromhex(fg), bytes.fromhex(bg))
            width = len(value)*24
            start = 3*(y*1024+x)
            return all(frame[start+row*3072:start+row*3072+width] ==
                       expected[row*width:(row+1)*width] for row in range(16))

        def text(label, value, x, y, fg, bg):
            ui.wait(label, lambda frame: matches(frame, value, x, y, fg, bg))

        def play_button(label, asset):
            path = ROOT / 'user/fplay/skin' / asset
            bgra = path.read_bytes()
            expected = b''.join(bgra[at:at+3][::-1] for at in range(0, len(bgra), 4))
            start = 3*(563*1024+496)
            ui.wait(label, lambda frame: all(
                frame[start+row*3072:start+row*3072+96] == expected[row*96:(row+1)*96]
                for row in range(32)))

        def middle_click():
            runtime['monitor'](ui.art, 'mouse_button 4')
            time.sleep(.12)
            runtime['monitor'](ui.art, 'mouse_button 0')

        def open_root_file(name):
            index = next(i for i, entry in enumerate(Fat32(disk.read_bytes()).root()) if entry.name == name)
            for _ in range(index // 11):
                ui.key('right')
            for _ in range(index % 11):
                ui.key('down')
            ui.key('ret')

        pixel = volume['desktop']['pixels']
        ui.menu(4, 3)
        text('classic Fplay entry', 'Fplay Video', 210, 242, 'e9edf2', '10171f')
        ui.key('f2')
        def picker_visible(frame):
            return any(runtime['caption_at'](frame, 'Open file', x, y)
                       for x, y in ((200, 204), (328, 324), (328, 320)))

        ui.wait('file picker', picker_visible)
        ui.key('esc')
        ui.wait('cancelled file picker closes', lambda frame: not picker_visible(frame))
        ui.key('f2')
        ui.wait('file picker opens again after cancellation', picker_visible)
        open_root_file('RAW.AVI')
        ui.wait('uncompressed frame and row order', lambda frame:
                pixel(frame, [(512, 268), (512, 496)]) == ((255, 0, 0), (0, 255, 0)))
        play_button('original pause bitmap', 'pausebtn.raw')
        ui.key('spc')
        play_button('original play bitmap while paused', 'playbtn.raw')

        def full(frame):
            return pixel(frame, [(70, 90), (920, 690), (150, 0)]) == (
                (255, 0, 0), (0, 255, 0), (0, 0, 0))

        ui.key('ret')
        ui.wait('Enter presents aspect-correct fullscreen', full)
        middle_click()
        play_button('middle mouse returns to the window', 'playbtn.raw')
        ui.move(510, 330)
        middle_click()
        ui.wait('middle mouse enters fullscreen', full)
        ui.key('esc')
        ui.move(900, 610)
        play_button('Escape restores paused window', 'playbtn.raw')

        ui.move(230, 552)
        runtime['monitor'](ui.art, 'mouse_button 1')
        ui.move(818, 552)
        ui.wait('held progress drag previews a later frame', lambda frame:
                pixel(frame, [(512, 268)]) == ((0, 0, 255),))
        ui.move(170, 552)
        ui.wait('progress drag clamps outside the client', lambda frame:
                pixel(frame, [(512, 268)]) == ((255, 0, 0),))
        runtime['monitor'](ui.art, 'mouse_button 0')
        play_button('drag preserves the paused state', 'playbtn.raw')

        ui.key('right')
        ui.wait('seek into a later frame', lambda frame: pixel(frame, [(512, 268)]) == ((0, 0, 255),))
        media_hid.key(ui, 'audiostop')
        ui.wait('media stop rewinds', lambda frame: pixel(frame, [(512, 268)]) == ((255, 0, 0),))
        play_button('media stop pauses', 'playbtn.raw')
        media_hid.key(ui, 'audioplay')
        play_button('media play starts playback', 'pausebtn.raw')
        media_hid.key(ui, 'audioplay')
        play_button('media play pauses playback', 'playbtn.raw')
        ui.key('right')
        ui.key('left')
        ui.wait('seek back', lambda frame: pixel(frame, [(512, 268)]) == ((255, 0, 0),))
        ui.key('spc')
        ui.wait('playback clock advances the video',
                lambda frame: pixel(frame, [(512, 268)]) == ((0, 0, 255),))
        ui.click(480, 579)
        ui.move(900, 610)
        ui.wait('original stop button rewinds', lambda frame: pixel(frame, [(512, 268)]) == ((255, 0, 0),))
        play_button('original stop button pauses', 'playbtn.raw')
        ui.key('esc')

        def files_open(name):
            ui.launch_files()
            ui.wait('Files root', lambda frame: any(
                matches(frame, '/', x, y, 'ade8f4', '182532')
                for x, y in ((204, 232), (332, 352), (332, 348))))
            open_root_file(name)

        files_open('MOTION.AVI')
        ui.wait('AVI association and MJPEG decoding',
                lambda frame: all(abs(actual-expected) <= 3 for actual, expected in
                                  zip(pixel(frame, [(512, 268)])[0], (32, 160, 224))))
        ui.wait('32 kHz AVI audio resampled to 48 kHz', lambda _: heard_pcm(output, 440))
        ui.key('esc')
        ui.key('esc')
        files_open('PACKED.AVI')
        ui.wait('packed UYVY image', lambda frame:
                all(abs(a-b) <= 3 for value, color in
                    zip(pixel(frame, [(300, 268), (315, 268)]), ((255, 0, 0), (0, 255, 0)))
                    for a, b in zip(value, color)))
        ui.wait('AVI Layer III audio across packet boundaries', lambda _: heard_pcm(output, 523))
        after = max(0, (output.stat().st_size-44)//4) + 4800
        ui.key('right')
        ui.wait('Layer III remains audible after seeking', lambda _: heard_pcm(output, 523, after))
        ui.key('esc')
        ui.key('esc')
        files_open('PLANAR.AVI')
        ui.wait('NV12 color planes', lambda frame:
                all(abs(a-b) <= 3 for value, color in
                    zip(pixel(frame, [(512, 268), (512, 496)]), ((255, 0, 0), (0, 255, 0)))
                    for a, b in zip(value, color)))
        ui.key('esc')
        ui.key('esc')
        for name, codec in (('ALAW.AVI', 6), ('MULAW.AVI', 7)):
            before = max(0, (output.stat().st_size-44)//4)
            files_open(name)
            ui.wait(f'{name} decodes both G.711 channels',
                    lambda _: heard_g711(output, codec, (400, 600), before))
            ui.key('spc')
            ui.click(390, 552)  # seek to the frame at two seconds
            after = max(0, (output.stat().st_size-44)//4)+2400
            ui.key('spc')
            ui.wait(f'{name} G.711 audio seeks across RIFF packets',
                    lambda _: heard_g711(output, codec, (800, 1000), after))
            ui.key('esc')
            ui.key('esc')
        files_open('BROKEN.AVI')
        text('truncated RIFF rejected', 'Unsupported or damaged AVI.', 210, 267, 'acbccd', '10171f')
    print('PASS: AVI RGB, YUV, MJPEG, PCM, G.711, Layer III, seek, fullscreen and error handling')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-fplay.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
