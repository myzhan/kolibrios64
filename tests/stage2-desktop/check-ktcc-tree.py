#!/usr/bin/env python3
"""Link TreeList in the guest, check its 32-bit stream format and drive USB input."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
TCC = '/KOLIBRIOS/DEVELOP/TCC/'
LEFT, TOP = 215, 100 + 24

CLIENT = r'''
#include <clayer/tree_list.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>

static unsigned presses;
static void pressed(void) { ++presses; }

static void append(treelist *t, unsigned opt, const char *label)
{
    char b[8] = {0};
    strcpy(b, label);
    tl_node_add(t, opt, b);
    tl_cur_next(t);
}

static void exercise(void)
{
    treelist list = {0};
    treelist *t = &list;
    t->info_size = 8;
    t->info_max_count = 8;
    tl_data_init(t);
    assert(sizeof(treelist_node) == 20 && version_tree_list == 1);
    assert(get_font_size(0x12000000) == 0x180030);
    assert(get_font_size(0x01000000) == 0x0c0012);
    append(t, 0x43210000, "Root");
    append(t, 0x00010001, "Leaf");
    append(t, 0x00020000, "Other");
    assert(!tl_node_get_data(t));
    tl_cur_beg(t);
    treelist_node *a = tl_node_poi_get_info(t, 0);
    treelist_node *b = tl_node_poi_get_info(t, 1);
    treelist_node *c = tl_node_poi_get_info(t, 2);
    assert(a && b && c && a->type == 0x4321 && b->lev == 1 && c->lev == 0);
    tl_node_close_open(t);
    assert(a->clo == 1 && tl_node_poi_get_info(t, 1) == c);
    assert(tl_node_poi_get_next_info(t, a) == b);
    assert(!strcmp(tl_node_poi_get_data(t, b), "Leaf"));
    assert(!tl_node_poi_get_next_info(t, c));
    tl_cur_next(t);
    assert(!strcmp(tl_node_get_data(t), "Other"));

    unsigned char bytes[151];
    memset(bytes, 0xab, sizeof(bytes));
    assert(tl_save_mem(t, 0, bytes, 74) == TL_ERR_SAVE_MEMORY_SIZE && bytes[0] == 0xab);
    assert(!tl_save_mem(t, 0, bytes, 75));
    assert(tl_get_mem_size(t, bytes) == 74 && bytes[74] == 0 && bytes[75] == 0xab);
    FILE *f = fopen("/tree.dat", "rb");
    unsigned char gold[75];
    assert(f && fread(gold, 1, sizeof(gold), f) == sizeof(gold));
    fclose(f);
    assert(!memcmp(bytes, gold, sizeof(gold)));
    tl_node_set_data(t, "12345678");
    assert(!strcmp(tl_node_get_data(t), "1234567"));
    assert(tl_save_mem(t, 1, bytes, 148) == TL_ERR_SAVE_MEMORY_SIZE);
    assert(!tl_save_mem(t, 1, bytes, 149));
    assert(tl_get_mem_size(t, bytes) == 148 && !bytes[148] && bytes[149] == 0xab);
    assert(tl_load_mem(t, 1, bytes, 147) == TL_ERR_LOAD_CAPTION);
    assert(!strcmp(tl_node_get_data(t), "1234567"));
    bytes[4] = 7;
    assert(tl_load_mem(t, 0, bytes, 149) == TL_ERR_LOAD_INFO_SIZE);
    bytes[4] = 8;
    bytes[9] = 255;
    assert(tl_load_mem(t, 0, bytes, 149) == TL_ERR_LOAD_CAPTION);
    bytes[9] = 0;
    tl_info_clear(t);
    assert(!tl_load_mem(t, 0, gold, sizeof(gold)));
    assert(!strcmp(tl_node_get_data(t), "Other") && t->cur_pos == 1);
    assert(!tl_load_mem(t, 1, bytes, 149));
    assert(!strcmp(tl_node_get_data(t), "1234567"));
    tl_cur_next(t);
    assert(!tl_load_mem(t, TL_LOAD_MODE_ADD, gold, sizeof(gold)));
    assert(tl_load_mem(t, TL_LOAD_MODE_ADD, gold, sizeof(gold)) == TL_ERR_SAVE_MEMORY_SIZE);
    tl_cur_perv(t);
    assert(!strcmp(tl_node_get_data(t), "Other"));
    assert(t->cur_pos == 3 && t->ch_tim == 6);
    tl_info_clear(t);
    append(t, 0, "A");
    append(t, 0, "B");
    append(t, 0, "C");
    tl_cur_beg(t);
    tl_cur_next(t);
    tl_node_delete(t);
    assert(!strcmp(tl_node_get_data(t), "C"));
    tl_info_undo(t);
    assert(!strcmp(tl_node_get_data(t), "B"));
    tl_info_redo(t);
    tl_node_move_up(t);
    assert(!t->cur_pos && !strcmp(tl_node_get_data(t), "C"));
    tl_node_move_down(t);
    assert(t->cur_pos == 1 && !strcmp(tl_node_get_data(t), "C"));
    tl_info_undo(t);
    tl_info_undo(t);
    treelist_node_add(t, "Replace", 42, 0, 0);
    tl_info_redo(t);
    assert(t->ch_tim == 3 && !t->tim_undo && !strcmp(tl_node_get_data(t), "Replace"));
    assert(!strcmp(tl_node_poi_get_data(t, tl_node_poi_get_info(t, 2)), "B"));
    tl_node_lev_inc(t);
    tl_node_lev_inc(t);
    assert(tl_node_poi_get_info(t, 1)->lev == 1);
    tl_node_lev_dec(t);
    assert(tl_node_poi_get_info(t, 1)->lev == 0);
    tl_node_move_up(t);
    assert(t->cur_pos == 0 && !strcmp(tl_node_get_data(t), "Replace"));
    tl_node_move_down(t);
    assert(t->cur_pos == 1 && !strcmp(tl_node_get_data(t), "Replace"));
    tl_info_clear(t);
    t->style = TL_LISTBOX_MODE | TL_KEY_NO_EDIT;
    append(t, 0x102, "Flat");
    t->style |= TL_CURSOR_POS_LIMITED;
    tl_cur_beg(t);
    tl_key(t, 182 << 8);
    tl_cur_next(t);
    assert(!t->cur_pos && tl_node_poi_get_info(t, 0)->lev == 0);
    tl_data_clear(t);
    assert(!t->data_nodes && !t->data_info);
}

int main(void)
{
    exercise();
    void *focus = NULL;
    treelist *t = kolibri_new_treelist(240, 64, 0, 0x00100010, 8, 12, 0, 0, 0,
                                       &focus, 0xffffff, 0x999999, 0x10000000);
    assert(t);
    tl_data_init(t);
    t->on_press = pressed;
    focus = t;
    /* Populate before creating a visible client window. */
    t->width = 0;
    append(t, 0, "ROOT");
    append(t, 1, "CHILD");
    append(t, 0, "NEXT");
    append(t, 0, "FOUR");
    append(t, 0, "FIVE");
    tl_cur_beg(t);
    t->width = 240;
    t->style |= TL_CURSOR_POS_LIMITED;
    _ksys_set_event_mask(KSYS_EVM_REDRAW | KSYS_EVM_KEY | KSYS_EVM_BUTTON |
                         KSYS_EVM_MOUSE | KSYS_EVM_MOUSE_FILTER);
    for (;;) {
        switch (_ksys_get_event()) {
        case KSYS_EVENT_REDRAW:
            _ksys_start_draw();
            _ksys_create_window(215, 100, 320, 152, "TreeList", 0x888888, 0x34);
            treelist_draw(t);
            _ksys_end_draw();
            break;
        case KSYS_EVENT_MOUSE: tl_mouse(t); break;
        case KSYS_EVENT_KEY: treelist_key(t, _ksys_get_key()); break;
        case KSYS_EVENT_BUTTON:
            if (_ksys_get_button() == 1) {
                treelist_data_clear(t);
                free(t);
                return 0;
            }
            break;
        }
        if (presses) _ksys_draw_bar(20, 80, 16, 16, 0x00ff00);
    }
}
'''


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = {'/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN',
             '/LIB/BOXLIB.K64', TCC + 'LIB/LIBBOX_LIB.A'}
    manifest = {p: f for p, f in files.items() if p in paths or p.startswith(TCC + 'INCLUDE/')}
    (work / 'tree.c').write_text(CLIENT)
    manifest['/TREE.C'] = work / 'tree.c'
    data = struct.pack('<4sHIIIHHI', b'tree', 8, 3, 0, 1, 0, 0, 0)
    data += struct.pack('<IHBB8s', 2, 0x4321, 0, 1, b'Root')
    data += struct.pack('<IHBB8s', 3, 1, 1, 0, b'Leaf')
    data += struct.pack('<IHBB8s', 4, 2, 0, 0, b'Other') + b'\0'
    (work / 'tree.dat').write_bytes(data)
    manifest['/TREE.DAT'] = work / 'tree.dat'
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work / 'vm'
    black, white = bytes(3), b'\xff' * 3

    def label(frame, row, text, level=0):
        return setup['MATCH'](frame, LEFT+51+16*level, TOP+row*16, text, black, white)

    def pixel(frame, x, y):
        start = 3 * (1024 * (TOP+y) + LEFT+x)
        return frame[start:start+3]

    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)
        run('tcc -Werror -MD -o /tree.bin /tree.c -lbox_lib')
        line('TCC: /tree.bin')
        line('[Program exited] Status 0')
        ui.key('esc')
        volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
        assert (TCC + 'LIB/LIBBOX_LIB.A').encode() in volume.read('/TREE.D').upper().split()
        run('/tree.bin')
        ui.wait('TreeList data checks and render', lambda f: label(f, 0, 'ROOT')
                and label(f, 1, 'CHILD', 1) and pixel(f, 6, 8) == black)
        print('PASS KTCC TreeList traversal, edits, undo/redo, exact tree stream and malformed data')
        ui.key('spc')
        ui.wait('fold with Space', lambda f: label(f, 1, 'NEXT'))
        ui.click(LEFT + 24, TOP + 8)
        ui.move(LEFT + 285, TOP + 80)
        ui.wait('expand with mouse', lambda f: label(f, 1, 'CHILD', 1))
        ui.key('down')
        ui.wait('next child', lambda f: pixel(f, 6, 24) == black and pixel(f, 6, 8) == white)
        ui.key('left')
        ui.wait('decrease level', lambda f: label(f, 1, 'CHILD'))
        ui.key('right')
        ui.wait('increase level', lambda f: label(f, 1, 'CHILD', 1))
        ui.key('pgdn')
        ui.wait('last page', lambda f: label(f, 3, 'FIVE') and pixel(f, 6, 56) == black)
        ui.key('ret')
        ui.wait('Enter callback', lambda f: pixel(f, 28, 88) == bytes.fromhex('00ff00'))
        ui.click(LEFT + 308, TOP - 12)
        ui.wait('closed', lambda f: not label(f, 0, 'CHILD', 1))
        print('PASS KTCC TreeList USB keyboard, mouse, levels, scrollbar and Enter callback')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-tlt.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
