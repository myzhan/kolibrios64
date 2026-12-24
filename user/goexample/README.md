# Go example

Run `goexample` and click the blue arrows to move the red bar in 32-pixel
steps. The bar can leave the window and return. Press Esc or close the window
to exit. The application writes the startup time to the debug board.

`example.go` adapts the original button example and colors from
`programs/develop/golang/example`. Go handles rendering decisions, hit testing
and movement. `goexample.asm` receives Go AMD64 ABIInternal arguments and calls
the native K64 window, input and debug services.

The normal fasm2 build uses the checked-in `core.inc`. To rebuild after changing
Go code, run these commands from the repository root.

```sh
python3 -B user/goexample/generate.py
python3 -B user/goexample/check.py
```

Generation uses the Go compiler's AMD64 listing. It follows direct calls from
`Main`, emits their machine code and leaves the call and string relocations to
fasm2. Only this example's non-allocating, non-stack-splitting code and six
assembly adapters are supported. New compiler versions may require updates
to the listing reader or calling convention. This application includes no Go
runtime, scheduler, garbage collector or standard library.

The host test uses native Go callbacks to verify button hitboxes, colors and
clipping on both sides of the window. It requires a local Go installation.
