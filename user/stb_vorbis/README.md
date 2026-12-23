# Ogg player and native Vorbis decoder

Run `vorbis /music/song.ogg` or press **F3** in the player. The first Ogg packet selects either STB_VORBIS.K64 or DR_FLAC.K64 regardless of the extension. Space pauses and resumes playback. S stops, R repeats, Left and Right seek five seconds, and Up and Down adjust system volume. Click the progress bar to seek.

The player shares the FLAC window, controls, downmix and 48 kHz output code. It buffers 16 KiB of compressed input and uses an 8 MiB Vorbis workspace. It supports seekable files below 2 GiB with up to eight channels and a known duration. The original stb_vorbis 1.19 limits apply, including 32-bit sample offsets, a single logical stream and no Vorbis floor 0. Opus is unsupported.

## Library

The source is adapted from KolibriOS `contrib/media/stb_vorbis`. The K64 port uses buffered callbacks, 8-byte aligned allocation, an integer codebook root calculation and x87 math. The original license is in `stb_vorbis.c`.

Use the SysV AMD64 ABI and a separate aligned `stb_vorbis_alloc` workspace for each decoder. Keep that memory, the input and the library alive until `close`. See `stream.h` and `check-push.c` for both input models.

| Ordinal | Export | C interface |
| --- | --- | --- |
| 0 | lib_init | `int (void)` returning 1 |
| 1 | version | Pointer to `0x00010001` (32-bit) |
| 2–4 | pushdata_open, pushdata_decode, pushdata_flush | `stb_vorbis_open_pushdata`, `stb_vorbis_decode_frame_pushdata`, `stb_vorbis_flush_pushdata` |
| 5 | convert_channels_short_interleaved | Original float planar to signed 16-bit interleaved converter |
| 6 | open_file_section | `stb_vorbis_open_file_section` using `vorbis_io.h` and close flag zero |
| 7–13 | open_memory, close, get_info, get_error, get_samples_short_interleaved, seek, stream_length_in_samples | Corresponding `stb_vorbis_*` functions |

## Build and checks

Regenerate both players after changing shared C code. Assemble the checked-in includes with the project toolchain.

```sh
python3 -B user/dr_flac/generate.py
python3 -B user/stb_vorbis/generate.py
python3 -B tests/stage2-desktop/check-vorbis.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-flac.py --bin-dir build/fasm2
```

Check the original push interface on the host from this directory.

```sh
clang -O2 -ffreestanding library.c check-push.c -lm -o /tmp/k64-check-push
/tmp/k64-check-push < stereo.ogg
```

The checked-in stereo fixture was synthesized with FFmpeg.

```sh
ffmpeg -f lavfi -i "aevalsrc=0.55*sin(2*PI*440*t)|0.45*sin(2*PI*660*t):s=44100:d=4" -strict experimental -c:a vorbis stereo.ogg
```
