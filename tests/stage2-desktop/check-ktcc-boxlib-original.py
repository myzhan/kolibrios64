#!/usr/bin/env python3
"""Compile the unmodified KTCC BoxLib sample and exercise lazy native binding."""
import argparse
import os
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE / 'check-ktcc-boxlib.py'))
ROOT, setup, ktcc, builder, runtime, LEFT, TOP, progress, text, pixel = (
    suite[key] for key in ('ROOT', 'setup', 'ktcc', 'builder', 'runtime', 'LEFT',
                           'TOP', 'progress', 'text', 'pixel'))

PROBE = r'''
#include <clayer/boxlib.h>
#include <stdio.h>
#include <stddef.h>
static check_box b = {(8<<16)+16,(7<<16)+18,4,0,0,0,"Test",0};
static scrollbar s = {15,300,120,20,0,2,100,10,0,1,2,3};
static char buffer[16];
static struct edit_box_t e = {100,0,0,1,2,3,4,5,15,buffer,NULL,ed_focus};
int main(void) {
    if (sizeof(check_box)!=40 || sizeof(edit_box)!=88 || sizeof(scrollbar)!=88 ||
        sizeof(progressbar)!=44 || offsetof(edit_box,text)!=40 ||
        offsetof(edit_box,flags)!=56 || offsetof(check_box,text)!=24) return 1;
    if (b.rect[0]!=16 || b.rect[1]!=8 || b.rect[2]!=18 || b.rect[3]!=7 ||
        b.left_s!=(8<<16)+16 || b.top_s!=(7<<16)+18 || b.ch_text_margin!=4) return 2;
    if (s.xsize!=15 || s.xpos!=300 || s.ysize!=120 || s.ypos!=20 ||
        s.back_color!=1 || s.front_color!=2 || s.line_color!=3 ||
        s.size_x!=15 || s.start_y!=20 || s.frnt_col!=2) return 3;
    if (e.color!=1 || e.shift_color!=2 || e.blur_border_color!=4 || e.text!=buffer) return 4;
    void (*init)(check_box *)=init_checkbox2;
    init(&b);
    edit_box_set_text(&e,"missing");
    if (b.size_of_str || e.size || kolibri_boxlib_init()) return 6;
    FILE *input=fopen("/lib/box.dat","rb"), *output=fopen("/lib/boxlib.k64","wbx");
    if (!input || !output) return 5;
    char block[512];
    size_t bytes;
    while ((bytes=fread(block,1,sizeof(block),input)))
        if (fwrite(block,1,bytes,output)!=bytes) return 7;
    if (ferror(input) || fclose(input) || fclose(output)) return 7;
    init(&b);
    if (b.size_of_str!=28) return 8;
    kolibri_boxlib_close();
    kolibri_boxlib_close();
    b.ch_text_margin=7;
    init(&b);
    if (b.size_of_str!=31) return 9;
    puts("BoxLib reload OK");
    return 0;
}
'''


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN','/PROGRAMS/TERM.BIN','/PROGRAMS/TCC.BIN','/LIB/BOXLIB.K64')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or p in paths}
    manifest['/LIB/BOX.DAT'] = manifest.pop('/LIB/BOXLIB.K64')
    reference = Path(os.environ.get('K64_KTCC_REFERENCE', ROOT.parent/'kolibrios/programs/develop/ktcc'))
    manifest['/B.C'] = reference / 'libc.obj/samples/clayer/boxlib.c'
    (work / 'probe.c').write_text(PROBE)
    manifest['/P.C'] = work/'probe.c'
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work/'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)
        for app in ('p', 'b'):
            run(f'tcc -Werror -o /{app}.bin /{app}.c')
            line(f'TCC: /{app}.bin')
            line('[Program exited] Status 0')
            ui.key('esc')
        run('term --exec /p.bin')
        line('BoxLib reload OK')
        line('[Program exited] Status 0')
        ui.key('esc')
        print('PASS BoxLib record layout, missing module, retry and reload')

        def visible(frame):
            return runtime['caption_at'](frame, 'Boxlib example', LEFT + 8, TOP - 20)

        run('/b.bin')
        ui.wait('unmodified BoxLib', lambda f: visible(f) and progress(f,0))
        for key in ('a', 'b', 'left', 'x', 'end'):
            ui.key(key)
        ui.wait('edit echo', lambda f: text(f,'axb'))
        ui.click(LEFT+56,TOP+125)
        ui.move(LEFT+300,TOP+250)
        ui.wait('checked label', lambda f: pixel(f,17,127)==bytes.fromhex('0000ff'))
        # This sample redraws duplicate output only on a key or redraw event.
        # The checkbox click also dropped the editor's focus.
        ui.key('y')
        ui.wait('unfocused editor', lambda f: text(f,'axb',True))
        ui.click(LEFT+100,TOP+70)
        ui.move(LEFT+300,TOP+250)
        ui.key('y')
        ui.wait('disabled duplicate', lambda f: text(f,'axby',True))
        ui.click(LEFT+621,TOP+266)
        ui.move(LEFT+300,TOP+250)
        ui.wait('track and progress', lambda f: progress(f,100))
        ui.click(LEFT+628,TOP-12)
        ui.wait('original sample closed', lambda f: not visible(f))
        print('PASS upstream KTCC BoxLib edit, duplicate, checkbox, scrollbar and progress')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-original-boxlib.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
