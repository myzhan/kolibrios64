// Eolite.c handle_param, EventPaste, EventPopinClickOkay and
// include/copy_and_delete.h. Run transfers in another native Eolite process.
// A delete selection is never a normal copy/cut list. The argument anchors
// its first record and UI launches also bind the exact clipboard revision.
static const char *delete_anchor;
static int stop_worker(int delay) {
    long events=OS(SYS_WAIT,1|2|16,delay,0,0);
    int stop=events<0 || (events&16);
    if (events&1) stop|=(text_key_event()>>32)==1;
    if (events&2) {
        unsigned long sample=nav_pointer();
        unsigned x=sample&65535,y=(sample>>16)&65535;
        if ((sample>>32)&256) stop|=x>=429 && x<529 && y>=154 && y<180;
    }
    return stop;
}
#include "conflict.h"
static const char *worker_list_target(unsigned *offset,unsigned next,const TransferItem *item) {
    resolution=0;
    if (deleting) {
        if (*offset==transfer->first && compare_text(delete_anchor,ft_source))
            return "Delete selection changed.";
        if (item->attr&1) return "Cannot delete a read-only item.";
        *offset=next;
        return 0;
    }
    const char *src=ft_source,*dst=ft_target;
    normalize_pair(&src,&dst);
    if (!compare_text(src,dst)) {
        if (worker_name) return "The destination is the source.";
        if (transfer->op!=FT_COPY) return "Cannot move an item onto itself.";
        // A copy to the same folder has NEW_ prepended to the basename.
        unsigned n=ft_length(ft_target,FT_PATH),name=ft_length(item->name,FT_PATH);
        if (n+4>=FT_PATH) return "Target path too long.";
        ft_append(ft_append(ft_target+n-name,"NEW_"),item->name);
    }
    if (item->attr&DIRECTORY) {
        unsigned i=0;
        while (src[i] && lower((unsigned char)src[i])==lower((unsigned char)dst[i])) i++;
        if (!src[i] && dst[i]=='/') return "Cannot copy a folder into itself.";
    }
    return 0;
}

// The regular KLF1 header and directory have already passed ft_snapshot.
// Only a pinned single-item job can carry a target name after its record.
// Trim the tail from the list before the shared two-pass walker checks it.
static const char *unpack_worker_name(unsigned mode) {
    const char *invalid="Invalid named transfer.";
    if (transfer->count!=1 || ft_used-transfer->first<=sizeof(TransferItem)) return invalid;
    const TransferItem *item=ft_entry(transfer->first);
    unsigned start=transfer->first+sizeof(*item);
    unsigned len=ft_name(item->name,ft_used-start);
    if (!len || len>=FT_PATH) return invalid;
    start+=ft_span(len);
    if (start>=ft_used) return invalid;
    const char *name=(const char *)transfer+start;
    unsigned n=ft_name(name,ft_used-start);
    if (!n || n>=FT_PATH || n+1!=ft_used-start) return invalid;
    worker_name=name;
    ft_used=start;
    transfer->op=mode;
    return 0;
}

// Accept original -d PATH, -v0 DIRECTORY and -v1 DIRECTORY. Bare -v
// followed by a directory infers copy/move from the native clipboard.
static const char *prepare_worker(const char *arg) {
    resolution=skipped=remembered=conflict_cancelled=0;
    worker_name=0;private_op=0;
    deleting=arg[1]=='d';
    const char *p=arg+2;
    int mode=deleting?FT_DELETE:0;
    if (!deleting && (*p=='0' || *p=='1')) mode=*p++=='0'?FT_COPY:FT_MOVE;
    int pinned=*p=='@';
    unsigned long expected=0;
    if (pinned) {
        ++p;
        if (*p<'0' || *p>'9') return "Invalid clipboard revision.";
        while (*p>='0' && *p<='9') {
            unsigned digit=*p++-'0';
            if (expected>(~0ul-digit)/10) return "Invalid clipboard revision.";
            expected=expected*10+digit;
        }
    }
    if (*p!=' ' || !*++p) return "Expected an absolute path.";
    unsigned n=ft_length(p,PATH_LIMIT);
    if (n==PATH_LIMIT || !ft_directory(p,n)) return "Invalid operation path.";
    if (pinned && !deleting && mode)
        private_op=mode==FT_MOVE?FT_MOVE_AS:FT_COPY_AS;
    const char *error=ft_snapshot(media_generation);
    if (error) return error;
    if (pinned && expected!=ft_seen) return "Clipboard changed. Try again.";
    if (private_op && transfer->op==private_op) {
        error=unpack_worker_name(mode);
        if (error) return error;
    }
    if (mode && mode!=transfer->op) return "Clipboard operation does not match.";
    if (deleting) {
        worker_path=transfer->directory;
        delete_anchor=p;
    } else {
        if (stat_path(p)!=1) return "Target folder not found.";
        worker_path=p;
        if (!worker_name && transfer->op==FT_MOVE && !compare_text(transfer->directory,p)) {
            ft_pop_at(ft_seen);
            return 0;
        }
    }
    paste_pass(0);
    if (worker_name) copy_text(batch.target_name,sizeof batch.target_name,worker_name);
    if (deleting) batch.op=DELETE_ITEMS;
    return 0;
}
static int worker_command(const char *arg) {
    if (*arg!='-' || (arg[1]!='d' && arg[1]!='v')) return 0;
    if (OS(SYS_SYSTEM,31,550|(192<<16),232|(238<<16),0)<0) return 1;
    OS(SYS_SYSTEM,72,1,0,0);
    long canvas=OS(SYS_SYSTEM,57,550*192*4,0,0);
    if (canvas<=0) return 1;
    frame=(unsigned *)canvas;
    client_width=550;client_height=192;
    volume_mask=read_volumes(&media_generation);
    const char *error=prepare_worker(arg);
    int running=dialog==PROGRESS,dirty=1;
    while (dialog==PROGRESS) {
        if (dirty) {
            kfm_box(0,0,WIDTH,HEIGHT,PANEL);
            paint_dialog();
            kfm_box(429,154,100,26,SELECTED);
            kfm_text(450,159,TEXT,"Cancel");
            present(WIDTH,HEIGHT);
        }
        int stop=stop_worker(batch.waiting?5:0);
        if (stop) {close_stream(1);break;}
        dirty=advance_batch();
        if (dialog!=PROGRESS) error=batch.reason;
    }
    if (((deleting && running) || worker_name) && ft_revision()==ft_seen) ft_pop_at(ft_seen);
    worker_name=0;private_op=0;
    if (error && !conflict_cancelled) {
        kfm_box(0,0,WIDTH,HEIGHT,PANEL);
        kfm_text(16,32,TITLE,"Eolite    File operation stopped");
        kfm_text(16,74,TEXT,error);
        kfm_text(16,130,MUTED,"Press a key to close.");
        present(WIDTH,HEIGHT);
        long events=OS(SYS_WAIT,1|16,-1,0,0);
        if (events>0 && (events&1)) text_key_event();
    }
    return 1;
}
