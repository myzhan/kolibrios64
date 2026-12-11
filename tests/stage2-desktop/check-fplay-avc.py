#!/usr/bin/env python3
"""Check a Baseline MP4 with cropped frames, P slices and three sync samples."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
fplay = runpy.run_path(str(HERE / 'check-fplay.py'))
ROOT = fplay['ROOT']
BUILDER = fplay['BUILDER']
VOLUME = fplay['volume']


def check(work, bin_dir):
    manifest = fplay['fixture_manifest'](BUILDER, ROOT / 'user/desktop-manifest.json')
    clip = HERE / 'fixtures/fplay-baseline.mp4'
    manifest['/BASELINE.MP4'] = clip
    audio_movies = (
        ('AVCAAC.MP4', 'fplay-baseline-aac.mp4', 'AAC-LC'),
        ('AVCHE.MP4', 'fplay-heaac.mp4', 'HE-AAC'),
        ('AVCHEV2.MP4', 'fplay-heav2.mp4', 'HE-AAC v2'),
    )
    manifest['/AAC960.MP4'] = HERE / 'fixtures/fplay-aac960.mp4'
    surround_movies = (('AAC51.MP4', 'fplay-aac51.mp4', '5.1 PCE'),
                       ('AAC71.MP4', 'fplay-aac71.mp4', '7.1'))
    for name, fixture, _ in surround_movies:
        manifest['/' + name] = HERE / 'fixtures' / fixture
    for name, fixture, _ in audio_movies:
        manifest['/' + name] = HERE / 'fixtures' / fixture
    data = bytearray(clip.read_bytes())
    first_sync = data.index(b'stss')+12
    data[first_sync:first_sync+4] = bytes(4)
    malformed = work / 'BADSYNC.MP4'
    malformed.write_bytes(data)
    manifest['/BADSYNC.MP4'] = malformed
    disk = work / 'desktop.img'
    disk.write_bytes(BUILDER['build_image'](manifest=manifest)[0])
    names = [entry.name for entry in fplay['Fat32'](disk.read_bytes()).root()]
    pixel = VOLUME['desktop']['pixels']
    glyph_line = fplay['runtime']['glyph_line']

    def text(frame, value, x, y, fg, bg):
        ink = glyph_line(value, bytes.fromhex(fg), bytes.fromhex(bg))
        width = len(value)*24
        start = 3*(y*1024+x)
        return all(frame[start+row*3072:start+row*3072+width] ==
                   ink[row*width:(row+1)*width] for row in range(16))

    output = work / 'playback.wav'
    with VOLUME['machine'](work / 'guest', bin_dir, disk, output) as ui:
        def files_open(name):
            ui.click(34, 28)
            ui.click(34, 28)
            ui.wait('Files root', lambda frame: any(
                text(frame, '/', x, y, 'ade8f4', '182532')
                for x, y in ((204, 232), (332, 352), (332, 348))))
            index = names.index(name)
            for _ in range(index//11):
                ui.key('right')
            for _ in range(index%11):
                ui.key('down')
            ui.key('ret')

        def color(label, outer, center):
            ui.wait(label, lambda frame: all(
                abs(a-b) <= 5 for got, expected in
                zip(pixel(frame, [(310, 480), (512, 400), (288, 480)]), (outer, center, (0, 0, 0)))
                for a, b in zip(got, expected)))

        red, blue, yellow = (255, 0, 0), (0, 0, 255), (255, 255, 0)
        files_open('BASELINE.MP4')
        color('MP4 association and cropped IDR picture', red, red)
        color('scheduled playback of a predicted picture', red, yellow)
        ui.key('spc')
        ui.key('right')
        color('seek through final IDR to its predicted frame', blue, yellow)
        ui.click(205, 552)
        color('backward seek restarts the decoder', red, red)
        ui.click(400, 552)
        color('seek within the first group', red, yellow)
        ui.key('esc')
        ui.key('esc')
        files_open('BADSYNC.MP4')
        ui.wait('invalid sync table rejected', lambda frame:
                text(frame, 'Unsupported or damaged MOV/MP4.', 210, 267, 'acbccd', '10171f'))
        for name, _, profile in audio_movies:
            ui.key('esc')
            ui.key('esc')
            before = max(0, (output.stat().st_size-44)//4) if output.exists() else 0
            files_open(name)
            ui.wait(f'{profile} starts at the first tone',
                    lambda _: fplay['heard_pcm'](output, 523, before))
            if profile == 'HE-AAC v2':
                def stereo_output(_):
                    left = fplay['recorded_pcm'](output, before+4800)
                    right = fplay['recorded_pcm'](output, before+4800, channel=1)
                    return sum(abs(sample) for sample in left) > 1.5*sum(abs(sample) for sample in right)
                ui.wait('parametric stereo restores different channel levels', stereo_output)
            ui.key('spc')
            after = max(0, (output.stat().st_size-44)//4)+4800
            ui.click(745, 552)
            color(f'video remains visible while seeking with {profile}', blue, blue)
            ui.key('spc')
            ui.wait(f'{profile} switches to the second tone after a seek',
                    lambda _: fplay['heard_pcm'](output, 740, after))
        ui.key('esc')
        ui.key('esc')
        before = max(0, (output.stat().st_size-44)//4)+4800
        files_open('AAC960.MP4')
        ui.wait('960-sample AAC-LC submits decoded noise', lambda _:
                max(map(abs, fplay['recorded_pcm'](output, before)), default=0) > 600)
        def recording_position():
            return max(0, (output.stat().st_size-44)//4)

        def heard(frequency, channel, start):
            return fplay['heard_pcm'](output, frequency, start, channel=channel, minimum_span=600)

        def quiet_lfe(start):
            for channel in (0, 1):
                samples = fplay['recorded_pcm'](output, start, channel)[:7200]
                if len(samples) < 7200 or max(map(abs, samples)) > 250:
                    return False
            return True

        for name, _, layout in surround_movies:
            ui.key('esc')
            ui.key('esc')
            start = recording_position()+4800
            files_open(name)
            ui.wait(f'AAC {layout} center reaches both stereo channels',
                    lambda _: heard(523, 0, start) and heard(523, 1, start))
            ui.key('spc')
            ui.click(600, 552)
            start = recording_position()+4800
            ui.key('spc')
            ui.wait(f'AAC {layout} LFE-only segment stays quiet', lambda _: quiet_lfe(start))
            ui.key('spc')
            ui.click(745, 552)
            color(f'AAC {layout} seek retains video', blue, blue)
            start = recording_position()+4800
            ui.key('spc')
            ui.wait(f'AAC {layout} rear channels route to the corresponding outputs',
                    lambda _: heard(740, 0, start) and heard(997, 1, start))
            assert not heard(997, 0, start) and not heard(740, 1, start)
    print('PASS: H.264 Baseline MP4, seeking, AAC-LC, HE-AAC and 5.1/7.1 downmix')



if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-avc.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
