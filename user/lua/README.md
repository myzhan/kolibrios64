# Lua 5.2.0 for KolibriOS64

Run `/PROGRAMS/LUA.BIN` for the interactive prompt. Type `=6*7` and press Enter to evaluate an expression. Esc leaves the desktop prompt. Scripts with console output keep their window open until Enter or Esc.

```
/PROGRAMS/LUA.BIN /KOLIBRIOS/DEVELOP/LUA/CALC.LUA
/PROGRAMS/LUAC.BIN -o /demo.luac /KOLIBRIOS/DEVELOP/LUA/CONSOLE.LUA
/PROGRAMS/LUA.BIN /demo.luac
```

## Runtime

The interpreter and compiler share the original Lua VM, parser and standard libraries. The port uses the native x86-64 process ABI, a desktop console or attached terminal, and native graphics bindings for Kolibri scripts. Launch graphical scripts from the desktop.

- `require` supports Lua modules in the working directory and under `/KOLIBRIOS/DEVELOP/LUA`. Dynamic library loading is unavailable. Only load trusted bytecode built for the same Lua version and 64-bit data layout.
- File streams use synchronous I/O. Only unbuffered mode is supported. `io.popen` is unavailable.
- `os.execute` takes a program path and arguments. It does not interpret shell syntax. Environment variables are unavailable.
- The locale is C. UTC and local time share the system clock. `os.clock` reports system uptime.

## Regeneration

From the repository root, use LLVM 18 and the original `../kolibrios/contrib/other/lua-5.2.0` tree. Omit `--check` to regenerate `core.inc`.

```
python3.12 -B user/lua/generate.py --check --clang clang-18
```

The preinstalled pair embeds the unbuffered console streams and LP64 helpers of the original K64 port (commit `696ad84f`). The local `runtime.h`, `runtime.c` and `streams.c` keep the file layout, Lua input hooks and TinyPy heap conventions together. The generator uses Clang's freestanding headers for variadic calls and imports the original KTCC formatting, character table and time routines. The guest SDK builds in `lua.rsp` and `luac.rsp` use the SDK runtime separately.

Regular builds assemble `lua.asm` and `luac.asm` with fasm2 from the checked-in include.

After building, run `python3 -B tests/stage2-desktop/check-lua.py --bin-dir build/fasm2`.
