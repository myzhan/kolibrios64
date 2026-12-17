// Keep the pane contents stable while the modal job is running. Each event
// loop iteration handles one entry or one block of a large regular file.
extern long kfm_stream(unsigned, const void *, unsigned long, unsigned long);
extern long kfm_move_stream(const char *, unsigned long, long, unsigned long);
enum { STREAM_BEGIN=6, STREAM_APPEND=7, STREAM_ABORT=9, STREAM_COPY=24,
       TREE_BEGIN=26, TREE_STEP=27, TREE_ABORT=28, TREE_MOVE=29, TREE_REMOVE=30,
       MOVE_PARTIAL=-14, REMOVE_PARTIAL=-15, TREE_WAIT=-16 };
// Each browser supplies the current directory, selected row metadata,
// validation of local operations, and refresh of its own directory views.
typedef struct {
    unsigned long size;
    unsigned modified, attr;
    const char *name;
} BatchEntry;
static const char *batch_directory(void);
static BatchEntry batch_entry(unsigned row);
static const char *batch_validate(unsigned row);
static void batch_refresh(void);

static struct {
    unsigned op, count, cursor, applying;
    unsigned *rows;
    const char *reason;
    char target_name[PATH_LIMIT];
    unsigned paste, preview, at, next;
    unsigned long copied;
    int partial_change, tree, waiting;
    long handle; // fd + 1, zero when no stream is owned
    unsigned long generation, painted;
} batch;
static char batch_message[128];

static int cross_volume(void) {
    long source = OS(SYS_VOLUMES, VOLUMES_PATH, source_path, 0, 0);
    long target = OS(SYS_VOLUMES, VOLUMES_PATH, dest_path, 0, 0);
    return source >= 0 && target >= 0 && source != target;
}

static void paste_pass(int preview) {
    batch.target_name[0] = 0;
    batch.paste = 1;
    batch.preview = preview;
    batch.count = transfer->count;
    batch.at = transfer->first;
    batch.cursor = batch.applying = 0;
    batch.op = transfer->op == FT_MOVE ? MOVE_ITEMS : COPY_ITEMS;
    batch.partial_change = batch.waiting = 0;
    batch.generation = transfer->generation;
    batch.painted = clock_ticks();
    dialog = PROGRESS;
}

static void begin_paste(void) {
    status = ft_snapshot(media_generation);
    if (!status) paste_pass(1);
}

static const char *progress_name(void) {
    // A snapshot's first pass has not yet validated the current record.
    if (batch.preview) return "Checking clipboard file list...";
    if (batch.paste) return ft_entry(batch.at)->name;
    return batch_entry(batch.rows[batch.cursor]).name;
}

static void close_stream(int discard) {
    if (batch.tree) {
        OS(SYS_MUTATE, TREE_ABORT, 0, 0, 0);
        batch.tree = 0;
        batch.copied = 0;
    }
    if (!batch.handle) return;
    if (discard) {
        // Abort the task's own staged chain even on an unrelated volume change.
        // Removal of the destination itself retires the stream in the kernel.
        OS(SYS_MUTATE, STREAM_ABORT, 0, 0, 0);
    }
    OS(SYS_CLOSE, batch.handle - 1, 0, 0, 0);
    batch.handle = 0;
    batch.copied = 0;
}

static void end_batch(const char *reason) {
    batch.reason = reason;
    batch.waiting = 0;
    close_stream(1);
    unsigned done = batch.applying ? batch.cursor : 0;
    char *p = ft_append(batch_message, reason ? reason : "Done.");
    p = ft_number(ft_append(p, " "), done);
    p = ft_number(ft_append(p, " of "), batch.count);
    ft_append(p, " completed.");
    dialog = BROWSE;
    status = batch_message;
    if (batch.paste && !reason) {
        if (batch.op == MOVE_ITEMS) ft_pop_at(ft_seen);
        p = ft_number(ft_append(batch_message, batch.op == MOVE_ITEMS ? "Moved " : "Copied "), done);
        ft_append(p, done == 1 ? " item." : " items.");
    } else if (batch.paste && !done && !batch.partial_change) status = reason;
    if (done || batch.partial_change) {
        batch_refresh();
    }
}

// Directory reads are suspended while the job owns the shared 16 KiB buffer.
static const char *copy_block(unsigned long size, unsigned modified, unsigned attr) {
    if (!batch.handle) {
        if (size > 0xfffffffful) return "File exceeds FAT32 size limit.";
        long fd = OS(SYS_OPEN, source_path, 0, 0, 0);
        if (fd < 0) return "Cannot open source.";
        if (kfm_stream(STREAM_BEGIN, dest_path, 1, batch.generation)) {
            OS(SYS_CLOSE, fd, 0, 0, 0);
            return "Cannot stage copy.";
        }
        batch.handle = fd + 1;
    }
    unsigned long want = size - batch.copied;
    if (want > sizeof read_buffer) want = sizeof read_buffer;
    long n = OS(SYS_READ, batch.handle - 1, read_buffer, want, 0);
    if (n <= 0 || (unsigned long)n > want) return "Source read failed.";
    if (kfm_stream(STREAM_APPEND, read_buffer, n, batch.generation))
        return "Copy write failed.";
    batch.copied += n;
    if (batch.copied < size) return 0;
    if (OS(SYS_READ, batch.handle - 1, read_buffer, 1, 0) != 0) return "Source length changed.";
    unsigned long stamp = ((unsigned long)modified << 8) | attr;
    if (batch.op == MOVE_ITEMS) {
        long rc = kfm_move_stream(source_path, stamp, batch.handle-1, batch.generation);
        if (rc == FILE_EXISTS) return "Destination already exists.";
        if (rc == -12) return "Source is in use.";
        if (rc < 0) return "Cannot commit move.";
        // Publication consumes the pinned fd, even if source cleanup failed.
        batch.handle = 0;
        batch.copied = 0;
        batch.partial_change = rc != 0;
        return rc ? "Target saved. Check source." : 0;
    }
    long rc = kfm_stream(STREAM_COPY, source_path, stamp, batch.generation);
    if (rc) return rc == FILE_EXISTS ? "Destination already exists." : "Cannot publish copy.";
    close_stream(0);
    return 0;
}

static int repaint_due(void) {
    unsigned long now = clock_ticks();
    if (now - batch.painted < 5) return 0;
    batch.painted = now;
    return 1;
}

static int advance_batch(void) {
    const char *error = 0;
    unsigned long size = 0;
    unsigned modified = 0, attr = 0;
    if (batch.paste) {
        if (ft_revision() != ft_seen) error = "Clipboard changed. Paste again.";
        else if (batch.generation != media_generation) error = "Media changed. Copy the selection again.";
        else if (!batch.handle && !batch.tree) {
            batch.next = batch.at;
            error = ft_next(batch_directory(), &batch.next);
            if (!error && batch.cursor + 1 == batch.count && batch.next != ft_used)
                error = "Invalid clipboard file list.";
            if (!error && batch.applying) {
                ft_append(source_path, ft_source);
                ft_append(dest_path, ft_target);
            }
        }
        if (!error) {
            TransferItem *entry = ft_entry(batch.at);
            size = entry->size;
            modified = entry->modified;
            attr = entry->attr;
        }
    } else {
        unsigned row = batch.rows[batch.cursor];
        BatchEntry item = batch_entry(row);
        if (!batch.handle && !batch.tree) error = batch_validate(row);
        size = item.size;
        modified = item.modified;
        attr = item.attr;
    }
    if (!error && batch.applying && (attr & DIRECTORY) &&
        (batch.tree || batch.op != MOVE_ITEMS || cross_volume())) {
        unsigned op = batch.op == COPY_ITEMS ? TREE_BEGIN :
                      batch.op == MOVE_ITEMS ? TREE_MOVE : TREE_REMOVE;
        const char *target = op == TREE_REMOVE ? 0 : dest_path;
        long rc = batch.tree ? kfm_mutate(TREE_STEP, 0, 0, batch.generation) :
                              kfm_mutate(op, source_path, target, batch.generation);
        if (!batch.tree && rc == TREE_WAIT) {
            int changed = !batch.waiting;
            batch.waiting = 1;
            return changed;
        }
        if (rc > 0) {
            int resumed = batch.waiting;
            batch.waiting = 0;
            batch.tree = 1;
            batch.copied = (unsigned long)rc - 1;
            return resumed || repaint_due();
        }
        // Formats without cooperative traversal keep their native walker.
        if (!batch.tree && rc == -6) {
            unsigned native = op == TREE_BEGIN ? COPY : op == TREE_MOVE ? MOVE : DELETE_TREE;
            rc = kfm_mutate(native, source_path, target, batch.generation);
        }
        if (rc == MOVE_PARTIAL || rc == REMOVE_PARTIAL) {
            batch.partial_change = 1;
            error = rc == MOVE_PARTIAL ? "Target saved. Check source." : "Folder removed. Check disk space.";
        } else if (rc == -12) error = "Folder or transfer is in use.";
        else if (rc == FILE_EXISTS) error = "Destination already exists.";
        else if (rc) error = "Folder operation stopped.";
        batch.waiting = 0;
        if (!rc || batch.partial_change) {
            batch.tree = 0;
            batch.copied = 0;
        }
    } else if (!error && batch.applying && !(attr & DIRECTORY) && size > sizeof read_buffer &&
        (batch.handle || batch.op == COPY_ITEMS || (batch.op == MOVE_ITEMS && cross_volume()))) {
        error = copy_block(size, modified, attr);
        if (!error && batch.handle) return repaint_due();
    } else if (!error && batch.applying) {
        unsigned op = batch.op == COPY_ITEMS ? COPY : batch.op == MOVE_ITEMS ? MOVE :
                      (attr & DIRECTORY) ? DELETE_TREE : DELETE_FILE;
        long rc = kfm_mutate(op, source_path, batch.op == DELETE_ITEMS ? 0 : dest_path,
                             batch.generation);
        if (rc) error = rc == FILE_EXISTS ? "Destination already exists." : "Operation failed.";
    }
    if (error) {
        end_batch(error);
        return 1;
    }
    if (batch.paste) batch.at = batch.next;
    if (++batch.cursor == batch.count) {
        if (batch.preview) {
            dialog = PASTE_ITEMS;
            return 1;
        }
        if (batch.applying) {
            end_batch(0);
            return 1;
        }
        if (batch.paste) batch.at = transfer->first;
        batch.applying = 1;
        batch.cursor = 0;
        batch.painted = clock_ticks();
        return 1;
    }
    return repaint_due();
}
