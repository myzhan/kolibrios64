// Eolite lib/copyf.h CopyFolder. Descend only into existing folder pairs.
// Unmatched subtrees remain native tree operations. Unlike a delete-tree
// pass after a move, RMDIR cannot remove a skipped or newly arrived file.
enum { REMOVE_EMPTY=15 };
static struct {
    unsigned target;
    int retained;
} merge_stack[PATH_LIMIT/2];
static unsigned merged_items;

// Resolve each existing component through directory enumeration so a FAT
// short name and its long spelling cannot disguise overlapping folder roots.
static const char *entry_name(const Dirent *e,char *alias) {
    if (*e->name) return ft_length(e->name,sizeof e->name)<sizeof e->name?e->name:0;
    alias_name(alias,e->raw_name);
    return alias;
}
static int directory_key(const char *path,long volume,char *out) {
    static char partial[PATH_LIMIT];
    char root[8];
    unsigned len=volume_path(root,volume);
    if (volume<PHYSICAL_VOLUMES && path[0]=='/') len=1;
    unsigned count=copy_text(partial,sizeof partial,path);
    if (count<=len || partial[len-1]!='/') return 0;
    unsigned used=0;
    while (len<count) {
        unsigned end=len;
        while (end<count && partial[end]!='/') ++end;
        partial[len]=0;
        long fd=OS(SYS_OPEN,partial,0,0,0);
        partial[len]=path[len];
        if (fd<0) return 0;
        partial[end]=0;
        int found=0;
        long bytes;
        while (!found && (bytes=OS(SYS_SYSTEM,105,fd,read_buffer,sizeof read_buffer))>0) {
            if (bytes>sizeof read_buffer || bytes%sizeof(Dirent)) break;
            for (unsigned i=0;i<bytes/sizeof(Dirent);i++) {
                Dirent *e=read_buffer+i;
                if (!(e->attr&DIRECTORY)) continue;
                char alias[13];
                alias_name(alias,e->raw_name);
                const char *name=entry_name(e,alias);
                if (!name || (compare_text(name,partial+len) && compare_text(alias,partial+len))) continue;
                unsigned n=ft_name(name,PATH_LIMIT);
                if (!n || used+1+n>=PATH_LIMIT) break;
                out[used++]='/';
                copy_text(out+used,PATH_LIMIT-used,name);
                used+=n;
                found=1;
                break;
            }
        }
        OS(SYS_CLOSE,fd,0,0,0);
        if (!found) return 0;
        partial[end]=path[end];
        len=end+1;
    }
    return 1;
}
static int separate_folders(void) {
    static char src[PATH_LIMIT],dst[PATH_LIMIT];
    long a=OS(SYS_VOLUMES,VOLUMES_PATH,source_path,0,0);
    long b=OS(SYS_VOLUMES,VOLUMES_PATH,dest_path,0,0);
    if (a<0 || b<0 || a>=VOLUME_LIMIT || b>=VOLUME_LIMIT) return 0;
    if (a!=b) return 1;
    if (!directory_key(source_path,a,src) || !directory_key(dest_path,b,dst)) return 0;
    unsigned i=0;
    while (src[i] && lower((unsigned char)src[i])==lower((unsigned char)dst[i])) i++;
    return !((!src[i] && (!dst[i] || dst[i]=='/')) || (!dst[i] && src[i]=='/'));
}
static const char *merge_poll(int delay) {
    if (stop_worker(delay)) {
        conflict_cancelled=1;
        return "Cancelled.";
    }
    if (ft_revision()!=ft_seen) return "Clipboard changed. Paste again.";
    if (repaint_due()) {
        char line[65*4+1];
        kfm_box(0,0,WIDTH,HEIGHT,PANEL);
        kfm_text(16,16,TITLE,batch.op==MOVE_ITEMS?"Merging folders (move)":"Merging folders (copy)");
        clipped(line,source_path,64);
        kfm_text(16,55,TEXT,line);
        ft_append(ft_number(line,merged_items)," entries transferred");
        kfm_text(16,96,TEXT,line);
        kfm_box(429,154,100,26,SELECTED);
        kfm_text(450,159,TEXT,"Cancel");
        present(WIDTH,HEIGHT);
    }
    return 0;
}
static const char *merge_new_item(const TransferItem *item) {
    int move=batch.op==MOVE_ITEMS;
    if ((item->attr&DIRECTORY) && (!move || cross_volume())) {
        unsigned op=move?TREE_MOVE:TREE_BEGIN;
        for (;;) {
            long rc=batch.tree?kfm_mutate(TREE_STEP,0,0,batch.generation):
                               kfm_mutate(op,source_path,dest_path,batch.generation);
            if (rc==-6 && !batch.tree) break; // format uses the native walker
            if (!rc) {batch.tree=0;batch.copied=0;return 0;}
            if (rc<0 && rc!=TREE_WAIT) return "Could not transfer a subfolder.";
            if (rc>0) {batch.tree=1;batch.copied=rc-1;}
            const char *error=merge_poll(rc==TREE_WAIT?5:0);
            if (error) return error;
        }
    }
    if (!(item->attr&DIRECTORY) && item->size>sizeof read_buffer && (!move || cross_volume())) {
        for (;;) {
            const char *error=copy_block(item->size,item->modified,item->attr);
            if (error || !batch.handle) return error;
            error=merge_poll(0);
            if (error) return error;
        }
    }
    return kfm_mutate(move?MOVE:COPY,source_path,dest_path,batch.generation)?
        "Could not transfer a folder entry.":0;
}
static void push_merge(void) {
    unsigned level=info.depth;
    merge_stack[level].target=ft_length(dest_path,PATH_LIMIT);
    merge_stack[level].retained=0;
    push_info(ft_length(source_path,PATH_LIMIT));
}
static void retain_merge(void) {merge_stack[info.depth-1].retained=1;}
static const char *merge_step(void) {
    InfoFrame *parent=&info.frames[info.depth-1];
    unsigned to=merge_stack[info.depth-1].target;
    source_path[parent->length]=0;
    dest_path[to]=0;
    if (!parent->handle) {
        long fd=OS(SYS_OPEN,source_path,0,0,0);
        if (fd<0) return "Cannot read source directory.";
        parent->handle=fd+1;
        parent->skip=parent->consumed;
    }
    Dirent *entry=read_buffer;
    long n=OS(SYS_SYSTEM,105,parent->handle-1,entry,sizeof *entry);
    if (!n) {
        if (parent->skip) return "Directory changed during merge.";
        close_info_frame(parent);
        --info.depth;
        if (batch.op==MOVE_ITEMS) {
            if (merge_stack[info.depth].retained) {
                if (info.depth) retain_merge();
            } else {
                if (kfm_mutate(REMOVE_EMPTY,source_path,0,batch.generation))
                    return "Files moved. Source directory is not empty or busy.";
                if (info.depth) info.frames[info.depth-1].consumed--;
                merged_items++;
            }
        }
        return 0;
    }
    if (n!=sizeof *entry) return "Directory read failed.";
    if (parent->skip) {parent->skip--;return 0;}
    parent->consumed++;
    char alias[13];
    const char *name=entry_name(entry,alias);
    if (!name || !ft_name(name,PATH_LIMIT)) return "Invalid directory entry.";
    if (!child_path(ft_source,source_path,name) || !child_path(ft_target,dest_path,name))
        return "Path too long for folder merge.";
    unsigned long stat[8];
    TransferItem item={entry->size,entry->modified,entry->attr};
    if (ft_stat(ft_source,stat) || stat[1]!=item.attr || stat[0]!=item.size ||
        (unsigned)stat[2]!=item.modified) return "Source changed during merge.";
    if (batch.op==MOVE_ITEMS && (item.attr&1)) {retain_merge();return 0;}
    copy_text(source_path,PATH_LIMIT,ft_source);
    copy_text(dest_path,PATH_LIMIT,ft_target);
    long found=ft_stat(dest_path,stat);
    const char *error;
    if (!found) {
        error=worker_conflict(&item,stat);
        if (error) return error;
        if (resolution==SKIP_CONFLICT) {retain_merge();return 0;}
        if (resolution==MERGE_FOLDERS) {
            if (info.depth>=PATH_LIMIT/2) return "Directory nesting limit reached.";
            push_merge();
            return 0;
        }
        error=replace_file();
    } else if (found==-3) error=merge_new_item(&item);
    else return "Cannot check destination.";
    if (error) return error;
    if (batch.op==MOVE_ITEMS) parent->consumed--;
    merged_items++;
    return 0;
}
static const char *merge_folders(void) {
    if (!separate_folders()) return "Cannot merge overlapping or unresolved directories.";
    merged_items=0;
    push_merge();
    while (info.depth) {
        const char *error=merge_poll(0);
        if (!error) error=merge_step();
        if (error) {stop_info();return error;}
    }
    if (!merged_items) skipped++;
    return 0;
}
