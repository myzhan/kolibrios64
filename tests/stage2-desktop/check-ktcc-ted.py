#!/usr/bin/env python3
"""Compile an editor client in KolibriOS64 and compare its files off-line."""
import argparse
import lzma
from pathlib import Path
import runpy
import tempfile
from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
kp = runpy.run_path(str(HERE / 'check-kpack.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
TCC = '/KOLIBRIOS/DEVELOP/TCC/'

CLIENT = r'''
#include <clayer/t_edit.h>
#include <stdio.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { printf("TED failed line %d\n", __LINE__); return 1; } } while (0)
static unsigned miss, errors;
static void absent(tedit *t) { ++miss; }
static void bad_save(tedit *t) { if (t->err_save) ++errors; }
static char block[33000];
static tedit e, other;
int main(void)
{
    const unsigned edit = TED_CHANGE_TIME | TED_MOVE_CURSOR;
    tedit *t = &e;
    t->max_chars = 4;
    t->increase_size = 8;
    t->fun_find_err = absent;
    t->fun_save_err = bad_save;
    CHECK(version_text_edit == 6 && ted_init(t) && !ted_can_save(t));
    CHECK(ted_text_add(t, "abc", 3, edit));
    ted_position(t, 2, 4);
    CHECK(ted_text_add(t, "X", 1, edit));
    CHECK(!strcmp(t->tex, "abc\r\r    X") && t->cur_x + t->scr_h->position == 5);
    CHECK(ted_but_undo(t) && !strcmp(t->tex, "abc"));
    CHECK(ted_but_redo(t) && !strcmp(t->tex, "abc\r\r    X"));
    CHECK(ted_but_undo(t) && !ted_save_file(t, NULL, "/one.out"));
    CHECK(!ted_can_save(t) && ted_but_redo(t) && ted_can_save(t));
    CHECK(ted_but_undo(t) && !ted_can_save(t));
    CHECK(ted_text_add(t, "Y", 1, edit) && !ted_but_redo(t));
    CHECK(!strcmp(t->tex, "abc\r\r    Y") && ted_can_save(t));
    CHECK(!ted_save_file(t, NULL, "/two.out"));
    CHECK(ted_but_undo(t) && ted_text_add(t, "Z", 1, edit));
    CHECK(ted_can_save(t) && !ted_but_redo(t));
    CHECK(ted_save_file(t, NULL, "/missing/x") && errors == 1 && ted_can_save(t));
    CHECK(ted_open_file(t, NULL, "/missing") && !strcmp(t->tex, "abc\r\r    Z"));
    CHECK(!ted_open_file(t, NULL, "/in.txt") && !ted_can_save(t) && !ted_but_undo(t));
    CHECK(!strcmp(t->tex, "Aba abA\rword_2\rAba\rEnd"));
    ted_go_to_position(t, 2, 3);
    ted_but_select_word(t);
    CHECK(ted_is_select(t) && t->sel_y0 == 1 && t->sel_x0 == 0 && t->sel_x1 == 6);
    CHECK(ted_but_sumb_upper(t) == 4 && !memcmp(t->tex + 8, "WORD_2", 6));
    CHECK(ted_but_reverse(t) == 6 && !memcmp(t->tex + 8, "2_DROW", 6));
    CHECK(ted_but_sumb_lover(t) == 4 && !memcmp(t->tex + 8, "2_drow", 6));
    CHECK(ted_but_undo(t) && ted_but_undo(t) && ted_but_undo(t) && !ted_can_save(t));
    t->buffer_find = "aba";
    CHECK(!ted_but_find(t, TED_FIND_FIRST) && miss == 1);
    CHECK(!ted_but_find(t, TED_FIND_FIRST | TED_FIND_SILENT) && miss == 1);
    CHECK(ted_but_find(t, TED_FIND_FIRST | TED_FIND_NOCASE) && t->sel_x0 == 0);
    CHECK(ted_but_find(t, TED_FIND_NEXT | TED_FIND_NOCASE) && t->sel_x0 == 4);
    CHECK(ted_but_find(t, TED_FIND_PREV | TED_FIND_NOCASE) && t->sel_x0 == 0);
    ted_unselect(t);
    CHECK(ted_but_replace(t, "XY", TED_FIND_FIRST | TED_FIND_NOCASE, 1));
    CHECK(ted_but_replace(t, "Z", TED_FIND_NEXT | TED_FIND_NOCASE, 0));
    CHECK(!strcmp(t->tex, "XY Z\rword_2\rAba\rEnd"));
    CHECK(ted_but_undo(t) && !ted_can_save(t) && !strcmp(t->tex, "Aba abA\rword_2\rAba\rEnd"));
    CHECK(ted_but_redo(t) && !strcmp(t->tex, "XY Z\rword_2\rAba\rEnd"));
    puts("TED history and find OK");

    t->sel_y0 = 1; t->sel_x0 = 4; t->sel_y1 = 0; t->sel_x1 = 1;
    CHECK(ted_but_cut(t) && !strcmp(t->tex, "X_2\rAba\rEnd"));
    CHECK(!strcmp((char *)t->buffer + 12, "Y Z\r\nword"));
    CHECK(ted_init(&other));
    CHECK(k64_call(13, 131, (long)"skip", 4, 2) >= 0);
    CHECK(k64_call(13, 6, (long)"raw", 3, 2) >= 0);
    CHECK(ted_but_paste(&other) && !strcmp(other.tex, "Y Z\rword"));
    CHECK(ted_but_paste(t) && !strcmp(t->tex, "XY Z\rword_2\rAba\rEnd"));
    CHECK(!ted_save_file(t, NULL, "/clip.out"));
    ted_clear(t, 1);
    CHECK(ted_text_add(t, "\xa0\xe0\xf1", 3, edit));
    ted_select_all(t);
    CHECK(ted_but_sumb_upper(t) == 3 && !memcmp(t->tex, "\x80\x90\xf0", 3));
    CHECK(ted_but_sumb_lover(t) == 3 && !memcmp(t->tex, "\xa0\xe0\xf1", 3));
    unsigned char table[256] = {0};
    table[0xe0] = 'R';
    CHECK(ted_but_convert_by_table(t, table) == 1 && t->tex[1] == 'R');
    ted_delete(&other);
    memset(&other, 0, sizeof other);
    other.max_chars = 3;
    other.buffer_size = 14;
    CHECK(ted_init(&other) && ted_text_add(&other, "abc", 3, edit));
    ted_select_all(&other);
    CHECK(!ted_but_cut(&other) && !ted_text_add(&other, "d", 1, edit));
    CHECK(!strcmp(other.tex, "abc") && other.tim_ch == 1);
    ted_delete(&other);
    puts("TED clipboard and CP866 OK");

    CHECK(!ted_open_file(t, NULL, "/plain.kp") && !strcmp(t->tex, "packed\rline"));
    CHECK(ted_open_file(t, NULL, "/bad.kp") && !strcmp(t->tex, "packed\rline"));
    CHECK(!ted_open_file(t, NULL, "/call.kp") && !ted_save_file(t, NULL, "/call.out"));
    CHECK(!ted_open_file(t, NULL, "/jump.kp") && !ted_save_file(t, NULL, "/jump.out"));
    ted_clear(t, 0);
    memset(block, 'q', sizeof block);
    CHECK(ted_text_add(t, block, sizeof block, edit));
    CHECK(!ted_save_file(t, NULL, "/large.out"));
    ted_clear(t, 0);
    CHECK(!ted_save_file(t, NULL, "/empty.out"));
    CHECK(!ted_open_file(t, NULL, "/large.out") && t->length == sizeof block);
    CHECK(!memcmp(t->tex, block, sizeof block));
    ted_delete(t);
    puts("TED KPCK and storage OK");
    return 0;
}
'''


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = {'/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN',
             '/LIB/BOXLIB.K64', TCC + 'LIB/LIBBOX_LIB.A'}
    manifest = {p: f for p, f in files.items() if p in paths or p.startswith(TCC + 'INCLUDE/')}
    text = b'packed\r\nline'
    packed = kp['from_raw'](lzma.compress(text, format=lzma.FORMAT_RAW,
                                        filters=kp['filters']), len(text))
    call, call_data = kp['branch_fixture'](65)
    jump, jump_data = kp['branch_fixture'](129)
    for name, data in {'/TED.C': CLIENT.encode(), '/IN.TXT': b'Aba abA\r\nword_2\nAba\rEnd',
                       '/PLAIN.KP': packed, '/BAD.KP': packed[:16],
                       '/CALL.KP': call, '/JUMP.KP': jump}.items():
        source = work / name[1:]
        source.write_bytes(data)
        manifest[name] = source
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    with setup['machine'](work / 'vm', bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](work / 'vm', disk)
        run('tcc -Werror -o /t.bin /ted.c -lbox_lib')
        line('TCC: /t.bin')
        line('[Program exited] Status 0')
        ui.key('esc')
        run('term --exec /t.bin')
        for msg in ('TED history and find OK', 'TED clipboard and CP866 OK', 'TED KPCK and storage OK'):
            line(msg)
            print('PASS', msg)
        line('[Program exited] Status 0')
    volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
    for name, data in {'ONE': b'abc', 'TWO': b'abc\r\r    Y', 'CLIP': b'XY Z\rword_2\rAba\rEnd',
                       'CALL': call_data, 'JUMP': jump_data, 'LARGE': b'q'*33000, 'EMPTY': b''}.items():
        assert volume.read('/' + name + '.OUT') == data, name
    print('PASS independent FAT32 readback of seven files including both branch filters')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-ted.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
