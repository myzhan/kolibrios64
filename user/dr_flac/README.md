# Native FLAC

Run `flac /music/song.flac` or open `flac` and press **F3**. The picker accepts FLAC and Ogg FLAC. Space toggles playback, S stops, R repeats, Left and Right seek five seconds, and Up and Down adjust system volume. Click the progress bar to seek within tracks of known length.

## Decoder ABI

`/LIB/DR_FLAC.K64` uses the SysV AMD64 ABI. Include `dr_flac.h` with `DR_FLAC_NO_STDIO` and `DR_FLAC_NO_SIMD` to get the types. The checked-in header is David Reid's original v0.12.13 from `contrib/media/dr_flac`. Its license is at the end of the header.

| Ordinal | Export | Type |
| --- | --- | --- |
| 0 | lib_init | `int (void)`, returns 1 |
| 1 | version | address of a 32-bit value, `0x00010001` |
| 2 | close | `drflac_close` |
| 3 | open | `drflac_open` |
| 4 | open_relaxed | `drflac_open_relaxed` |
| 5 | read_pcm_frames_s16 | `drflac_read_pcm_frames_s16` |
| 6 | seek_to_pcm_frame | `drflac_seek_to_pcm_frame` |

Keep the module and callbacks alive until all decoders are closed. Pass null allocation callbacks to use native private blocks. Reads return interleaved signed 16-bit PCM at the source sample rate. Allocate at least `requested_frames * decoder->channels` samples. See `player.c` for file callbacks and PCM output. The player converts to 48 kHz with linear interpolation, preserving mono or stereo and folding higher channel counts to stereo.

## Build and test

Run `python3 -B user/dr_flac/generate.py` after changing C code. Assemble `library.asm` and `flac.asm` with the project toolchain. The generated includes are checked in.

Run `python3 -B tests/stage2-desktop/check-flac.py --bin-dir build/fasm2` from the project root. The QEMU test uses three synthetic tracks covering stereo, mono and 5.1. Rebuild them with `python3 -B user/dr_flac/fixtures.py` and the reference `flac` encoder.
