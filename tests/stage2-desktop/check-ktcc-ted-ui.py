#!/usr/bin/env python3
"""Drive BoxLib TextEditor compiled and linked by the guest KTCC."""
import argparse
from pathlib import Path
import runpy
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
TCC = '/KOLIBRIOS/DEVELOP/TCC/'
LEFT, TOP = 215, 100 + 24
TEXT_X, TEXT_Y = LEFT + 36, TOP + 24
BLACK, WHITE = bytes(3), bytes.fromhex('ffffff')
SELECT, CARET = bytes.fromhex('55ccdd'), bytes.fromhex('cc3333')
SMALL = (ROOT / 'user/charsets/fonts/cp866-6x9.raw').read_bytes()
ASM = '/KOLIBRIOS/UTILS/TEDIT/INFO/ASM.SYN'
PANEL, BORDER = bytes.fromhex('008080'), bytes.fromhex('00ff00')
PLAIN, LITERAL, COMMENT = bytes.fromhex('d0d080'), bytes.fromhex('b0b0ff'), bytes.fromhex('808080')

CLIENT = r'''
#include <clayer/t_edit.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>

static tedit ed;
static void *focus;
static char document[] = "alpha\rbeta\rthree\rfour\rfive\rsix\rseven\reight\rnine\rten\releven\rtwelve";

static void assembly(void)
{
    FILE *f = fopen("/kolibrios/utils/tedit/info/asm.syn", "rb");
    assert(f && !fseek(f, 0, SEEK_END));
    long n = ftell(f);
    assert(n > 0 && n <= ed.syntax_capacity);
    rewind(f);
    assert(fread(ed.syntax_file, 1, n, f) == n && !fclose(f));
    ed.syntax_file_size = n;
    ted_clear(&ed, 1);
    ed.mode_color = 1;
    assert(ted_init_syntax_file(&ed));
    const char *text = "mov eax, 12 ; mov\rfoo";
    assert(ted_text_add(&ed, text, strlen(text), 0));
    ted_position(&ed, 1, 0);
    ted_draw(&ed);
}

static void command(tedit *t, unsigned key)
{
    assert(t == &ed);
    if (key == 'S') _ksys_draw_bar(16, 176, 12, 12, 0x00ff00);
}

static void panel(tedit *t)
{
    assert(t == &ed);
    _ksys_draw_bar(40, 176, 12, 12, 0x0000ff);
}

int main(void)
{
    ed.max_chars = 1024;
    ed.syntax_file_size = 65536;
    ed.rec_l = 36;
    ed.rec_t = 24;
    ed.rec_w = 8;
    ed.rec_h = 16;
    ed.wnd_w = 292;
    ed.wnd_h = 152;
    ed.color_wnd_capt = 0xafafaf;
    ed.color_wnd_bord = 0x333333;
    ed.color_wnd_work = 0xffffff;
    ed.color_cursor = 0xcc3333;
    ed.color_select = 0x55ccdd;
    ed.el_focus = &focus;
    focus = &ed;
    assert(ted_init(&ed));
    ed.cur_ins = 1;
    ed.font_size = 0x10000000;
    ed.color_wnd_text = ed.color_cur_text = 0;
    ed.fun_on_key_ctrl_all = command;
    ed.fun_draw_panels = panel;
    ed.scr_w->ar_offset = ed.scr_h->ar_offset = 1;
    ed.scr_w->btn_height = ed.scr_h->btn_height = 12;
    ed.scr_w->size_x = ed.scr_h->size_y = 16;
    ed.scr_h->max_area = 100;
    ted_text_add(&ed, document, strlen(document), 0);
    ted_init_scroll_bars(&ed, 7);
    assert(ed.scr_w->start_x == 292 && ed.scr_w->size_y == 152 && ed.scr_w->cur_area == 8);
    assert(ed.scr_w->max_area == 30 && ed.scr_w->bckg_col == ed.color_wnd_work);
    assert(ed.scr_h->start_x == 36 && ed.scr_h->start_y == 152 &&
           ed.scr_h->size_x == 256 && ed.scr_h->cur_area == 31);
    ted_position(&ed, 0, 0);
    _ksys_set_event_mask(KSYS_EVM_REDRAW | KSYS_EVM_KEY | KSYS_EVM_BUTTON |
                         KSYS_EVM_MOUSE | KSYS_EVM_MOUSE_FILTER);
    for (;;) {
        switch (_ksys_get_event()) {
        case KSYS_EVENT_REDRAW:
            _ksys_start_draw();
            _ksys_create_window(215, 100, 320, 204, "TextEditor", 0x777777, 0x34);
            ted_draw(&ed);
            _ksys_end_draw();
            break;
        case KSYS_EVENT_KEY: {
            ksys_oskey_t k = _ksys_get_key();
            if (!k.state && k.ctrl_key == 60) assembly(); /* F2 loads the packaged syntax file. */
            else ted_key(&ed, NULL, _ksys_get_control_key_state(), k.val);
            break;
        }
        case KSYS_EVENT_MOUSE: ted_mouse(&ed); break;
        case KSYS_EVENT_BUTTON:
            if (_ksys_get_button() == 1) {
                ted_delete(&ed);
                return 0;
            }
            break;
        }
    }
}
'''


def help_strip(word='', ink=WHITE, description=''):
    # The 256-pixel viewport clips the rightmost glyph unless it fits in full.
    # Use the actual CP866 6x9 bitmaps for both the keyword and Russian help.
    cells = [(code, ink, BLACK) for code in word.encode('cp866')]
    cells += [(code, BORDER, PANEL) for code in (' ' + description).encode('cp866')]
    cells = (cells + [(32, BORDER, PANEL)] * 42)[:42]
    return [b''.join(fg if SMALL[code*9+y] & (1 << x) else bg
                     for code, fg, bg in cells for x in range(6)) + PANEL*4
            for y in range(9)]


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = {'/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN',
             '/LIB/BOXLIB.K64', ASM, TCC + 'LIB/LIBBOX_LIB.A'}
    manifest = {p: f for p, f in files.items() if p in paths or p.startswith(TCC + 'INCLUDE/')}
    (work / 'ed.c').write_text(CLIENT)
    manifest['/ED.C'] = work / 'ed.c'
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work / 'vm'

    def row(frame, y, value, background=WHITE):
        return setup['MATCH'](frame, TEXT_X, TEXT_Y+16*y, value, BLACK, background)

    def pixel(frame, x, y):
        start = 3 * (1024*y+x)
        return frame[start:start+3]

    def caret(frame, x, y):
        return pixel(frame, TEXT_X+8*x, TEXT_Y+16*y) == CARET

    def syntax(frame, y, col, value, color):
        return setup['MATCH'](frame, TEXT_X+8*col, TEXT_Y+16*y, value, color, BLACK)

    def help_matches(frame, expected):
        start = 3 * (1024*(TOP+13) + TEXT_X)
        return all(frame[start+3072*y:start+3072*y+768] == data for y, data in enumerate(expected))

    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)

        def chord(keys):
            setup['RUNTIME']['monitor'](art, f'sendkey {keys} 240')
            time.sleep(.34)

        run('tcc -Werror -MD -o /ed.bin /ed.c -lbox_lib')
        line('TCC: /ed.bin')
        line('[Program exited] Status 0')
        ui.key('esc')
        volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
        assert (TCC + 'LIB/LIBBOX_LIB.A').encode() in volume.read('/ED.D').upper().split()
        run('/ed.bin')
        ui.wait('TextEditor cursor and panel', lambda f: caret(f, 0, 0) and row(f, 1, 'beta')
                and pixel(f, LEFT+44, TOP+180) == bytes.fromhex('0000ff'))
        ui.key('end')
        ui.key('x')
        ui.wait('append', lambda f: row(f, 0, 'alphax') and caret(f, 6, 0))
        for key in ('backspace', 'home', 'insert', 'z', 'insert', 'end'):
            ui.key(key)
        ui.wait('overwrite', lambda f: row(f, 0, 'zlpha') and caret(f, 5, 0))
        for key in ('down', 'end', 'ret', 'g'):
            ui.key(key)
        ui.wait('split', lambda f: row(f, 2, 'g') and row(f, 3, 'three'))
        for key in ('home', 'delete', 'backspace'):
            ui.key(key)
        ui.wait('join', lambda f: row(f, 1, 'beta') and row(f, 2, 'three') and caret(f, 4, 1))
        chord('shift-left')
        chord('shift-left')
        ui.wait('keyboard selection', lambda f: caret(f, 2, 1)
                and pixel(f, TEXT_X+24, TEXT_Y+16) == SELECT)
        ui.key('x')
        ui.wait('replace range', lambda f: row(f, 1, 'bex') and caret(f, 3, 1))
        chord('ctrl-z')
        ui.key('end')
        ui.wait('undo replacement', lambda f: row(f, 1, 'beta') and caret(f, 4, 1))
        chord('ctrl-s')
        ui.wait('Ctrl+S callback', lambda f: pixel(f, LEFT+21, TOP+181) == bytes.fromhex('00ff00'))
        print('PASS KTCC TextEditor insert/overwrite, split/join, Shift selection, undo and callback')

        # Start the mouse checks at a known viewport after all modifier keys
        # have been released and the control command has returned.
        chord('ctrl-home')
        ui.wait('top of document before drag', lambda f: caret(f, 0, 0) and row(f, 1, 'beta'))
        ui.drag((TEXT_X+2, TEXT_Y+22), (TEXT_X+26, TEXT_Y+22))
        ui.move(TEXT_X+188, TEXT_Y+88)
        ui.wait('drag range', lambda f: row(f, 1, 'bet', SELECT) and caret(f, 3, 1))
        ui.key('p')
        ui.key('end')
        ui.wait('drag replacement', lambda f: row(f, 1, 'pa') and caret(f, 2, 1))
        setup['RUNTIME']['monitor'](art, 'mouse_move 0 0 -1')
        ui.wait('wheel moved three rows', lambda f: row(f, 1, 'five'))
        ui.click(LEFT+300, TOP+146)
        ui.wait('vertical step', lambda f: row(f, 1, 'six'))
        ui.click(LEFT+286, TOP+160)
        ui.wait('horizontal step', lambda f: row(f, 1, 'ix'))
        chord('ctrl-home')
        ui.wait('origin', lambda f: caret(f, 0, 0) and row(f, 1, 'pa'))
        ui.key('pgdn')
        ui.wait('next page', lambda f: row(f, 1, 'ten'))
        ui.key('pgup')
        ui.wait('previous page', lambda f: row(f, 1, 'pa'))
        print('PASS KTCC TextEditor USB drag selection, wheel, both scrollbars and page navigation')

        ui.key('f2')
        empty = help_strip()
        ui.wait('stock ASM palette', lambda f: syntax(f, 0, 0, 'mov', WHITE)
                and syntax(f, 0, 4, 'eax', BORDER) and syntax(f, 0, 9, '12', LITERAL)
                and syntax(f, 0, 12, '; mov', COMMENT) and help_matches(f, empty))
        ui.key('up')
        ui.key('f1')
        mov = help_strip('mov', WHITE, 'поместить значение второго операнда в первый')
        ui.wait('clipped F1 mov help', lambda f: help_matches(f, mov))
        for _ in range(4):
            ui.key('right')
        ui.key('f1')
        eax = help_strip('eax', BORDER, 'регистр общего назначения 4 байта')
        ui.wait('F1 register help', lambda f: help_matches(f, eax))
        ui.key('down')
        ui.key('home')
        ui.key('f1')
        ui.wait('unknown word clears F1', lambda f: help_matches(f, empty))
        for key in ('end', 'ret', 'm', 'o', 'v'):
            ui.key(key)
        ui.wait('new keyword', lambda f: syntax(f, 2, 0, 'mov', WHITE))
        ui.key('x')
        ui.wait('keyword suffix restores plain text', lambda f: syntax(f, 2, 0, 'movx', PLAIN))
        ui.click(LEFT+308, TOP-12)
        ui.wait('TextEditor closed', lambda f: not syntax(f, 2, 0, 'movx', PLAIN))
        print('PASS KTCC TextEditor packaged ASM colors, CP866 F1 help and live recoloring')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ted-ui.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
