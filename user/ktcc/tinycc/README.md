# Native TinyCC callback attributes

Build the x86-64 compiler from the SDK, then compile your source with the
resulting driver. The example assumes a writable `/tmp0/1` volume.

```text
tcc @/kolibrios/develop/tcc/build/tinycc.rsp -o /tmp0/1/cc
/tmp0/1/cc -run /tmp0/1/order.c
```

For example, this `order.c` prints `first`, `second`, `main` and `last`
on separate lines.

```c
#include <stdio.h>
static void first(void) __attribute__((constructor(110)));
static void __attribute__((constructor(200))) second(void) { puts("second"); }
static void first(void) { puts("first"); }
static void __attribute__((__destructor__)) finish(void) { puts("last"); }
int main(void) { puts("main"); return 0; }
```

Use file-scope functions returning `void` and taking no arguments. Both
`constructor` and `destructor` accept the double-underscore spelling and
an optional integer constant from 0 through 65535. The defining translation
unit must see the attribute. A declaration without a definition creates no
entry. Repeating an identical priority creates one entry.

The native executable runs numbered constructors in ascending order,
then unnumbered constructors. Entries of equal priority follow definition
order within a source file and input order across files. Destructors run in
reverse order on return or `exit`. Calling `_Exit` skips them. Code using
explicit array boundaries and shared modules must iterate the corresponding
arrays itself.

The original [upstream](upstream) snapshot stays byte-exact. The x86-64
[driver](k64/driver.c) includes [callbacks.c](../callbacks.c) through the
SDK path `TINYCC/K64/CALLBACKS.H`. The i386 cross compiler uses its separate
upstream entry point. The [guest regression](../../../tests/stage2-desktop/check-ktcc-tinycc-shared.py)
checks section types, symbol names, relocation widths, priorities and traces
from both generations of the compiler.
