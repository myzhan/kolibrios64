# HTTP POST example

Run `httppost http://host/path` to GET a session cookie and POST the original
sample form to that endpoint. With no argument the sample uses
`http://paste.kolibrios.org/`. The program shows the resolved 302 Location
in a desktop notification and exits without fetching the target. If the URL
exceeds 120 bytes or the notification cannot be posted, press Space to cycle
through the result in the window and Esc to exit.

The native executable `/PROGRAMS/HTTPPOST.BIN` imports `/LIB/HTTP.K64`.
Regenerate the assembly with `python3 user/httppost/generate.py`.

`python3 tests/stage2-desktop/check-httppost.py --bin-dir build/fasm2` runs a
loopback HTTP server to check the cookie, exact form body, redirect, rejected
session and long URL paging.
