"""Generate native C++ callbacks and checked K64 imports for the BCC examples."""
import argparse
from pathlib import Path
import shutil
import sys
import tempfile

app = Path(__file__).resolve().parent
sys.path.insert(0, str(app.parents[1] / 'tools'))
from native_fasm import app_imports, compile_c, fasm_source

modules = {
    'file_open': ('', ''),
    'open_dlg': ('', ''),
    'color_dlg': ('', ''),
    'window': ('', ''),
    'template': ('', ''),
    'boxlib_1': ('BOXLIB', 'edit_box_draw edit_box_mouse edit_box_key init_checkbox2 check_box_draw2 check_box_mouse2'),
    'tinygl_1': ('TINYGL', 'tgl_open glVertex3f glColor3f glRotatef glBegin glEnd glPushMatrix glPopMatrix glClear glClearColor glEnable'),
    'libimg_1': ('CNV_PNG', 'START'),
    'rasterworks': ('RASTERWORKS', 'drawText countUTF8Z'),
}


def output(path, text):
    if args.check:
        if path.read_text() != text:
            raise SystemExit(f'out of date: {path}')
    else:
        path.write_text(text)


parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--check', action='store_true')
parser.add_argument('--clang', default='clang')
args = parser.parse_args()
for name, module in modules.items():
    with tempfile.TemporaryDirectory() as temp:
        source = Path(shutil.copy(app / (name+'.cpp'), temp))
        assembly = compile_c(source, args.clang, extra_flags=('-I', str(app), '-I', str(app.parent/'common')))
        output(app / (name+'.inc'), fasm_source(assembly, 'bcc', 'bcc_bss', initialized_data=True))
        output(app / (name+'-imports.inc'), app_imports([module], {'edit_box_draw':'edit_box'}))
