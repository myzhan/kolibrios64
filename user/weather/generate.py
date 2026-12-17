#!/usr/bin/env python3
"""Build native Weather with the original application's two-pass JSON parser."""
import argparse
from pathlib import Path
import sys
import tempfile

APP = Path(__file__).resolve().parent
# programs/other/Weather/json, vendored with the original notices for CI.
JSON = APP / 'json'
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


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    with tempfile.TemporaryDirectory() as tmp:
        c = Path(tmp) / 'app.c'
        c.write_text(source())
        code = compile_c(c, parser.parse_args().clang, extra_flags=('-I'+str(APP),))
        asm = fasm_source(code, 'weather', 'weather_bss', read_only_tables=True)
        (APP / 'core.inc').write_text(asm.replace('end virtual\n', 'assert $ <= 0x1007ef000\nend virtual\n'))
