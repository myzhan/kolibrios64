# HTTP POST example

Native x86-64 port of the original HTTP library POST example. It performs a
GET to receive a session cookie, sends the fixed form body as a POST, follows
the redirect target, and displays the result in a K64 window. The program uses
`/LIB/HTTP.K64` and is installed as `/PROGRAMS/HTTPPOST.BIN`.

`python3 tests/stage2-desktop/check-httppost.py --bin-dir build/fasm2` uses a
local HTTP peer to verify the cookie, exact form body and 302 redirect.
