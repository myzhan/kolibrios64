#!/usr/bin/env python3
"""Generate the freestanding, integer-only ACPI battery reader."""

import argparse
from pathlib import Path
import shutil
import tempfile

from native_fasm import compile_c, fasm_source


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    args = parser.parse_args()
    driver = Path(__file__).resolve().parents[1] / 'kernel/drivers/platform'
    with tempfile.TemporaryDirectory() as directory:
        source = Path(shutil.copy(driver / 'acpi-battery.c', directory))
        asm = compile_c(source, args.clang, extra_flags=(
            '-I',str(driver),'-Wall', '-Wextra', '-Werror', '-mno-sse', '-mno-sse2', '-mno-mmx', '-msoft-float',
        ))
        generated = fasm_source(asm, 'acpi_bat', '0', read_only_tables=True)
    (driver / 'acpi-battery-core.inc').write_text(generated.removesuffix('\nvirtual at 0\n\nend virtual\n') + '\n')


if __name__ == '__main__':
    main()
