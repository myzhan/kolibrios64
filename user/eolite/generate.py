"""Build Eolite 5.34's single-panel front end on the KFM2 native port."""
import argparse
import os
from pathlib import Path
import re
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
DUAL = HERE.parent / 'kfm2'
kfm2 = runpy.run_path(str(DUAL / 'generate.py'))
KFM = kfm2['KFM']


def assets(source):
    # Original Eolite.c draws palette-indexed images, changing the first
    # two toolbar entries to match the system colors before each redraw.
    header = (source / 'images.h').read_text()
    lines = ['// Original Eolite imgs/images.h palette entries.']
    for stem, palette in [('toolbar', 'toolbar_pal'), ('blue_hl8', 'blue_hl_pal')]:
        data = (source / (stem + '.raw')).read_bytes()
        values = re.findall('0x[0-9a-fA-F]+', header.split(palette+'[]',1)[1].split('}',1)[0])
        if max(data) >= len(values):
            raise ValueError('palette too small')
        lines.append('static const unsigned ' + palette + '[] = {')
        for i in range(0,len(values),8):
            lines.append('    ' + ','.join(values[i:i+8]) + ',')
        lines.append('};')
    (HERE / 'palettes.h').write_text('\n'.join(lines)+'\n')
    for name in ('toolbar.raw','blue_hl8.raw','actions.raw'):
        (HERE / name).write_bytes((source / name).read_bytes())


def property_scan():
    # Reuse the same chunk budget, path bounds, handle eviction and parent
    # exclusion as the size counter. Counting alone never writes metadata.
    scan = (KFM / 'info.h').read_text()
    for old, new in [
        ('    info.marked = marked_count(pane);', """    info.marked = marked_count(pane);
    attributes_begin(pane,info.marked);"""),
        ('    ++frame->consumed;', """    ++frame->consumed;
    if (attrs.applying && !attributes_child(entry)) {
        totals.partial=1;
        return;
    }"""),
        ('        if (item->directory) {', """        if (attrs.applying) {
            if (!attributes_write(source_path,item->attributes)) {
                totals.partial=1;
                continue;
            }
            if (!attrs.recursive) continue;
        }
        if (item->directory) {"""),
    ]:
        if scan.count(old)!=1:
            raise ValueError('KFM properties hook changed: '+old)
        scan=scan.replace(old,new)
    return '#include "properties.h"\n'+scan


def variant():
    # KFM2 is Eolite's dual-panel mode. Reuse its icon map, settings,
    # dialogs and keyboard commands. Swap in the single-panel geometry
    # and route navigation through the history/path handlers.
    source = kfm2['variant'](single=True)
    # Keep native file-list validation, including all length and source
    # stamp checks. Only the deletion worker can consume a delete selection.
    transfer = (KFM.parent/'common/file-transfer.h').read_text()
    transfer = transfer.replace('static TransferHeader *transfer;', """static int deleting;
static unsigned private_op;
static const char *worker_name;
static const char *worker_list_target(unsigned *offset,unsigned next,const TransferItem *item);
static const char *worker_conflict(const TransferItem *item,const unsigned long *target);
static TransferHeader *transfer;""")
    transfer = transfer.replace('(transfer->op!=FT_MOVE && transfer->op!=FT_COPY)',
                                '(deleting ? transfer->op!=FT_DELETE : (transfer->op!=FT_MOVE && transfer->op!=FT_COPY && '
                                '(!private_op || transfer->op!=private_op)))')
    # Build the real target before checking length or conflicts, including
    # when the original filename would not have fit in the destination.
    transfer = transfer.replace('!ft_join(ft_target,dest,e->name,len)',
                                '!ft_join(ft_target,dest,worker_name?worker_name:e->name,'
                                'worker_name?ft_length(worker_name,FT_PATH):len)')
    transfer = transfer.replace('    long exists=ft_stat(ft_target,info);', """    const char *error=worker_list_target(offset,at,e);
    if(error || deleting) return error;
    long exists=ft_stat(ft_target,info);""")
    start = transfer.index('    if(!exists) return "Destination already exists.')
    stop = transfer.index('    *offset=at;',start)
    transfer = transfer[:start]+"""    if(!exists) {
        error=worker_conflict(e,info);
        if(error) return error;
    } else if(exists!=-3) return "Cannot check destination.";
""" +transfer[stop:]
    # Insert the worker's explicit skip/replace choice after normal validation
    # and before native create-only tree/file streaming. Keep cursor handling,
    # cancellation, completion and ordinary transfers in the shared code.
    scheduler = (KFM.parent/'common/file-batch.h').read_text()
    condition = 'if (!error && batch.applying && (attr & DIRECTORY) &&'
    if scheduler.count(condition)!=1:
        raise ValueError('KFM batch hook changed')
    scheduler = scheduler.replace(condition, """if (!error && batch.applying && batch.paste && resolution) {
        error=apply_resolution();
    } else """+condition)
    scheduler = scheduler.replace('if (batch.op == MOVE_ITEMS) ft_pop_at(ft_seen);',
                                  'if (batch.op == MOVE_ITEMS && skipped < batch.count) ft_pop_at(ft_seen);')
    batch = (KFM/'batch.h').read_text().replace('    load_pane(panes + 1);','')
    batch = batch.replace('    load_pane(panes);','    if (panes) load_pane(panes);')
    batch = batch.replace('return panes[active].path;', 'return panes ? panes[active].path : worker_path;')
    batch = batch.replace('#include "../common/file-batch.h"',scheduler)
    batch = """static const char *worker_path;
static unsigned resolution,skipped;
static const char *apply_resolution(void);
""" + batch
    header = (DUAL/'kfm2.h').read_text()
    header = header[:header.index('static void draw_directory(')] + header[header.index('static void begin_parents('):]
    header = header.replace('KFM2.BIN','EOLITE.BIN')
    header = (header[:header.index('static const char *const option_labels')]
              + 'static unsigned choice;\n'
              + header[header.index('static unsigned ends'):])
    header = header[:header.index('static const char config_path')] + header[header.index('extern const unsigned char *kfm2_devices'):]
    header = (header[:header.index('static void apply_settings')]
              + '#include "settings.h"\n'
              + header[header.index('static void box_button'):])
    header = header.replace('pressed ? 0xb5d9ed : 0xf3efe9','pressed ? colors.pressed : colors.button')
    header = header.replace('w,h,EDGE','w,h,colors.edge')
    for _ in range(2):
        at = header.index('    if (dialog==OPTIONS) {')
        header = header[:at]+header[header.index('    if (dialog==ANCESTORS) {',at):]
    header = header.replace('choice=0; pending=settings; dialog=OPTIONS;', 'begin_options();')
    header = header.replace('dialog==OPTIONS || dialog==ANCESTORS','dialog==ANCESTORS')
    header = header.replace('dialog==OPTIONS?3:parents','parents')
    at = header.index('        else if (key==0x39 && dialog==OPTIONS)')
    header = header[:at]+'        else if (key==0x1c) choose_parent();\n'+header[header.index('        if (choice<first_parent)',at):]
    header = header[:header.index('    if (dialog!=BROWSE || (y>=LIST_TOP')]+'    return on_click(xy);\n}\n'
    header = header.replace('return 4+active*(WIDTH/2)+DDW+4;', 'return 246;')
    header = header.replace('PANE_WIDTH-DDW-4','WIDTH-278')
    header = header.replace('case 5: begin_action(COPY_ITEMS);', 'case 5: refresh_pane(panes);')
    header = header.replace('case 6: begin_action(MOVE_ITEMS);', 'case 6:')
    name_edit = (KFM/'name-edit.h').read_text().replace('540, 22','508, 22').replace('446,','436,').replace('110, 24','90, 24').replace('476,','457,')
    for old, new in [
        ('#define PANE_WIDTH (WIDTH/2-8)', '#define PANE_WIDTH (WIDTH-194)'),
        ('HEIGHT-50-LIST_TOP','HEIGHT-18-LIST_TOP'),
        ('LIST_TOP = 56,','LIST_TOP = 57,'),
        ('static int large_icons;', 'static int large_icons,row_height;'),
        ('large_icons ? 34 : 20','row_height'),
        ('#include "info.h"',property_scan()),
        ('static void paint_info(void) {', '#include "property-dialog.h"\nstatic void paint_info(void) {'),
        ('    if (info.running) dialog_text(16, 140, MUTED, "Counting... Esc cancels.");\n'
         '    else if (totals.partial) dialog_text(16, 140, MARKED, "Some entries could not be counted.");',
         '    paint_properties();'),
        ('dirty |= advance_info();','dirty |= properties_step();'),
        ('DIALOG_W = 576','DIALOG_W = 544'),
        ('NAME_CELLS = 66','NAME_CELLS = 62'),
        ('#include "name-edit.h"',name_edit),
        ('x >= 446 && x < 556','x >= 436 && x < 526'),
        ('x >= 16 && x < 556','x >= 16 && x < 524'),
        ('    long base = create_canvas(2 * sizeof(Pane),800,440,704,320);',
         '    read_preferences();\n    long base = create_canvas(2 * sizeof(Pane),win_w,win_h,550,320);'),
        # Right presses wake EVENT_AUX_POINTER, independently of left presses.
        ('11 | 512 |', '11 | 4 | 16 | 512 | 2048 |'),
        ('(events & 2) || scroll_pane', '(events & (2 | 4)) || middle_down || scroll_pane'),
        ('scroll_pane >= 0 ? 1 : 20', 'middle_down || scroll_pane >= 0 ? 1 : 20'),
        ('        if (dirty) paint();', '''        if (idle_refresh(events || dirty)) dirty=1;
        if (dirty) paint();'''),
        ('        int dirty = update_media() | check_worker();',
         '        if (events & 16) return;\n        int dirty = update_media() | check_worker() | (events & 2048);'),
        ('    unsigned which = x >= WIDTH / 2;\n    int local_x = x - which * (WIDTH/2);',
         '    unsigned which = 0;\n    int local_x = x - 192 + 4;'),
        ('Pane *pane = &panes[x >= WIDTH/2];','Pane *pane = panes;'),
        ('dialog == BROWSE && x < WIDTH && y >= LIST_TOP',
         'dialog == BROWSE && x >= 192 && x < WIDTH && y >= LIST_TOP'),
        ('    set_volume(&panes[1], volume);',''),
        ('#include "../common/file-transfer.h"', transfer),
        ('#include "batch.h"', batch),
        ('void kfm_main(const char *arg) {', 'void kfm_main(const char *arg) {\n    if (worker_command(arg)) return;'),
        ('    if (*arg == \'/\' || (*arg >= \'0\' && *arg < \'0\'+PHYSICAL_VOLUMES && arg[1] == \':\'))\n        open_initial_directory(&panes[0], arg);',
         '    open_argument(arg);'),
        ('    draw_kfm2();','    draw_eolite();'),
        ('static void draw_kfm2(void);','static void draw_eolite(void);'),
        ('    draw_popup();','    draw_eolite_dialog();'),
        ('static void draw_popup(void);','static void draw_eolite_dialog(void);'),
        ('#include "kfm2.h"',header+'\n#include "eolite.h"'),
        ('if (key_kfm2(raw, (unsigned)packed, kfm_modifiers()))','if (eolite_key(raw, (unsigned)packed, kfm_modifiers()))'),
        ('if (xy >= 0 && (buttons & 256)) {',
         'dirty |= middle_gesture(xy,buttons);\n'
         '            if (xy >= 0 && (buttons & 512) && dialog == BROWSE) {\n'
         '                scroll_pane = -1; eolite_context(xy); dirty = 1;\n'
         '            } else if (xy >= 0 && (buttons & 256)) {'),
        ('if (click_kfm2(xy))','if (eolite_click(xy))'),
    ]:
        if source.count(old)!=1:
            raise ValueError('KFM2 hook changed: '+old)
        source=source.replace(old,new)
    return source.replace('dialog_y()+82, 544','dialog_y()+82, 512').replace('dialog_y()+105, 544','dialog_y()+105, 512')


if __name__ == '__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--assets',type=Path,help='Refresh the checked-in images from eolite/imgs')
    args=parser.parse_args()
    if args.assets:
        assets(args.assets)
    with tempfile.TemporaryDirectory() as directory:
        path=Path(directory)/'eolite.c'
        path.write_text(variant())
        flags=('-I'+str(HERE),'-I'+str(KFM))
        code=kfm2['compile_c'](path,os.getenv('CLANG','clang'),extra_flags=flags)
        asm=kfm2['fasm_source'](code,'eolite','kfm_bss',read_only_tables=True)
        (HERE/'core.inc').write_text(asm.replace('end virtual\n','assert $ <= 0x1007ef000\nend virtual\n'))
