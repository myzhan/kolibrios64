"""Generate native C++ callbacks and checked K64 imports for the BCC examples."""
import argparse
from pathlib import Path
import shutil
import sys
import tempfile

app = Path(__file__).resolve().parent
sys.path.insert(0, str(app.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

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


def imports(module, symbols):
    lines = ["        db 'K64APP01'"]
    names = symbols.split()
    if not names:
        return '\n'.join(lines+['        dd 24,entry-APP_BASE', '        dq 0'])+'\n'
    lines += ['        dd PROCESS_IMAGE_IMPORT_HEADER,entry-APP_BASE',
              '        dq PROCESS_IMAGE_IMPORTS',
              f'        dd 1,{len(names)},import_end-APP_BASE,0',
              '        dd module_path-APP_BASE']
    lines += [f'        dd slot_{n}-APP_BASE,0,name_{n}-APP_BASE' for n in names]
    lines += [f"module_path db '/LIB/{module}.K64',0"]
    for n in names:
        public = 'edit_box' if n == 'edit_box_draw' else n
        lines.append(f"name_{n} db '{public}',0")
    lines += ['import_end:', 'assert $-APP_BASE <= 4096', 'align 8']
    lines += [f'slot_{n} dq 0' for n in names]
    lines += [f'{n}: jmp qword [slot_{n}]' for n in names]
    return '\n'.join(lines)+'\n'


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
        output(app / (name+'-imports.inc'), imports(*module))
