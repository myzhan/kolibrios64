#!/usr/bin/env python3
"""Compile a BoxLib FileBrowser in KTCC and exercise a real FAT32 directory."""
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
runtime = setup['RUNTIME']
TCC = '/KOLIBRIOS/DEVELOP/TCC/'
ARCHIVE = TCC + 'LIB/LIBBOX_LIB.A'
LEFT, TOP = 215, 124
BLACK, WHITE, SELECT, RED = (bytes.fromhex(rgb) for rgb in
                             ('000000', 'ffffff', 'bbddff', 'ff0000'))
NAMES = ('.', '..', 'ALPHA.TXT', 'BRAVO.BIN', 'CHARLIE.TXT',
         'DELTA.BIN', 'ECHO.TXT', 'ZULU.BIN')

CLIENT = r'''
#include <clayer/filebrowser.h>
#include <stdio.h>

static filebrowser fb;
static unsigned activated;
static unsigned char icons[4][8*8*3];
static char associations[] = "txt=3\r\n";

static void status(void)
{
    char s[72];
    if (fb.mouse_keys_delta == 3) {
        ++activated;
        fb.mouse_keys_delta = 0;
    }
    struct fsBDFE *entries = (struct fsBDFE *)((struct fs_dirheader *)fb.folder_data+1);
    unsigned selected = fb.selected_BDVK_adress-entries;
    unsigned n = sprintf(s, "%u/%u %u %u %s", selected, fb.start_draw_line,
                         fb.marked_counter, activated, fb.selected_BDVK_adress->fname);
    _ksys_draw_bar(12,108,400,16,0xffffff);
    _ksys_draw_text(s,12,108,n,0x10000000);
}

int main(void)
{
    if (version_FileBrowser != 0x10001 || sizeof(struct fsBDFE) != 304) return 1;
    struct fs_dirheader counts;
    struct fs_dirinfo request = {0};
    request.ppath = "/browse";
    request.retval = (uintptr_t)&counts;
    if (sf_file(1,&request) || counts.totl_blocks != 8 || counts.curn_blocks) return 2;
    request.size = counts.totl_blocks;
    struct fs_dirheader *data = malloc(sizeof(counts)+request.size*sizeof(struct fsBDFE));
    request.retval = (uintptr_t)data;
    if (!data || sf_file(1,&request) || data->curn_blocks != request.size) return 3;
    for (int i=0;i<4;i++) memset(icons[i], 0x11*(1+i), sizeof icons[0]);
    kolibri_filebrowser(&fb, (12<<16)|400, (12<<16)|80, (8<<16)|16, (8<<16)|8,
        icons, NULL, 24, associations, associations+sizeof(associations)-1,
        0, 0xbbddff, 0, 0xffffff, 0xff0000);
    fb.folder_data = data;
    fb.icon_count = 4;
    fb.line_size_y = 20;
    fb.select_panel_counter = 1;
    fb.mouse_key_delay = 120;
    _ksys_set_event_mask(KSYS_EVM_REDRAW|KSYS_EVM_BUTTON|KSYS_EVM_KEY|KSYS_EVM_MOUSE|
                         KSYS_EVM_MOUSE_FILTER);
    for (;;) {
        switch (_ksys_wait_event()) {
        case KSYS_EVENT_REDRAW:
            _ksys_start_draw();
            _ksys_create_window(215,100,440,200,"KTCC FileBrowser",0xffffff,0x34);
            fb.all_redraw = 1;
            FileBrowser_draw(&fb);
            fb.all_redraw = 0;
            _ksys_end_draw();
            break;
        case KSYS_EVENT_KEY:
            filebrowser_key(&fb,_ksys_get_key());
            break;
        case KSYS_EVENT_MOUSE:
            FileBrowser_mouse(&fb);
            break;
        case KSYS_EVENT_BUTTON:
            if (_ksys_get_button()==1) { free(data); return 0; }
            break;
        }
        if (fb.selected_BDVK_adress) status();
    }
}
'''


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN', ARCHIVE)
    manifest = {p: f for p, f in files.items() if p.startswith(TCC+'INCLUDE/') or p in paths}
    (work / 'b.c').write_text(CLIENT)
    manifest['/B.C'] = work / 'b.c'
    for name in NAMES[2:]:
        (work / name).write_bytes(b'a'*2048)
        manifest['/BROWSE/'+name] = work / name
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)
        run('tcc -Werror -MD -o /b.bin /b.c -lbox_lib')
        line('TCC: /b.bin')
        line('[Program exited] Status 0')
        ui.key('esc')
        volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
        assert ARCHIVE.encode() in volume.read('/B.D').upper().split()
        run('/b.bin')

        def text(f, x, y, label, ink=BLACK, paper=WHITE):
            return setup['MATCH'](f, LEFT+x, TOP+y, label, ink, paper)

        def pixel(f, x, y):
            i = 3*((TOP+y)*1024 + LEFT+x)
            return f[i:i+3]

        def expect(selected, top, marked=0, activated=0):
            status = f'{selected}/{top} {marked} {activated} {NAMES[selected]}'
            ui.wait(status, lambda f: text(f, 12, 108, status)
                    and pixel(f, 408, 12+(selected-top)*20) == SELECT)

        expect(0, 0)
        ui.wait('BDFE date, extension, binary size and icon mapping', lambda f:
                text(f, 23, 54, 'ALPHA') and text(f, 236, 54, 'TXT      2K 01.01.2026')
                and all(pixel(f, 15, 20+row*20) == bytes([n])*3
                        for row, n in enumerate((0x11, 0x22, 0x44, 0x33))))
        for key, selected, top in [('down', 1, 0), ('pgdn', 7, 4), ('pgup', 3, 0),
                                   ('up', 2, 0), ('end', 7, 4), ('home', 0, 0),
                                   ('z', 7, 4), ('a', 2, 2)]:
            ui.key(key)
            expect(selected, top)
        ui.key('insert')
        expect(3, 2, 1)
        ui.wait('marked filename', lambda f: text(f, 23, 14, 'ALPHA', RED))
        for key, count in [('kp_multiply', 6), ('kp_add', 7), ('kp_subtract', 0)]:
            ui.key(key)
            expect(3, 2, count)
        print('PASS FileBrowser directory, icons, columns, navigation, search and marks')

        ui.move(LEFT+160, TOP+56)
        runtime['monitor'](art, 'mouse_move 0 0 -1')
        expect(4, 3)
        runtime['monitor'](art, 'mouse_move 0 0 1')
        expect(3, 2)
        runtime['monitor'](art, 'mouse_button 2')
        time.sleep(.15)
        runtime['monitor'](art, 'mouse_button 0')
        expect(4, 2, 1)
        ui.click(LEFT+132, TOP+76)
        expect(5, 2, 1)
        ui.click(LEFT+132, TOP+76)
        expect(5, 2, 1, 1)
        ui.key('ret')
        expect(5, 2, 1, 2)
        ui.click(LEFT+428, TOP-12)
        ui.wait('closed', lambda f: not runtime['caption_at'](f, 'KTCC FileBrowser',
                                                            LEFT+8, TOP-20))
        print('PASS FileBrowser wheel, right-click marking, double click and Enter')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-fb.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
