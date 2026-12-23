"""Build FontsLib and its native BoxLib client with freestanding Clang."""
import argparse
from pathlib import Path
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1]/'tools'))
from native_fasm import app_imports, compile_c, fasm_source


def generate(clang):
    yield 'imports.inc', app_imports([
        ('BOXLIB', 'edit_box_draw edit_box_mouse edit_box_key'),
        ('FONTS_LIB', 'initialization_font get_font free_fulder_info free_font '
                      'font_draw_on_string show_all_glif')], {'edit_box_draw':'edit_box'})
    with tempfile.TemporaryDirectory() as work:
        src = Path(shutil.copy(here/'library.c', work))
        asm = compile_c(src, clang, extra_flags=('-Wall', '-Werror'))
        code = fasm_source(asm, 'ksf', 'image_end')
        yield 'library.inc', code.replace('end virtual', 'assert $-image_end <= 8192\nend virtual')
        src = Path(shutil.copy(here/'font_ex.cpp', work))
        asm = compile_c(src, clang, extra_flags=('-I', str(here.parent/'bcc_examples')))
        yield 'font_ex.inc', fasm_source(asm, 'bcc', 'bcc_bss', initialized_data=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    for name, data in generate(args.clang):
        target = here/name
        if not args.check:
            target.write_text(data)
        elif target.read_text() != data:
            raise SystemExit('Regenerate '+name)
