#!/usr/bin/env python3
"""Build Weather from its original C event loop and two-pass JSON parser."""
import argparse
import os
from pathlib import Path
import sys
import tempfile

APP = Path(__file__).resolve().parent
# programs/other/Weather/json, vendored with the original notices for CI.
JSON = APP / 'upstream/json'
sys.path.insert(0, str(APP.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source


def source():
    # The parser's allocation lifetime is one document. Discard its arena as
    # a whole, including partially built objects after an allocation failure.
    header = (JSON / 'json.h').read_text().replace('#include <stdlib.h>', '')
    parser = (JSON / 'json.c').read_text()
    parser = parser[parser.index('const struct _json_value'):parser.index('e_failed:')]
    parser = '\n'.join(s for s in parser.splitlines() if not s.startswith('#include'))
    return ('#include <stddef.h>\n' + header + '\n#include "runtime.h"\n' + parser +
            'e_failed:\n   return 0;\n}\n#include "weather.c"\n')


def native_source():
    stock = (APP / 'upstream/weather.c').read_text()
    start = stock.index('enum BUTTONS')
    buttons = stock[start:stock.index('};', start)+2]
    loop = stock[stock.index('while(1)', stock.index('int main()')):]
    # K64 rereads the configuration on each update. Its interval already
    # uses 100 Hz ticks, and the wait function services nonblocking I/O.
    for old, new, count in (
        ('event(6000*auto_update_time)', 'weather_event(interval_ticks)', 1),
        ('update(city, token, units);', 'update();', 2),
        ('debug_printf("Weather: Update\\n");', '', 1),
        ('_ksys_get_button()', 'button', 1),
        ('exit(0);', 'weather_release(); return 0;', 1),
    ):
        if loop.count(old) != count:
            raise ValueError(f'Review upstream Weather event loop near {old}')
        loop = loop.replace(old, new)
    return (source() + buttons + '\n#include "events.c"\n'
            'int weather_main(void) {\n    update();\n    ' + loop)


def generate(clang):
    with tempfile.TemporaryDirectory() as tmp:
        c = Path(tmp) / 'app.c'
        c.write_text(native_source())
        code = compile_c(c, clang, extra_flags=('-I'+str(APP), '-Werror'))
        asm = fasm_source(code, 'weather', 'weather_bss', read_only_tables=True)
        return asm.replace('end virtual\n', 'assert $ <= 0x1007ef000\nend virtual\n')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default=os.getenv('CLANG', 'clang'))
    parser.add_argument('--check', action='store_true', help='verify the checked-in fasm2 input')
    args = parser.parse_args()
    code = generate(args.clang)
    target = APP / 'core.inc'
    if args.check:
        if code != target.read_text():
            raise SystemExit('Regenerate user/weather/core.inc with user/weather/generate.py')
    else:
        target.write_text(code)
