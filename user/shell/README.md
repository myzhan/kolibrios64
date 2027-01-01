# Native Shell and classic CMD

`/SYS/SHELL` enters `shell_main` in shell.c. The native interpreter handles
terminal selection, profiles, input editing, aliases and command dispatch.
`commands.c` registers all 31 commands from the upstream English table and
adds cat, readlink, ln, run and @notify. The hidden /sys/@notify spelling
also resolves to the notification handler. Each handler takes a writable
argument tail.

| C source | Responsibility |
|---|---|
| shell.c, commands.c | Prompt, editing, history, aliases, dispatch and help text |
| script.c | Streaming #SHS scripts, UTF-8 validation, script nesting and KTCC interpreter headers |
| program.c | Terminal fallback, profiles, program discovery, launch and exit status |
| files.c, path.c, list.c, echo.c | Paths, directory listings, redirection and file operations |
| process.c, system.c | Process and machine commands, time, memory and kfetch |

This is a C port of the interpreter. For example, native scripts use a
bounded reader per invocation in place of the original whole-file buffer.
More uses the terminal scrollback for paging. Kernel-only reboot remains
unavailable. The SDK also ships the original single-translation-unit
interpreter under `upstream/` with the guest KTCC adapter in `k64/`.

`shell.asm` and `syscalls.inc` supply the startup, workspace, CPUID and
system call interfaces. Only CMD includes `classic-bridge.inc` and the
original assembler dialect's parser in `../cmd/classic.inc`. The classic
callback handles CMD-specific syntax, including /script, source+destination
and the CMDIPC64 client signature.

Run these commands at the repository root to regenerate and verify the
fasm2 input. The generator uses Clang 18, imports iswhite and trim directly
from upstream/shell.c and derives the kfetch artwork from the original
cmd_kfetch.c format string.

```sh
python3 -B user/shell/build-native.py --clang clang-18
python3 -B user/shell/build-native.py --clang clang-18 --check
```
