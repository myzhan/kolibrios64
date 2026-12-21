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


def compact_sizes(bits, sizes, truncated=False):
    if bits == 4:
        packed = bytes(sizes[i] << 4 | (sizes[i+1] if i+1 < len(sizes) else 0)
                       for i in range(0, len(sizes), 2))
    elif bits == 8:
        packed = bytes(sizes)
    else:
        packed = struct.pack(f'>{len(sizes)}H', *sizes)
    return box(b'stz2', struct.pack('>III', 0, bits, len(sizes)) +
               (packed[:-1] if truncated else packed))


def make_movie(bad_offset=False, compact_pcm=0, truncated=False, g711=0):
    def jpeg(color):
        stream = io.BytesIO()
        Image.new('RGB', (64, 48), color).save(stream, format='JPEG', quality=95)
        return stream.getvalue()

    video = tuple(jpeg(color) for color in ((255, 0, 0), (0, 255, 0), (0, 0, 255), (0, 0, 255)))
    if g711:
        samples = 8000
        audio = fplay['g711_samples'](g711, ((200, 300), (400, 600), (400, 600), (800, 1000)))
        audio_tag = b'alaw' if g711 == 6 else b'ulaw'
        channels = 2
    else:
        samples = 32000
        audio = b''.join(struct.pack('>h', round(10000*math.sin(2*math.pi*(520 if i < samples else 740)*i/samples)))
                         for i in range(4*samples))
        audio_tag = b'twos'
        channels = 1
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
    version = int(g711 == 7)
    audio_entry = struct.pack('>6sHIIHHHHI', bytes(6), 1, version<<16, 0, channels, 16,
                              0, 0, samples<<16)
    if version:
        audio_entry += struct.pack('>IIII', 1, 1, channels, 2)
    video_sizes = tuple(map(len, video))
    video_sizes_box = (compact_sizes(16, video_sizes, truncated) if compact_pcm else
                       full(b'stsz', 0, len(video), *video_sizes))
    video_tables = (box(b'stsd', struct.pack('>II', 0, 1) + box(b'jpeg', video_entry)) +
                    video_sizes_box +
                    full(b'stsc', 2, 1, 2, 1, 2, 1, 1) +
                    full(b'stts', 4, 1, 2000, 1, 1000, 1, 6000, 1, 1000) +
                    box(b'co64', struct.pack('>II3Q', 0, 3, *video_offsets)))
    # Chunk four uses an odd number of compact entries and the same PCM bytes.
    if compact_pcm == 4:
        per_chunk = samples//2
        sizes = [4]*(4*per_chunk-1) + [3, 1]
        audio_sizes = compact_sizes(4, sizes)
        audio_chunks = full(b'stsc', 2, 1, per_chunk, 1, 4, per_chunk+1, 1)
    else:
        audio_sizes = (compact_sizes(8, [2]*(4*samples)) if compact_pcm else
                       full(b'stsz', 2, 4*samples))
        audio_chunks = full(b'stsc', 1, 1, samples, 1)
    audio_tables = (box(b'stsd', struct.pack('>II', 0, 1) + box(audio_tag, audio_entry)) +
                    audio_sizes + audio_chunks +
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
    fplay['capture_at_unity'](work, manifest)
    movies = (
        ('TIMING.MOV', make_movie()),
        ('COMPACT4.MOV', make_movie(compact_pcm=4)),
        ('COMPACT8.MOV', make_movie(compact_pcm=8)),
        ('ALAW.MOV', make_movie(g711=6)),
        ('MULAW.MOV', make_movie(g711=7)),
        ('BAD.MOV', make_movie(bad_offset=True)),
        ('SHORT.MOV', make_movie(compact_pcm=4, truncated=True)),
    )
    for name, movie in movies:
        path = work / name
        path.write_bytes(movie)
        manifest['/' + name] = path
    disk = work / 'desktop.img'
    # Preserve the desktop volume's free space as the movie corpus grows.
    extra = sum(len(movie) for _, movie in movies)
    size = BUILDER['DEFAULT_SIZE_MIB'] + (extra + 1048575) // 1048576
    disk.write_bytes(BUILDER['build_image'](size, manifest=manifest)[0])
    audio = work / 'playback.wav'
    pixel = VOLUME['desktop']['pixels']
    with VOLUME['machine'](work / 'guest', bin_dir, disk, audio) as ui:
        def files_open(name):
            ui.launch_files()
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

        for name in ('TIMING.MOV', 'COMPACT4.MOV', 'COMPACT8.MOV'):
            before = max(0, (audio.stat().st_size-44)//4) if audio.exists() else 0
            files_open(name)
            color(f'{name} first frame from Files association', (255, 0, 0))
            ui.wait(f'{name} edited PCM starts after the trimmed tone',
                    lambda _: fplay['heard_pcm'](audio, 740, before))
            assert not fplay['heard_pcm'](audio, 520, before)
            ui.key('spc')
            ui.click(512, 552)  # halfway in time is frame three
            color(f'{name} progress bar uses QuickTime timestamps', (0, 0, 255))
            ui.key('esc')
            ui.key('esc')
        for name, codec in (('ALAW.MOV', 6), ('MULAW.MOV', 7)):
            before = max(0, (audio.stat().st_size-44)//4)
            files_open(name)
            color(f'{name} initial frame', (255, 0, 0))
            ui.wait(f'{name} G.711 playback follows the track edit',
                    lambda _: fplay['heard_g711'](audio, codec, (400, 600), before))
            assert not fplay['heard_pcm'](audio, 200, before)
            ui.key('spc')
            ui.click(390, 552)  # two seconds into the presentation, three in the source
            color(f'{name} seek follows movie timestamps', (0, 255, 0))
            after = max(0, (audio.stat().st_size-44)//4)+2400
            ui.key('spc')
            ui.wait(f'{name} G.711 audio seeks to later channel tones',
                    lambda _: fplay['heard_g711'](audio, codec, (800, 1000), after))
            ui.key('esc')
            ui.key('esc')
        text = 'Unsupported or damaged MOV/MP4.'
        glyphs = fplay['runtime']['glyph_line'](text, bytes.fromhex('acbccd'), bytes.fromhex('10171f'))
        width = len(text)*24
        start = 3*(267*1024+210)
        for name in ('BAD.MOV', 'SHORT.MOV'):
            files_open(name)
            ui.wait(f'{name} invalid sample table is rejected', lambda frame: all(
                frame[start+row*3072:start+row*3072+width] == glyphs[row*width:(row+1)*width]
                for row in range(16)))
            ui.key('esc')
            ui.key('esc')
    print('PASS: MOV variable-time seek, PCM and G.711 edits, compact sample sizes and invalid tables')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-mov.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
