#!/usr/bin/env python3
"""Drive the native Pixie folder player and inspect recorded playback."""

import argparse
import array
import io
import math
from pathlib import Path
import runpy
import struct
import tempfile
import time
import wave

from PIL import Image

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
volume = runpy.run_path(str(HERE / 'check-volume.py'))
ac97snd = runpy.run_path(str(HERE / 'check-ac97snd.py'))
root = volume['root']
rgb_match = ac97snd['mp3info']['matches']
fat = runpy.run_path(str(root / 'tests/stage2-fs/fat32_model.py'))
runtime = volume['desktop']['runtime']


# Exercise long UTF-8 readdir, hidden player launch and playlist storage.
LONG_TRACK = 'Alpha ' + 'я' * 132 + '.wav'


def prepare(work):
    builder = runpy.run_path(str(root / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, root / 'user/desktop-manifest.json')
    for name, hz in [('Alpha.wav', 440), ('Beta.wav', 660), ('Gamma.wav', 880)]:
        path = work / name
        samples = array.array('h', (round(12000 * math.sin(2 * math.pi * hz * i / 48000))
                                    for i in range(96000)))
        with wave.open(str(path), 'wb') as output:
            output.setparams((1, 2, 48000, 0, 'NONE', ''))
            output.writeframes(samples.tobytes())
        guest_name = LONG_TRACK if name == 'Alpha.wav' else name
        files[f'/Music/{guest_name}'] = path
    notes = work / 'Skip.txt'
    notes.write_text('This file should not appear in the music list.\n')
    files['/Music/Skip.txt'] = notes
    # Use the folder mode without starting a decoder. These short files
    # exercise playlist navigation independently of WAV playback timing.
    for i in range(40):
        files[f'/Scroll/Track{i:02}.wav'] = notes
    config = work / 'pixie.ini'
    config.write_text('[Pixie]\nlast_folder=\ncompact=0\n')
    files['/SETTINGS/PIXIE.INI'] = config
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](
        manifest=files, writable_paths=('/Music/Gamma.wav', '/SETTINGS/PIXIE.INI'))[0])
    return disk


def playback_order(recording):
    payload = bytearray(recording.read_bytes())
    if payload[:8] == b'RIFF\0\0\0\0' and payload[36:44] == b'data\0\0\0\0':
        struct.pack_into('<I', payload, 4, len(payload) - 8)
        struct.pack_into('<I', payload, 40, len(payload) - 44)
    with wave.open(io.BytesIO(payload), 'rb') as stream:
        assert stream.getframerate() == 48000 and stream.getsampwidth() == 2
        samples = array.array('h', stream.readframes(stream.getnframes()))[::stream.getnchannels()]
    heard = []
    for offset in range(0, len(samples) - 4800, 2400):
        window = samples[offset:offset+4800]
        if max(window) - min(window) < 500:
            continue
        crossings = [i for i in range(1, len(window)) if window[i - 1] <= 0 < window[i]]
        if len(crossings) < 2:
            continue
        hz = (len(crossings) - 1) * 48000 / (crossings[-1] - crossings[0])
        for tone in (440, 660, 880):
            if abs(hz - tone) < 2 and (not heard or heard[-1] != tone):
                heard.append(tone)
    assert heard[:2] == [660, 440], heard


def check(bin_dir):
    with Image.open(root / 'user/pixie/pixieskn.png') as source:
        skin = source.convert('RGB')
    with tempfile.TemporaryDirectory(prefix='k64-pixie-') as directory:
        work = Path(directory)
        disk = prepare(work)
        recording = work / 'playback.wav'
        with volume['machine'](work / 'qemu', bin_dir, disk, recording) as ui:
            def check_text(x, y, value, fg, bg, rows=16):
                ink, back = bytes.fromhex(fg), bytes.fromhex(bg)
                if rows == 16:
                    ui.wait(value, lambda frame: rgb_match(frame, x, y, value, ink, back))
                    return
                glyphs = runtime['glyph_line'](value, ink, back)
                width = len(value) * 8 * 3
                start = (y * 1024 + x) * 3
                ui.wait(value, lambda frame: all(
                    frame[start+i*3072:start+i*3072+width] == glyphs[i*width:(i+1)*width]
                    for i in range(rows)))

            def check_skin(label, x, y, crop):
                piece = skin.crop(crop)
                payload = piece.tobytes()
                width = piece.width * 3
                start = (y * 1024 + x) * 3
                ui.wait(label, lambda frame: all(
                    frame[start+i*3072:start+i*3072+width] == payload[i*width:(i+1)*width]
                    for i in range(piece.height)))

            def drag(x, y, destination_x, destination_y):
                ui.move(x, y)
                runtime['monitor'](ui.art, 'mouse_button 1')
                time.sleep(.2)
                ui.move(destination_x, destination_y)
                time.sleep(.15)
                runtime['monitor'](ui.art, 'mouse_button 0')
                ui.move(520, 440)

            ui.menu(4, 0)
            check_text(108, 137, 'Open an MP3, WAV or XM file', 'adaead', '242424')
            check_skin('original transport bitmap', 107, 160, (7, 46, 127, 67))
            ui.key('f1')
            check_text(215, 238, 'Pixie Player v2.95 Final', 'f5efb3', '242424')
            def about_closed():
                ui.wait('dismiss Pixie help', lambda frame: not rgb_match(
                    frame, 215, 238, 'Pixie Player v2.95 Final',
                    bytes.fromhex('f5efb3'), bytes.fromhex('242424')))
            ui.key('esc')
            about_closed()
            ui.move(156, 147)
            runtime['monitor'](ui.art, 'mouse_button 2')
            time.sleep(.15)
            runtime['monitor'](ui.art, 'mouse_button 0')
            check_text(162, 444, 'Shift+Delete Delete file', 'adaead', '242424')
            ui.click(418, 610)
            about_closed()
            ui.move(520, 440)
            ui.key('esc')
            ac97snd['run_command'](ui, 'pixie /scroll')
            check_text(120, 189, 'Track00', 'adaead', '434343', rows=15)
            ui.key('pgdn')
            check_text(120, 504, 'Track22', 'adaead', '434343', rows=15)
            ui.key('pgup')
            check_text(120, 189, 'Track00', 'adaead', '434343', rows=15)
            drag(417, 209, 417, 487)
            check_text(120, 189, 'Track18', 'adaead', '313031', rows=15)
            check_text(120, 504, 'Track39', 'adaead', '313031', rows=15)
            drag(417, 369, 417, 189)
            check_text(120, 189, 'Track00', 'adaead', '434343', rows=15)
            ui.key('esc')
            ac97snd['run_command'](ui, 'pixie /music/beta.wav')
            check_text(108, 137, 'Beta', '17a2cc', '242424')
            check_text(120, 204, 'Alpha', 'adaead', '313031', rows=15)
            check_text(108, 137, 'Alpha', '17a2cc', '242424')
            time.sleep(.5)  # capture a sample after the next child starts producing PCM
            ui.key('p')
            check_skin('stopped transport bitmap', 107, 160, (7, 46, 127, 67))
            ui.key('end')
            ui.key('delete')
            ui.key('end')
            ui.key('shift-delete')
            check_text(108, 221, 'Delete file? Enter / Esc', 'adaead', '121212')
            ui.key('esc')
            drag(150, 101, 210, 141)
            check_text(168, 158, 'music', 'eeeeee', '242424')
            ui.click(410, 162)
            ui.move(520, 440)
            check_skin('compact bitmap at default position', 896, 709, (321, 0, 447, 31))
            drag(902, 720, 842, 670)
            check_skin('compact grip drag', 836, 659, (321, 0, 447, 31))
            drag(855, 645, 825, 625)
            check_skin('compact bitmap after drag', 806, 639, (321, 0, 447, 31))
            ui.key('esc')
            ac97snd['run_command'](ui, 'pixie')
            check_skin('restored compact position', 806, 639, (321, 0, 447, 31))
            ui.click(921, 662)
            ui.move(520, 440)
            check_text(168, 158, 'music', 'eeeeee', '242424')
            check_text(180, 259, 'Gamma', 'adaead', '313031', rows=15)
            ui.key('end')
            ui.key('shift-delete')
            check_text(168, 276, 'Delete file? Enter / Esc', 'adaead', '121212')
            ui.key('ret')
            check_text(168, 261, 'Volume 05/10', 'adaead', '121212')
            ui.key('esc')
            ac97snd['run_command'](ui, 'open /music/beta.wav')
            check_text(168, 177, 'Beta', '17a2cc', '242424')
            ui.key('esc')
        contents = fat['Fat32'](disk.read_bytes(), long_names=True)
        config = contents.read('/SETTINGS/PIXIE.INI').decode()
        assert 'win_x_normal=160\nwin_y_normal=130\n' in config, config
        assert 'win_x_small=806\nwin_y_small=615\n' in config, config
        assert contents.read('/Music/' + LONG_TRACK) and contents.read('/Music/Beta.wav')
        try:
            contents.read('/Music/Gamma.wav')
        except fat['Fat32Error']:
            pass
        else:
            raise AssertionError('confirmed deletion did not remove Gamma.wav')
        playback_order(recording)
    print('PASS Pixie help, list scrolling, skin dragging, independent saved window positions, WAV association, folder playback and confirmed deletion')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', required=True, type=Path)
    options = parser.parse_args()
    check(options.bin_dir.resolve())
