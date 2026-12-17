// Eolite.c FnProcess, EventPaste and EventPopinClickOkay. Eolite and
// KFM2 use the same native Eolite child for copy, move and deletion.
static long worker_pid;

static void launch_worker(unsigned action) {
    if (worker_pid) {status="Another file operation is running.";return;}
    Pane *source=panes+active;
    int remove=action==DELETE_ITEMS,named=0;
    const char *path=source->path;
    unsigned long expected=ft_seen;
    if (action!=PASTE_ITEMS) {
        if (action==COPY_AS || action==MOVE_AS) {
            Item *item=current();
            if (!item || item->parent) {status="Source changed.";return;}
            unsigned i=0;
            while (prompt[i] && prompt[i]==item->name[i]) ++i;
            named=prompt[i]!=item->name[i];
            action=action==COPY_AS?COPY_ITEMS:MOVE_ITEMS;
        }
        unsigned op=remove?FT_DELETE:action==MOVE_ITEMS?FT_MOVE:FT_COPY;
        if (!remove) path=panes[active^1].path;
        status=collect_file_list(source,op);
        if (status) return;
        if (!transfer->count) {status="Select a file or folder.";return;}
        if (named) {
            // Keep the source record intact for all metadata and alias checks.
            // A private single-item list has one extra NUL-terminated name.
            unsigned n=ft_name(prompt,sizeof prompt);
            if (!n || transfer->count!=1 ||
                !ft_join(ft_target,path,prompt,n) || n>=FT_CAP-ft_used) {
                status="Invalid or overlong destination name.";
                return;
            }
            transfer->op=op==FT_MOVE?FT_MOVE_AS:FT_COPY_AS;
            memcpy((char *)transfer+ft_used,prompt,n+1);
            ft_used+=n+1;
        }
        if (remove) {
            // Never treat an ordinary file list as a delete request.
            // The first path anchors the private deletion record.
            const char *first=ft_entry(transfer->first)->name;
            if (!ft_join(ft_source,transfer->directory,first,ft_length(first,PATH_LIMIT))) {
                status="Source path too long.";return;
            }
            path=ft_source;
        }
        expected=ft_revision()+1;
        if (ft_push(transfer,ft_used)) {status="Cannot publish selection.";return;}
    }
    if (expected!=ft_revision()) {
        status="Clipboard changed. Try again.";
        return;
    }
    char revision[24];
    decimal(revision,expected);
    int moving=transfer->op==FT_MOVE || transfer->op==FT_MOVE_AS;
    char *p=ft_append(dest_path,remove?"-d@":moving?"-v1@":"-v0@");
    p=ft_append(ft_append(p,revision)," ");
    long pid=-1;
    if (p-dest_path+ft_length(path,PATH_LIMIT)>=PATH_LIMIT)
        status="Path too long for background operation.";
    else {
        ft_append(p,path);
        pid=OS(SYS_PROCESS,26,"/PROGRAMS/EOLITE.BIN",dest_path,0);
        if (pid<=0) status="Could not start file operation.";
    }
    if (pid<=0) {
        if (action!=PASTE_ITEMS) ft_pop_at(expected);
        return;
    }
    worker_pid=pid;
    status="Background file operation started.";
    if (remove || action==MOVE_ITEMS) mark_items(source,0);
}
static int check_worker(void) {
    if (!worker_pid || dialog!=BROWSE) return 0;
    if (OS(SYS_PROCESS,5,worker_pid,0,0)==-12) return 0;
    worker_pid=0;
    status=0;
    refresh_pane(panes);
    if (DUAL_PANELS) refresh_pane(panes+1);
    last_click=0;
    return 1;
}
