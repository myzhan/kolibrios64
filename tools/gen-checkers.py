#!/usr/bin/env python3
"""Build Andrey Rumyantsev's original Checkers with the native x86-64 backend."""
from pathlib import Path
import argparse
import re
import tempfile
from native_fasm import compile_c, fasm_source

ROOT = Path(__file__).resolve().parents[1]
APP = ROOT/'user/checkers'


def read(path):
    text = path.read_bytes().decode('latin1').replace('\r', '')
    text = re.sub(r'^#\s*include\s*<.*?>', '', text, flags=re.M)
    return ''.join(c if ord(c)<128 else f'\\{ord(c):03o}' for c in text)


def generate(src, clang):
    with tempfile.TemporaryDirectory() as tmp:
        work = Path(tmp)
        for name in ('gr-draw.h', 'board.h', 'buttons.h', 'history.h', 'hash.h'):
            header = read(src/name)
            if name == 'buttons.h':
                header = header.replace('struct TXButton\n{', 'struct TXButton\n{\n  virtual ~TXButton() = default;')
                header = header.replace('delete[] button[nbutton]', 'delete button[nbutton]')
            (work/name).write_text(header)
        for path in [*APP.glob('*.h'), ROOT/'user/common/game-platform.cpp']:
            (work/path.name).write_text(read(path))
        body = read(src/'checkers.cpp')
        body = body.replace(': brd(brd), drw(drw)', ': brd(brd), st(0), ut(0), dt(0), x0(0), drw(drw)')
        body = body.replace('d.brd->DrawTimer(d.drw, xold, 1);',
                            'd.brd->DrawTimer(d.drw, xold, 1);\n  d.drw->CloseDraw();')
        body = body.replace('int main(int argc, char **argv)', 'static int run(int argc, char **argv)')
        body = body.replace('switch(ev.type)\n  {', '''switch(ev.type)
  {
  case TGraphDraw::event::noevent:
  case TGraphDraw::event::start:
  case TGraphDraw::event::key_up:
    break;''')
        source = work/'checkers.cpp'
        source.write_text('#include "platform.h"\n' + body + '''
extern "C" void checkers_main(char *args) {
    // The stock NO_FILES target recognizes one display option.
    char *argv[]={nullptr,args};
    run(args && *args ? 2 : 1,argv);
    while(hook_count) exit_hooks[--hook_count]();
}
''')
        asm = compile_c(source, clang, extra_flags=(
            '-D_KOLIBRI','-DNO_FILES','-DAUTOBUILD','-DLANG_ENG',
            '-Wno-writable-strings','-fno-strict-aliasing'))
        (APP/'core.inc').write_text(fasm_source(asm,'checkers','checkers_bss',initialized_data=True))


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source',type=Path,default=ROOT.parent/'kolibrios/programs/games/checkers')
    parser.add_argument('--clang',default='clang++')
    args = parser.parse_args()
    generate(args.source,args.clang)
