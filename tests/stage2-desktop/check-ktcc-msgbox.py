#!/usr/bin/env python3
"""Compile the original KTCC MsgBox example and test the three legacy entry points."""
import argparse
import os
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE / 'check-ktcc-clayer.py'))
ROOT, setup, ktcc, builder, caption = (
    suite[key] for key in ('ROOT', 'setup', 'ktcc', 'builder', 'caption'))
SAMPLE = '/KOLIBRIOS/DEVELOP/TCC/SAMPLES/CLAYER/MSGBOX.C'

# Keep controls separate to catch per-translation-unit dialog handles.
CONTROL = r'''
#include <clayer/msgbox.h>
volatile int choice;
static void first(void) { choice=1; }
static void second(void) { choice=2; }

void replace_dialog(msgbox *replacement) {
    msgbox_callback callbacks[]={choice ? first : NULL,second,NULL};
    mb_reinit(replacement);
    mb_setfunctions(callbacks);
}
'''

CLIENT = r'''
#include <clayer/msgbox.h>
#include <stdio.h>
extern volatile int choice;
void replace_dialog(msgbox *);
static msgbox first, invalid;

int main(void) {
    static const char text[]="Original\0Pick\0OK\0";
    memcpy(first.texts,text,sizeof(text));
    first.retval=1;
    memset(invalid.texts,'X',sizeof(invalid.texts));
    msgbox *next=kolibri_new_msgbox("Replacement","One\rTwo",1,"Left","Right");
    if (!next || kolibri_start_msgbox(&invalid,NULL)>=0) return 1;
    mb_create(&first,&first.top_stack);
    if (first.tid<=0 || kolibri_start_msgbox(next,NULL)>=0) return 2;
    replace_dialog(next);
    mb_reinit(&invalid);
    if (kolibri_wait_msgbox(&first)!=2 || first.retval!=1 || next->retval!=2 || choice!=2)
        return 3;
    if (first.tid || first.module || kolibri_wait_msgbox(next)!=-1) return 4;

    mb_create(&first,&first.top_stack);
    if (kolibri_wait_msgbox(&first)!=0 || choice!=2) return 5;
    first.retval=1;
    mb_create(&first,NULL);
    replace_dialog(next);
    mb_setfunctions(NULL);
    if (kolibri_wait_msgbox(next)!=1 || next->retval!=1 || choice!=2) return 6;
    free(next);
    FILE *f=fopen("/done","wb");
    if (!f || fputs("OK",f) || fclose(f)) return 7;
    return 0;
}
'''


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or p in (
        '/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN', '/LIB/MSGBOX.K64')}
    upstream = Path(os.environ.get('K64_KTCC_REFERENCE', ROOT.parent/'kolibrios/programs/develop/ktcc'))
    reference = upstream / 'libc.obj/samples/clayer/msgbox.c'
    if 'K64_KTCC_REFERENCE' in os.environ or reference.is_file():
        assert reference.read_text() == Path(files[SAMPLE]).read_text()
        manifest['/S.C'] = reference
    else:
        manifest['/S.C'] = files[SAMPLE]
    for name, content in (('M.C',CLIENT),('C.C',CONTROL)):
        (work/name).write_text(content)
        manifest['/'+name] = work/name
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest,include_roms=False)[0])
    art = work/'vm'
    with setup['machine'](art,bin_dir,disk,pcie=True):
        ui,run,line,_ = ktcc['compiler_session'](art,disk)
        for sources, name in (('/s.c','s'),('/m.c /c.c','m')):
            run(f'tcc -Werror {sources} -o /{name}.bin')
            line(f'TCC: /{name}.bin')
            line('[Program exited] Status 0')
            ui.key('esc')

        run('/s.bin')
        ui.wait('original non-terminated example',lambda f: caption(f,'Title',370,351))
        ui.click(512,401)
        ui.wait('sample closed after main',lambda f: not caption(f,'Title',370,351))
        print('PASS original KTCC MsgBox sample with implicit exit wait')

        run('/m.bin')
        ui.wait('two-line replacement',lambda f: caption(f,'Replacement',370,346))
        ui.key('right')
        ui.key('ret')
        ui.wait('reopened with original record',lambda f: caption(f,'Original',370,351))
        ui.key('esc')
        ui.wait('replaced after cancel',lambda f: caption(f,'Replacement',370,346))
        ui.key('left')
        ui.key('ret')
        ui.wait('replacement closed',lambda f: not caption(f,'Replacement',370,346))

        def complete(_):
            try:
                return ktcc['Fat32'](disk.read_bytes()).read('/DONE') == b'OK'
            except (ValueError, KeyError, FileNotFoundError):
                return False
        ui.wait('callbacks, result, release and reuse',complete)
        print('PASS cross-unit mb_create, mb_reinit, mb_setfunctions, invalid input and Esc')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-msgbox.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
