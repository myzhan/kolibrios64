"""Build the Eolite KFM2 variant against the existing K64 file manager."""
import configparser
import os
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
KFM = HERE.parent / "kfm"
sys.path.insert(0, str(HERE.parents[1] / "tools"))
import cmm64
from native_fasm import compile_c, fasm_source

def icon_map():
    # Eolite include/icons.h uses one entry per extension, keeping both
    # sheets aligned. Include only the referenced 32px tiles in the binary.
    ini = configparser.ConfigParser()
    ini.read(HERE / "icon2ext.ini")
    def entries(section, limit):
        values = {}
        for index, names in ini.items(section):
            if not 0 <= int(index) < limit:
                raise ValueError("icon index outside the stock sheet")
            for ext in names.split(","):
                values[ext] = int(index)
        return values
    small, large = entries("icons18",75), entries("icons32",131)
    names = ["","<dir>","<up>"] + sorted((small.keys() | large.keys()) - {"<dir>","<up>"})
    if len(names)>256 or any(len(n)>7 for n in names):
        raise ValueError("icon map exceeds the extension table")
    ids = sorted(set(large.values()) | {95})
    table = ["static const struct { char ext[8]; unsigned char small,big; } types[] = {"]
    for name in names:
        table.append('    {"%s",%d,%d},' % (name,small.get(name,2),ids.index(large.get(name,95))))
    table += ["};", """
static unsigned icon_id(const char *name) {
    const char *ext=extension(name);
    if (ext!=name && *ext) {
        unsigned low=3,high=sizeof types/sizeof *types;
        while (low<high) {
            unsigned mid=(low+high)/2;
            int cmp=compare_text(ext,types[mid].ext);
            if (!cmp) return mid;
            if (cmp<0) high=mid; else low=mid+1;
        }
    }
    return 0;
}"""]
    return "\n".join(table), ids

def variant(single=False):
    # Keep the original manager unchanged. Only substitute the row geometry
    # and UI entry points. Fail visibly if an upstream hook moves.
    source = (KFM / "kfm.c").read_text().split('void kfm_main(',1)[0] + '#include "kfm2.h"\n'
    # Only KFM2 previews from this copy of the transfer validator. The
    # Eolite child checks each source again and handles existing targets.
    if not single:
        transfer = (KFM.parent/'common/file-transfer.h').read_text()
        before = ('    if(!exists) return "Destination already exists. No files overwritten.";\n'
                  '    if(exists!=-3) return "Cannot check destination.";')
        if transfer.count(before)!=1:
            raise ValueError('Clipboard destination checks changed')
        transfer = transfer.replace(before, '    if(exists && exists!=-3) return "Cannot check destination.";')
        source = source.replace('#include "../common/file-transfer.h"', transfer)
    source = 'enum { FT_DELETE=0x44454c, FT_COPY_AS=0x435059, FT_MOVE_AS=0x4d4f56, DUAL_PANELS='+str(int(not single))+' };\n' + source
    for before, after in [
        ('static const char *copy_file_list(Pane *pane, unsigned op) {',
         'static const char *collect_file_list(Pane *pane, unsigned op) {'),
        ('    return ft_publish();', """    return 0;
}
static const char *copy_file_list(Pane *pane, unsigned op) {
    const char *error=collect_file_list(pane,op);
    return error?error:ft_publish();"""),
        ('static void dialog_key(', 'static void launch_worker(unsigned action);\nstatic void dialog_key('),
        ('        paste_pass(0);', '        launch_worker(action);'),
        ('        start_batch(action);', '        launch_worker(action);'),
        ("LIST_TOP = 70, ROW_HEIGHT = 10,", "LIST_TOP = 56,"),
        ("#define LIST_HEIGHT", "static int large_icons;\n#define ROW_HEIGHT (large_icons ? 34 : 20)\n#define LIST_HEIGHT"),
        ("    if (sort == BY_SIZE", "    if (sort & 4) { const Item *t=a; a=b; b=t; sort &= 3; }\n    if (sort == BY_SIZE"),
        ("static void paint(void) {\n    paint_panels();",
         "static void draw_kfm2(void);\nstatic void draw_popup(void);\nstatic void paint(void) {\n    draw_kfm2();"),
        ("    paint_dialog();", "    draw_popup();"),
        ('#include "icons.h"', '#include "icons.h"\n'+icon_map()[0]),
        ("item->directory ? 0 : file_icon(item->name)", "item->directory ? 1 : icon_id(item->name)"),
        ("static int on_click(int packed) {",
         'static long worker_pid;\nstatic int select_click(Pane *,unsigned,unsigned);\nstatic int on_click(int packed) {'),
        ("    pane->selected = row;\n    long tick = clock_ticks();",
         "    if (select_click(pane,row,kfm_modifiers())) return 0;\n"
         "    pane->selected = row;\n    long tick = clock_ticks();"),
    ]:
        if source.count(before) != 1:
            raise ValueError(f"Classic KFM source changed at {before!r}")
        source = source.replace(before,after)
    # Only the native scrollbar/list and dialog hit tests are shared.
    # Classic KFM's toolbar overlaps the top row of the KFM2 list.
    start = source.index("    if (y >= FOOTER_Y)",source.index("static int on_click("))
    end = source.index("    if (y < LIST_TOP || y >= LIST_TOP + LIST_HEIGHT)",start)
    return source[:start] + """    unsigned which = x >= WIDTH / 2;
    int local_x = x - which * (WIDTH/2);
""" + source[end:]


def manager_source(app, backend):
    # Keep Pane and the transfer state in one translation unit with the
    # C-- event handlers so there is no duplicated structure ABI.
    shared = HERE.parent/'eolite'
    source = cmm64.read_source(shared/'file-actions.cmm')
    source += '\n' + cmm64.read_source(shared/'selection.cmm')
    source += '\n' + cmm64.read_source(shared/'worker-launch.cmm')
    source += '\n' + cmm64.read_source(app/(app.name+'.cmm'))
    for part in ('panel.cmm', 'pane-input.cmm', 'commands.cmm', 'idle.cmm', 'events.cmm'):
        source += '\n' + cmm64.read_source(shared/part)
    return backend + '\ntypedef unsigned char byte; typedef unsigned dword; typedef unsigned long qword;\n' + cmm64.translate(source)


def build_manager(app, backend, clang):
    with tempfile.TemporaryDirectory() as directory:
        path = Path(directory) / (app.name+'.c')
        path.write_text(manager_source(app, backend))
        flags = ("-I"+str(app), "-I"+str(KFM))
        output = fasm_source(compile_c(path,clang,extra_flags=flags),
                             app.name,"kfm_bss",read_only_tables=True)
        return output.replace("end virtual\n", "assert $ <= 0x1007ef000\nend virtual\n")


def generate(clang='clang'):
    return build_manager(HERE, variant(), clang)


if __name__ == "__main__":
    tiles = ["; Generated by generate.py from icon2ext.ini"]
    for i in icon_map()[1]:
        tiles.append(f"file '../../kernel/desktop/assets/dock-icons.bgra':{i}*4096,4096")
    (HERE/"large.inc").write_text("\n".join(tiles)+"\n")
    (HERE/"core.inc").write_text(generate(os.getenv("CLANG","clang")))
