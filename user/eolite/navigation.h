// Eolite.c ProceedMouseGestures. The original compares the dominant axis
// with a 150-pixel horizontal or 100-pixel upward movement in client space.
static int middle_down,middle_x,middle_y;
static int middle_gesture(int xy,unsigned buttons) {
    if (dialog!=BROWSE || xy<0 || (buttons&(1|2|256|512))) {
        middle_down=0;
        return 0;
    }
    int x=xy&65535,y=(unsigned)xy>>16;
    if (buttons&1024) {
        middle_x=x; middle_y=y;
        middle_down=(buttons&4)!=0;
        scroll_pane=-1;
        last_click=0;
        return 0;
    }
    if (!middle_down) return 0;
    int dx=x-middle_x,dy=y-middle_y;
    if (!(buttons&4)) middle_down=0;
    if (__builtin_abs(dx)>__builtin_abs(dy)) {
        if (__builtin_abs(dx)<=150) return 0;
        history_go(dx>0);
    } else {
        if (dy>=-100) return 0;
        go_parent(panes);
    }
    // One transition per press, even across multiple polling intervals.
    middle_down=0;
    return 1;
}

// EventRefreshDisksAndFolders: query the number of visible records after
// 150 idle ticks. Do not invalidate an active multi-file selection or
// compete with the background worker's own refresh on completion.
extern long folder_count(const char *path);
static int idle_refresh(int busy) {
    static unsigned long last;
    unsigned long now=clock_ticks();
    if (busy || dialog!=BROWSE || scroll_pane>=0 || middle_down || worker_pid) {
        last=now;
        return 0;
    }
    if (now-last<150) return 0;
    last=now;
    if (panes->truncated || !panes->path[0] || panes->volume>=OPTICAL_FIRST ||
        marked_count(panes)) return 0;
    long count=folder_count(panes->path);
    if (count<0 || (!panes->failed && (unsigned long)count+!root_path(panes)==panes->count)) return 0;
    refresh_pane(panes);
    last_click=0;
    return 1;
}
