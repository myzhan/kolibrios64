# Weather 1.6e on KolibriOS64

The installed Weather and the guest KTCC sample share the sources under
`upstream/`. The snapshot retains the original notices. The example token
in a comment in weather.c was redacted before import.

## Installed application

`generate.py` extracts the original C button IDs and the event loop in
`main`. It checks each substitution against the original text. The K64
version reads configuration on startup and on every update. The timer
uses the configured interval in 100 Hz ticks. A timeout starts a new
request only while idle. Enter, F5 and the Refresh button cancel active
requests and reload configuration. Esc and window close release the
transport before returning to the loader.

`events.c` adapts the original event dispatch to nonblocking HTTP and
bounds the response buffer. The K64 C code in `weather.c` implements
configuration, provider selection, geocoding, observations, optional
icons, layout and rendering. It keeps the last valid observation through
refresh errors. The JSON parser comes from `upstream/json` and uses the
freestanding arena in `runtime.h`.

The fasm2 launcher handles the window, native calls, ABI bridges, and
PNG input. It links the shared HTTP, DNS, PNG, font and file routines.
The C caller decides when to start, advance or release a request.

To regenerate and verify the checked-in fasm2 input from the repository
root, select Clang 18 with `CLANG` or `--clang`.

```sh
python3 -B user/weather/generate.py --clang clang-18
python3 -B user/weather/generate.py --clang clang-18 --check
```

The standard fasm2 build consumes `weather.asm` and `core.inc`.
The separate guest recipe `user/ktcc/recipes/weather.rsp` still compiles
the original Weather with its synchronous HTTP calls and `k64.c`.
