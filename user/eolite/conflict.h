// The original progress dialog offers replacement, skip and a per-job
// remember checkbox. Never replace a directory or a second selected source.
enum { SKIP_CONFLICT=1, REPLACE_CONFLICT, MERGE_FOLDERS, COPY_REPLACE=22, MOVE_REPLACE=23 };
static unsigned remembered,conflict_cancelled;
static void normalize_pair(const char **src,const char **dst) {
    // Drive-qualified and unqualified spelling of the same mounted volume.
    if ((*src)[1]!=':' && (*dst)[1]!=':') return;
    long a=OS(SYS_VOLUMES,VOLUMES_PATH,*src,0,0);
    long b=OS(SYS_VOLUMES,VOLUMES_PATH,*dst,0,0);
    if (a<0 || a!=b) return;
    if ((*src)[1]==':') *src+=2;
    if ((*dst)[1]==':') *dst+=2;
}
static int targets_selection(void) {
    // This runs only in the application pass, after the complete list has
    // passed the shared KLF1 boundary, path and source stamp checks.
    const char *src=ft_source,*dst=ft_target;
    normalize_pair(&src,&dst);
    unsigned base=ft_length(src,FT_PATH);
    while (base && src[base-1]!='/') base--;
    for (unsigned i=0;i<base;i++)
        if (lower((unsigned char)src[i])!=lower((unsigned char)dst[i])) return 0;
    unsigned at=transfer->first;
    for (unsigned i=0;i<transfer->count;i++) {
        const TransferItem *candidate=ft_entry(at);
        if (!compare_text(candidate->name,dst+base)) return 1;
        at+=sizeof *candidate+ft_span(ft_length(candidate->name,FT_PATH));
    }
    return 0;
}
static unsigned conflict_dialog(const char *blocked) {
    if (remembered==SKIP_CONFLICT || (remembered==REPLACE_CONFLICT && !blocked)) return remembered;
    int remember=0;
    for (;;) {
        char name[64*4+1];
        clipped(name,ft_target,64);
        kfm_box(0,0,WIDTH,HEIGHT,PANEL);
        kfm_text(18,15,TITLE,"Destination already exists");
        kfm_text(18,44,TEXT,name);
        kfm_text(18,75,MARKED,blocked?blocked:"Replace this file?");
        kfm_text(18,106,TEXT,remember?"[x] Remember choice (Space)":"[ ] Remember choice (Space)");
        for (int i=0;i<3;i++) kfm_box(18+172*i,141,164,30,!i && blocked?BACK:SELECTED);
        kfm_text(36,148,blocked?MUTED:TEXT,"Replace (R)");
        kfm_text(218,148,TEXT,"Skip (S)");
        kfm_text(383,148,TEXT,"Cancel (Esc)");
        present(WIDTH,HEIGHT);
        long events=OS(SYS_WAIT,1|2|16,-1,0,0);
        if (events<0 || (events&16)) return 0;
        unsigned action=0;
        if (events&1) {
            unsigned raw=text_key_event()>>32;
            if (raw==1) return 0;
            if (raw==0x39) remember=!remember;
            if (raw==0x13 && !blocked) action=REPLACE_CONFLICT;
            if (raw==0x1f) action=SKIP_CONFLICT;
        }
        if (events&2) {
            unsigned long sample=nav_pointer();
            unsigned x=sample&65535,y=(sample>>16)&65535;
            if ((sample>>32)&256) {
                if (x>=18 && x<240 && y>=102 && y<128) remember=!remember;
                if (y>=141 && y<171) {
                    if (x>=18 && x<182 && !blocked) action=REPLACE_CONFLICT;
                    if (x>=190 && x<354) action=SKIP_CONFLICT;
                    if (x>=362 && x<526) return 0;
                }
            }
        }
        if (action) {
            remembered=remember?action:0;
            return action;
        }
    }
}
static const char *worker_conflict(const TransferItem *item,const unsigned long *target) {
    if (panes || !batch.applying) return 0; // preview never asks or changes files
    int selected=!info.depth && targets_selection();
    if ((target[1]&DIRECTORY) && (item->attr&DIRECTORY) && !(target[1]&1) && !selected) {
        resolution=MERGE_FOLDERS;
        return 0;
    }
    const char *blocked=selected?"The destination is also a selected source." :
                        target[1]&1?"The destination is read-only." :
                        (target[1]&DIRECTORY || item->attr&DIRECTORY)?"Folders cannot be replaced." : 0;
    resolution=conflict_dialog(blocked);
    if (!resolution) {conflict_cancelled=1;return "Cancelled.";}
    if (ft_revision()!=ft_seen) return "Clipboard changed. Paste again.";
    if (resolution==SKIP_CONFLICT) return 0;
    // The user can leave this dialog open while either file changes.
    unsigned long now[8];
    if (ft_stat(ft_source,now) || now[0]!=item->size || now[1]!=item->attr ||
        (unsigned)now[2]!=item->modified) return "Source changed. Copy the selection again.";
    if (ft_stat(ft_target,now) || now[0]!=target[0] || now[1]!=target[1] ||
        now[2]!=target[2]) return "Destination changed. Paste again.";
    return 0;
}
static const char *replace_file(void) {
    // Kernel replacement publishes the complete file before retiring the old
    // chain or the source of a move, and checks resolved FAT entry identity.
    unsigned op=batch.op==MOVE_ITEMS?MOVE_REPLACE:COPY_REPLACE;
    long rc=kfm_mutate(op,source_path,dest_path,batch.generation);
    if (rc==MOVE_PARTIAL) return "Destination saved. Check source.";
    return rc?"Could not replace the destination.":0;
}

#include "merge.h"
static const char *apply_resolution(void) {
    if (resolution==SKIP_CONFLICT) {skipped++;return 0;}
    if (resolution==MERGE_FOLDERS) return merge_folders();
    return replace_file();
}
