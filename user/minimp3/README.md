# Native minimp3

Run `minimp3 /music/song.mp3` or use F3 in the player. MP3 file associations stay unchanged. Space toggles playback, S stops, R repeats, Left and Right seek five seconds, and Up and Down adjust volume. Click the progress bar to seek.

The player scans frame headers when opening a file. It records one offset per 32 frames, warms up the bit reservoir before a seek, and trims encoder delay and padding for supported Xing/Info tags. A 16 KiB input buffer feeds the shared 48 kHz playback engine. Limits are 1,048,576 MPEG Layer III frames, files below 2 GiB and one sample rate and channel count throughout a track.

## Decoder

`/LIB/MINIMP3.K64` keeps the five exports from KolibriOS `contrib/media/minimp3/minimp3.c`. It uses the existing x64 adaptation of the same upstream header at `../ac97snd/minimp3.h`. The license is in `../ac97snd/LICENSE`. The temporary synthesis buffer lives in module memory to fit native thread stacks. Calls to decode share a lock per loaded module.

| Ordinal | Name | SysV AMD64 interface |
| --- | --- | --- |
| 0 | START | `int (void)` returning 1 |
| 1 | version | `int (void)` returning 1 |
| 2 | version_min | `int (void)` returning 0 |
| 3 | init | `mp3dec_init` |
| 4 | decode | `mp3dec_decode_frame` |

Use a separate `mp3dec_t` for each stream and an output buffer of `MINIMP3_MAX_SAMPLES_PER_FRAME` signed 16-bit samples. The decoder returns samples per channel. A null output buffer reads frame metadata only.

## Build and test

From the project root, regenerate the checked-in includes with `python3 -B user/minimp3/generate.py`. Assemble both entries using the project toolchain, then run `python3 -B tests/stage2-desktop/check-minimp3.py --bin-dir build/fasm2`.

From this directory, compare 64 seeks per track with linear PCM on the host.

```sh
clang -O2 check-seek.c -o /tmp/k64-check-seek
/tmp/k64-check-seek
```

The synthetic stereo VBR and mono CBR fixtures were generated with FFmpeg.

```sh
ffmpeg -f lavfi -i "aevalsrc=0.55*sin(2*PI*(440+440*gte(t\,2))*t)|0.45*sin(2*PI*(660+440*gte(t\,2))*t):s=44100:d=4" -c:a libmp3lame -q:a 4 stereo.mp3
ffmpeg -f lavfi -i "sine=frequency=600:sample_rate=24000:duration=1" -af volume=4 -c:a libmp3lame -b:a 48k mono.mp3
```
