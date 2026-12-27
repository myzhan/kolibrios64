#!/usr/bin/env python3
"""Compile the MenuBar C client inside KTCC and exercise the modal loop via USB."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
TCC = '/KOLIBRIOS/DEVELOP/TCC/'
LEFT, TOP = 215, 100 + 24
BLACK, WHITE = bytes(3), bytes.fromhex('ffffff')
ACTIVE = bytes.fromhex('223344')
PAPER = bytes.fromhex('cccccc')

CLIENT = r'''
#include <clayer/menubar.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

static char *names[] = {"File", "Open", "Export", "Close", NULL};
static char *direct[] = {"Action", NULL};
static menubar file;
static menubar *action;

static void result(menubar *m)
{
    if (!m->click) return;
    assert(!m->buf_adress);
    unsigned n = m->cursor_out;
    char *s;
    if (m == action) {
        assert(n == 1 && !strcmp(m->out_select, direct[0]));
        s = direct[0];
    } else if (n) {
        assert(n <= 3 && m->cursor == n-1 && !m->ret_key);
        assert(!strcmp(m->out_select, names[n]));
        s = m->out_select;
    } else {
        assert(!m->out_select && m->mouse_pos == m->ret_key);
        s = m->ret_key == 1 ? "Left" : m->ret_key == 2 ? "Right" : "Cancel";
    }
    _ksys_draw_bar(176, 40, 120, 20, 0xffffff);
    _ksys_draw_text(s, 180, 42, strlen(s), 0x10000000);
}

int main(void)
{
    assert(version_menu_bar == 0x10002);
    assert(kolibri_menubar(&file, 80, 20, 144, 4, names, 0x10ffffff, 0x10000000,
                           0xcccccc, 0x223344, 0xcccccc, 0x223344));
    file.font_height = 16;
    file.interval = 20;
    action = kolibri_new_menubar_def((80 << 16) | 80, 20, 0, 0, direct);
    assert(action && action->type == 1);
    menubar invalid = file;
    --invalid.text_end;
    menu_bar_activate(&invalid);
    assert(!invalid.cursor_max && !invalid.buf_adress && !invalid.click);
    _ksys_set_event_mask(KSYS_EVM_REDRAW | KSYS_EVM_KEY | KSYS_EVM_MOUSE |
                         KSYS_EVM_MOUSE_FILTER | KSYS_EVM_BUTTON);
    for (;;) {
        switch (_ksys_wait_event()) {
        case KSYS_EVENT_REDRAW:
            _ksys_start_draw();
            _ksys_create_window(215, 100, 320, 152, "MenuBar", 0xffffff, 0x34);
            for (unsigned i = 0; i < 60; ++i)
                _ksys_draw_bar(0, 20+i, 144, 1, 0x505050 + i*0x010101);
            menu_bar_draw(&file);
            menu_bar_draw(action);
            assert(file.cursor_max == 3 && file.y_h1 == ((20 << 16) | 60));
            _ksys_end_draw();
            break;
        case KSYS_EVENT_MOUSE:
            menu_bar_mouse(&file);
            if (file.click) result(&file);
            else {
                menu_bar_mouse(action);
                result(action);
            }
            break;
        case KSYS_EVENT_KEY: {
            ksys_oskey_t k = _ksys_get_key();
            if (!k.state && k.code == 'm') {
                menu_bar_activate(&file);
                result(&file);
            }
            break;
        }
        case KSYS_EVENT_BUTTON:
            if (_ksys_get_button() == 1) {
                free(file.text_pointer);
                free(action->text_pointer);
                free(action);
                return 0;
            }
            break;
        }
    }
}
'''


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = {'/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN',
             TCC + 'LIB/LIBBOX_LIB.A'}
    manifest = {p: f for p, f in files.items() if p in paths or p.startswith(TCC + 'INCLUDE/')}
    (work / 'bar.c').write_text(CLIENT)
    manifest['/BAR.C'] = work / 'bar.c'
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work / 'vm'
    rows = [bytes([0x50 + i]) * (144 * 3) for i in range(60)]

    def restored(frame):
        start = 3 * (1024 * (TOP+20) + LEFT)
        return all(frame[start+i*3072:start+i*3072+432] == row for i, row in enumerate(rows))

    def title(frame, active):
        fg, bg = (WHITE, ACTIVE) if active else (BLACK, PAPER)
        return setup['MATCH'](frame, LEFT+4, TOP+2, 'File', fg, bg)

    def popup(frame, selected):
        for i, s in enumerate(('Open', 'Export', 'Close')):
            fg, bg = (WHITE, ACTIVE) if selected == i else (BLACK, PAPER)
            if not setup['MATCH'](frame, LEFT+4, TOP+22+20*i, s, fg, bg):
                return False
        return True

    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)
        run('tcc -Werror -MD -o /bar.bin /bar.c -lbox_lib')
        line('TCC: /bar.bin')
        line('[Program exited] Status 0')
        ui.key('esc')
        volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
        assert (TCC + 'LIB/LIBBOX_LIB.A').encode() in volume.read('/BAR.D').upper().split()
        run('/bar.bin')
        ui.wait('MenuBar created', lambda f: title(f, False) and restored(f))

        def select(index):
            ui.wait(f'row {index} highlighted', lambda f: popup(f, index))

        def result(label):
            ui.move(LEFT+284, TOP+110)
            ui.wait('MenuBar result ' + label, lambda f: restored(f) and
                    setup['MATCH'](f, LEFT+180, TOP+42, label, BLACK, WHITE))

        ui.move(LEFT+59, TOP+9)
        ui.wait('title hover', lambda f: title(f, True))
        ui.click(LEFT+59, TOP+9)
        select(0)
        ui.move(LEFT+99, TOP+50)
        select(1)
        ui.click(LEFT+99, TOP+50)
        result('Export')
        ui.click(LEFT+120, TOP+10)
        result('Action')
        print('PASS KTCC MenuBar hover, popup, mouse selection, direct command and BGRX restore')

        ui.key('m')
        select(1)
        for key, row in [('down', 2), ('home', 0), ('end', 2), ('up', 1), ('pgup', 0),
                         ('pgdn', 2)]:
            ui.key(key)
            select(row)
        ui.key('ret')
        result('Close')
        for key, label in [('esc', 'Cancel'), ('left', 'Left'), ('right', 'Right')]:
            ui.key('m')
            select(2)
            ui.key(key)
            result(label)
        ui.click(LEFT+60, TOP+10)
        select(2)
        ui.click(LEFT+240, TOP+110)
        result('Cancel')
        ui.click(LEFT+308, TOP-12)
        ui.wait('MenuBar closed', lambda f: not restored(f))
        print('PASS KTCC MenuBar hotkey, arrows, paging, Enter, Escape, sibling keys and outside click')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktmenu.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
