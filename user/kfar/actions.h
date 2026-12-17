// kfar.asm find_extension and panels_OnKey.menu. Match extensions without
// regard to ASCII case and resolve menu entries only when requested.
typedef struct {
    char *title,*program;
    unsigned shortcut;
} Action;
typedef struct {
    NamePool owner;
    unsigned count,top,at;
    Action items[64];
    char text[64][1024];
} ActionMenu;
static ActionMenu *actions;
static int match_extension(const char *file,const char *section,const char *key,const char *value) {
    if (compare_text(key,extension(current()->name))) return 1;
    copy_text(dest_path,PATH_LIMIT,value);
    return 0;
}
static char *part(char **next,char sep) {
    char *p=*next;
    while (*p==' ' || *p=='\t') ++p;
    char *end=p;
    while (*end && *end!=sep) ++end;
    *next=*end?end+1:end;
    while (end>p && (end[-1]==' ' || end[-1]=='\t')) --end;
    *end=0;
    return p;
}
static void close_actions(void) {
    if (!actions) return;
    release_pool(&actions->owner);
    actions=0;
    trim_names();
    dialog=BROWSE;
}
static int spawn_action(const char *program) {
    if (!program[0] || !item_path(source_path,panes+active,current())) return 0;
    return OS(SYS_PROCESS,26,program,source_path,0)>=0;
}
static int associated_action(int menu) {
    Item *item=current();
    if (!item || item->directory || !prefs.keys || !*extension(item->name)) return 0;
    dest_path[0]=0;
    if (prefs.keys(settings_path,"Associations",match_extension) || !*dest_path) return 0;
    char *next=dest_path;
    char *program=part(&next,';');
    if (!menu) return spawn_action(program);
    if (!*next) return 0;
    actions=scratch_blocks(sizeof(ActionMenu));
    if (!actions) {status="Not enough memory for the menu.";return 1;}
    actions->count=actions->top=actions->at=0;
    while (*next && actions->count<64) {
        char *key=part(&next,',');
        char *value=actions->text[actions->count];
        if (!*key || prefs.get(settings_path,"Menu",key,value,1024,0)) continue;
        char *title=part(&value,',');
        char *path=part(&value,0);
        if (!*title || !*path) continue;
        unsigned shortcut=0;
        char *out=title;
        for (char *s=title;*s;s++) {
            if (*s=='&' && s[1]) {
                ++s;
                if (*s!='&' && !shortcut) shortcut=lower((unsigned char)*s);
            }
            *out++=*s;
        }
        *out=0;
        actions->items[actions->count++]=(Action){title,path,shortcut};
    }
    if (!actions->count) {close_actions();return 0;}
    dialog=FILE_ACTIONS;
    return 1;
}
static void choose_action(unsigned index) {
    if (!spawn_action(actions->items[index].program)) status="Could not launch this action.";
    close_actions();
}
static void action_key(unsigned raw,unsigned ch) {
    unsigned n=actions->count,i=actions->at;
    if (raw==1) {close_actions();return;}
    if (raw==0x1c || raw==0x11c) {choose_action(i);return;}
    if (raw==0x148) i=i?i-1:n-1;
    else if (raw==0x150) i=(i+1)%n;
    else if (raw==0x147) i=0;
    else if (raw==0x14f) i=n-1;
    else if (ch) {
        for (unsigned j=0;j<n;j++)
            if (actions->items[j].shortcut==lower(ch)) {choose_action(j);return;}
    }
    actions->at=i;
    if (i<actions->top) actions->top=i;
    if (i>=actions->top+7) actions->top=i-6;
}
static void action_click(int packed) {
    int x=(packed&65535)-dialog_x(),y=(packed>>16)-dialog_y()-30;
    if (x<12 || x>=DIALOG_W-12 || y<0 || y>=7*18) {close_actions();return;}
    unsigned i=actions->top+y/18;
    if (i<actions->count) choose_action(i);
}
static void paint_actions(void) {
    char line[4*NAME_CELLS+1];
    kfm_box(dialog_x(),dialog_y(),DIALOG_W,DIALOG_H,PANEL);
    clipped(line,current()->name,NAME_CELLS);
    dialog_text(16,6,TITLE,line);
    for (unsigned i=actions->top;i<actions->count && i<actions->top+7;i++) {
        int y=30+18*(i-actions->top);
        if (i==actions->at) kfm_box(dialog_x()+12,dialog_y()+y,DIALOG_W-24,17,CYAN_BG);
        clipped(line,actions->items[i].title,NAME_CELLS);
        dialog_text(20,y,i==actions->at?0:TITLE,line);
    }
}
