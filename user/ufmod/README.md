# uFMOD

`ufmini` plays the original `mini.xm` in the FASM message box. Click **OK** or press **Enter** to close it. `ufmod` plays the original `BLITZXMK.XM` in Jump2Pattern. Both modules are embedded in their respective binaries.

- **1**, **2** and **3** select the original preset order indices 0, 8 and 11.
- **P**, **R** and **Space** toggle pause. The Pause / Resume button works the same way.
- **Tab** toggles the song title, order, row, elapsed time, volume and stereo RMS display. **Left / Right** move between orders. **Up / Down** and the wheel adjust local gain. **Esc** exits.

Run `ufmod [--once] [--paused] [/music/song.xm]` for a local file. The details panel opens automatically when a path is supplied. The default XM association remains unchanged.

## Native API

`/LIB/UFMOD.K64` exports the 11 NORMAL-mode functions from KolibriOS `programs/develop/libraries/ufmod/ufmod.inc`, with both C and underscore-prefixed names. See `ufmod.h` for SysV AMD64 declarations. Use the same thread for all calls. One module instance owns one song.

1. Call `uFMOD_LoadSong` with `XM_FILE` and a path, or `XM_MEMORY` and a pointer and byte count. The return value is 1 on success and 0 on failure. The caller retains ownership of the input. Combine the source flag with `XM_NOLOOP` or `XM_SUSPENDED` as needed.
2. Call `uFMOD_WaveOut` repeatedly from the event loop. Both examples poll every 10 ms when playing. The mixer queues up to two 1024-frame stereo buffers at 48 kHz. The function returns 0 on success or nonzero on failure.
3. Call `uFMOD_StopSong` before unloading the module. A new load also stops the previous song.

Order indices are zero based and an out-of-range jump returns to order 0. `GetRowOrder` packs the order above the row. `GetStats` packs the left RMS level above the right one. `GetTime` measures queued playback time in milliseconds and freezes while paused. `SetVolume` uses the original 0–25 gain table with explicit silence at 0.

The mixer reuses the native libxm engine in `../ac97snd/libxm`. It accepts XM 1.04 and XMStrip. The compact BLITZXMK header is restored in private memory after validating its packet lengths. Input and mixer context are each limited to 64 MiB and subject to the available process memory. Effects, interpolation and mixing can differ from the original 32-bit assembly engine.

## Development

Run `python3 -B user/ufmod/generate.py` to refresh the checked-in assembly includes. Assemble `library.asm`, `ufmod.asm` and `ufmini.asm` with the project toolchain. Run `python3 -B tests/stage2-desktop/check-ufmod.py --bin-dir build/fasm2` for the host API checks and a QEMU session recording both original songs and an external XM fixture.
