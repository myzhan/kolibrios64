#!/usr/bin/env python3
"""Check QuickTime sample tables, variable frame timing and edited PCM."""
import argparse
import io
import math
from pathlib import Path
import runpy
import struct
import tempfile

from PIL import Image

HERE = Path(__file__).resolve().parent
fplay = runpy.run_path(str(HERE / 'check-fplay.py'))
ROOT = fplay['ROOT']
BUILDER = fplay['BUILDER']
VOLUME = fplay['volume']


def box(tag, data, extended=False):
    if extended:
        return struct.pack('>I4sQ', 1, tag, len(data)+16) + data
    return struct.pack('>I4s', len(data)+8, tag) + data


def full(tag, *values):
    return box(tag, struct.pack('>' + 'I'*(len(values)+1), 0, *values))


def make_movie(bad_offset=False):
    def jpeg(color):
        stream = io.BytesIO()
        Image.new('RGB', (64, 48), color).save(stream, format='JPEG', quality=95)
        return stream.getvalue()

    video = tuple(jpeg(color) for color in ((255, 0, 0), (0, 255, 0), (0, 0, 255), (0, 0, 255)))
    samples = 32000
    audio = b''.join(struct.pack('>h', round(10000*math.sin(2*math.pi*(520 if i < samples else 740)*i/samples)))
                     for i in range(4*samples))
    ftyp = box(b'ftyp', b'qt  ' + bytes(4) + b'qt  ')
    start = len(ftyp)+16
    video_offsets = (1 if bad_offset else start, start+len(video[0])+len(video[1]),
                     start+sum(map(len, video[:3])))
    audio_start = start + sum(map(len, video))
    audio_offsets = tuple(audio_start + i*samples*2 for i in range(4))

    video_entry = bytearray(78)
    struct.pack_into('>H', video_entry, 6, 1)
    struct.pack_into('>HH', video_entry, 24, 64, 48)
    struct.pack_into('>H', video_entry, 74, 24)
    audio_entry = struct.pack('>6sHIIHHHHI', bytes(6), 1, 0, 0, 1, 16, 0, 0, samples<<16)
    video_tables = (box(b'stsd', struct.pack('>II', 0, 1) + box(b'jpeg', video_entry)) +
                    full(b'stsz', 0, len(video), *map(len, video)) +
                    full(b'stsc', 2, 1, 2, 1, 2, 1, 1) +
                    full(b'stts', 4, 1, 2000, 1, 1000, 1, 6000, 1, 1000) +
                    box(b'co64', struct.pack('>II3Q', 0, 3, *video_offsets)))
    audio_tables = (box(b'stsd', struct.pack('>II', 0, 1) + box(b'twos', audio_entry)) +
                    full(b'stsz', 2, 4*samples) + full(b'stsc', 1, 1, samples, 1) +
                    full(b'stco', len(audio_offsets), *audio_offsets))

    def track(kind, rate, tables, edit=b''):
        reference = box(b'dinf', box(b'dref', struct.pack('>II', 0, 1) + box(b'url ', b'\0\0\0\1')))
        header = full(b'mdhd', 0, 0, rate, rate*10)
        handler = box(b'hdlr', bytes(8) + kind)
        return box(b'trak', edit + box(b'mdia', header + handler + box(b'minf', reference + box(b'stbl', tables))))

    video_track = track(b'vide', 1000, video_tables)
    audio_track = track(b'soun', samples, audio_tables, box(b'edts', full(b'elst', 1, 3000, samples, 65536)))
    moov = box(b'moov', full(b'mvhd', 0, 0, 1000, 10000) + video_track + audio_track)
    return ftyp + box(b'mdat', b''.join(video)+audio, extended=True) + moov


def check(work, bin_dir):
    manifest = fplay['fixture_manifest'](BUILDER, ROOT / 'user/desktop-manifest.json')
    for name, movie in [('TIMING.MOV', make_movie()), ('BAD.MOV', make_movie(bad_offset=True))]:
        path = work / name
        path.write_bytes(movie)
        manifest['/' + name] = path
    disk = work / 'desktop.img'
    disk.write_bytes(BUILDER['build_image'](manifest=manifest)[0])
    audio = work / 'playback.wav'
    pixel = VOLUME['desktop']['pixels']
    with VOLUME['machine'](work / 'guest', bin_dir, disk, audio) as ui:
        def files_open(name):
            ui.click(34, 28)
            ui.click(34, 28)
            ink = fplay['runtime']['glyph_line']('/', bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
            ui.wait('Files root', lambda frame: any(all(
                frame[(1024*(y+row)+x)*3:(1024*(y+row)+x)*3+24] == ink[row*24:(row+1)*24]
                for row in range(16)) for x, y in ((204, 232), (332, 352), (332, 348))))
            index = next(i for i, entry in enumerate(fplay['Fat32'](disk.read_bytes()).root()) if entry.name == name)
            for _ in range(index//11):
                ui.key('right')
            for _ in range(index%11):
                ui.key('down')
            ui.key('ret')

        def color(label, expected):
            ui.wait(label, lambda frame: all(abs(a-b) <= 3 for a, b in
                                             zip(pixel(frame, [(512, 268)])[0], expected)))

        files_open('TIMING.MOV')
        color('first QuickTime sample from Files association', (255, 0, 0))
        ui.wait('edited big-endian PCM starts after the trimmed tone',
                lambda _: fplay['heard_pcm'](audio, 740))
        assert not fplay['heard_pcm'](audio, 520)
        ui.key('spc')
        ui.click(512, 552)  # halfway in time is frame three, not frame two
        color('progress bar uses QuickTime timestamps', (0, 0, 255))
        ui.key('esc')
        ui.key('esc')
        files_open('BAD.MOV')
        text = 'Unsupported or damaged MOV/MP4.'
        glyphs = fplay['runtime']['glyph_line'](text, bytes.fromhex('acbccd'), bytes.fromhex('10171f'))
        width = len(text)*24
        start = 3*(267*1024+210)
        ui.wait('sample offset outside mdat is rejected', lambda frame: all(
            frame[start+row*3072:start+row*3072+width] == glyphs[row*width:(row+1)*width]
            for row in range(16)))
    print('PASS: MOV association, co64 offsets and sample tables, variable-time seek, PCM edit and invalid offsets')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-mov.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
