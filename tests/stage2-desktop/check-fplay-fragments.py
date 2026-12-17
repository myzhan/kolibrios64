#!/usr/bin/env python3
"""Play real fragmented MP4 files with different fragment addressing rules."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

HERE = Path(__file__).resolve().parent
fplay = runpy.run_path(str(HERE / 'check-fplay.py'))
ROOT = fplay['ROOT']
BUILDER = fplay['BUILDER']
VOLUME = fplay['volume']


def check(work, bin_dir):
    manifest = fplay['fixture_manifest'](BUILDER, ROOT / 'user/desktop-manifest.json')
    variants = [('RELATIVE.MP4', 'relative'), ('ABSOLUTE.MP4', 'absolute'), ('HYBRID.MP4', 'hybrid')]
    for name, fixture in variants:
        manifest['/' + name] = HERE / 'fixtures' / f'fplay-fmp4-{fixture}.mp4'
    # Keep all media offsets stable when compacting the leading AAC table.
    hybrid = bytearray(manifest['/HYBRID.MP4'].read_bytes())
    table = hybrid.rindex(b'stsz') - 4
    length, _, flags, fixed, count = struct.unpack_from('>I4sIII', hybrid, table)
    assert flags == fixed == 0 and count == 64 and length == 20 + count*4
    sizes = struct.unpack_from(f'>{count}I', hybrid, table+20)
    compact_length = 20 + count*2
    hybrid[table:table+length] = (
        struct.pack('>I4sIII', compact_length, b'stz2', 0, 16, count) +
        struct.pack(f'>{count}H', *sizes) +
        struct.pack('>I4s', length-compact_length, b'free') + bytes(length-compact_length-8)
    )
    compact = work / 'COMPACT.MP4'
    compact.write_bytes(hybrid)
    manifest['/COMPACT.MP4'] = compact
    variants.append(('COMPACT.MP4', 'compact hybrid'))
    data = bytearray(manifest['/RELATIVE.MP4'].read_bytes())
    first_run = data.index(b'trun')
    assert int.from_bytes(data[first_run+4:first_run+8], 'big') & 1
    struct.pack_into('>i', data, first_run+12, -0x80000000)
    broken = work / 'OUTSIDE.MP4'
    broken.write_bytes(data)
    manifest['/OUTSIDE.MP4'] = broken
    disk = work / 'desktop.img'
    disk.write_bytes(BUILDER['build_image'](manifest=manifest)[0])
    names = [entry.name for entry in fplay['Fat32'](disk.read_bytes()).root()]
    pixels = VOLUME['desktop']['pixels']
    glyphs = fplay['runtime']['glyph_line']
    output = work / 'playback.wav'

    def shows_text(frame, value, x, y, fg, bg):
        expected = glyphs(value, bytes.fromhex(fg), bytes.fromhex(bg))
        width = len(value)*24
        start = 3*(y*1024+x)
        return all(frame[start+row*3072:start+row*3072+width] ==
                   expected[row*width:(row+1)*width] for row in range(16))

    def recording_position():
        return max(0, (output.stat().st_size-44)//4) if output.exists() else 0

    with VOLUME['machine'](work / 'guest', bin_dir, disk, output) as ui:
        def files_open(name):
            ui.launch_files()
            ui.wait('Files root', lambda frame: any(
                shows_text(frame, '/', x, y, 'ade8f4', '182532')
                for x, y in ((204, 232), (332, 352), (332, 348))))
            index = names.index(name)
            for _ in range(index//11):
                ui.key('right')
            for _ in range(index%11):
                ui.key('down')
            ui.key('ret')

        def color(label, expected):
            ui.wait(label, lambda frame: all(abs(a-b) <= 5 for a, b in
                    zip(pixels(frame, [(310, 480)])[0], expected)))

        red, blue = (255, 0, 0), (0, 0, 255)
        for name, variant in variants:
            before = recording_position()
            files_open(name)
            color(f'{variant} fragment decodes the first frame', red)
            ui.wait(f'{variant} fragment decodes the first AAC tone',
                    lambda _: fplay['heard_pcm'](output, 523, before))
            ui.key('spc')
            ui.click(745, 552)
            color(f'{variant} fragment seeks to a later keyframe', blue)
            after = recording_position()+4800
            ui.key('spc')
            ui.wait(f'{variant} fragment decodes audio after seek',
                    lambda _: fplay['heard_pcm'](output, 740, after))
            ui.key('spc')
            ui.click(210, 552)
            color(f'{variant} backward seek decodes the first keyframe again', red)
            ui.key('esc')
            ui.key('esc')

        files_open('OUTSIDE.MP4')
        ui.wait('negative fragment offset before the file is rejected', lambda frame:
                shows_text(frame, 'Unsupported or damaged MOV/MP4.', 210, 267, 'acbccd', '10171f'))
    print('PASS: fragmented MP4 relative and absolute bases, standard and compact hybrid sample tables, audio/video seek, invalid offset')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-fmp4.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
