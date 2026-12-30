#!/usr/bin/env python3
"""Compile KFar with the existing native two-pane file engine."""
import argparse
from pathlib import Path
import sys
import tempfile

APP = Path(__file__).resolve().parent
KFM = APP.parent / 'kfm'
sys.path.insert(0, str(APP.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source


def source():
    # KFM currently keeps its static file engine and event pump in kfm.c.
    # Share them in one translation unit without shipping KFM's entry point.
    engine, entry = (KFM / 'kfm.c').read_text().split('void kfm_main(')
    start, end = engine.index('static int precedes('), engine.index('static void exchange(')
    engine = engine[:start] + '#include "order.h"\n' + engine[end:]
    for old, new in (
        ('HEIGHT-50-LIST_TOP','HEIGHT-56-LIST_TOP'),
        ('LIST_TOP = 70, ROW_HEIGHT = 10', 'LIST_TOP = 40, ROW_HEIGHT = 16'),
        ('unsigned count, selected, first, sort,', 'unsigned layout, count, selected, first, sort,'),
        ('pane->first + VISIBLE_ROWS', 'pane->first + panel_capacity(pane)'),
        ('pane->selected - VISIBLE_ROWS', 'pane->selected - panel_capacity(pane)'),
        ('file_scroll(LIST_HEIGHT,VISIBLE_ROWS,', 'file_scroll(LIST_HEIGHT,panel_capacity(pane),'),
        ('move_selection(pane, -VISIBLE_ROWS)', 'move_selection(pane, -panel_capacity(pane))'),
        ('move_selection(pane, VISIBLE_ROWS)', 'move_selection(pane, panel_capacity(pane))'),
        ('unsigned modified;', 'unsigned modified, ordinal, created; unsigned short accessed; unsigned char fraction;'),
        ('sizeof(Item) == 24', 'sizeof(Item) == 40'),
        ('item->modified = entry->modified;', 'item->modified = entry->modified; item->ordinal = pane->count; read_times(item,entry);'),
    ):
        if engine.count(old) != 1:
            raise ValueError('KFM interface changed: ' + old)
        engine = engine.replace(old, new)
    entry = entry.replace('), delay, 0, 0);', '), (dialog==ZIP_BROWSER && arc.pending) || vf.running || scan.running ? 0 : delay, 0, 0);')
    entry = entry.replace('OS(SYS_WAIT, 11 | 512', 'OS(SYS_WAIT, 11 | 16 | 512')
    entry = entry.replace('        int dirty = update_media();', '''        int dirty = update_media();
        if (events & 16) {
            if (screen_close_request()) return;
            paint();
            continue;
        }''')
    entry = entry.replace('    unsigned volume = volume_mask', '    settings_load();\n    unsigned volume = volume_mask')
    # Same codec source as gen-ircc.py. Use the native Unicode font
    # instead of the lossy, 8-bit encodings.tables from kfar.asm.
    codecs = ('cp866', 'cp1251', 'koi8-r')
    tables = ',\n'.join('{' + ','.join(str(ord(c)) for c in
        bytes(range(128, 256)).decode(codec, errors='replace')) + '}' for codec in codecs)
    engine += '\nstatic const unsigned short legacy_codepoints[][128] = {\n' + tables + '};\n'
    return '#define KFAR_COPY_DIALOG 1\n' + engine + '''
#include "kfar.c"
#define update_media far_tick
#define paint far_paint
#define on_key far_key
#define on_click far_click
#define read_icons() (view.fd=-1)
static void kfar_session(''' + entry + '''
void kfar_main(const char *arg) {
    prefs.handle=-1;
    kfar_session(arg);
    settings_close();
}
'''


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    with tempfile.TemporaryDirectory() as tmp:
        c = Path(tmp) / 'kfar-app.c'
        c.write_text(source())
        code = compile_c(c, parser.parse_args().clang, extra_flags=('-I'+str(APP), '-I'+str(KFM)))
        asm = fasm_source(code, 'kfar', 'kfar_bss', read_only_tables=True)
        (APP / 'core.inc').write_text(asm.replace('end virtual\n', 'assert $ <= 0x1007ef000\nend virtual\n'))
