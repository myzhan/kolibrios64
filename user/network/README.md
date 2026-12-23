# native network library

Native x86-64 port of KolibriOS `NETWORK.KEX`. The library provides IPv4
address conversion, DNS packet helpers, synchronous and cancellable resolver
requests, and the `LOOKUP.BIN` nslookup example. `check.c` exercises numeric
address parsing, `getaddrinfo`, allocation rollback, request cancellation and
DNS packet decoding on the host.

Build with `build_fasm2.sh`. Network hardware access remains provided by the
OS network driver and is outside this user-space library.
