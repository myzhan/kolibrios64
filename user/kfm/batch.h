#include "../common/file-batch.h"

static const char *batch_directory(void) { return panes[active].path; }
static BatchEntry batch_entry(unsigned row) {
    const Item *item = panes[active].items + row;
    return (BatchEntry){item->bytes, item->modified, item->attributes, item->name};
}
static void batch_refresh(void) {
    load_pane(panes);
    load_pane(panes + 1);
}

static int copy_here;
static char target_directory[PATH_LIMIT];

static int transfer_dialog(unsigned action) {
    return action == COPY_AS || action == MOVE_AS || action == COPY_HERE ||
           (KFAR_COPY_DIALOG && (action == COPY_ITEMS || action == MOVE_ITEMS));
}

static int transfer_group(unsigned action, unsigned marked) {
    return KFAR_COPY_DIALOG && (action == COPY_ITEMS || action == MOVE_ITEMS ||
                                (action == COPY_HERE && marked > 1));
}

static const char *transfer_base(unsigned action) {
    return panes[action == COPY_HERE || KFAR_COPY_DIALOG ? active : active ^ 1].path;
}

// Resolve once on submission. The editor is shared with other operations
// and a stream/tree copy can span many event-loop iterations.
static const char *transfer_target(unsigned action, unsigned marked) {
    const char *base = transfer_base(action);
    unsigned n = ft_length(prompt, sizeof prompt);
    if (!n || n == sizeof prompt) return "Invalid name.";
    if (*prompt == '/' || (n >= 3 && prompt[1] == ':' && prompt[2] == '/'))
        copy_text(target_directory, PATH_LIMIT, prompt);
    else if (!ft_join(target_directory, base, prompt, n)) return "Target path too long.";

    n = ft_length(target_directory, PATH_LIMIT);
    if (!ft_directory(target_directory, n)) return "Invalid name.";
    unsigned long info[8];
    if (!transfer_group(action, marked) && target_directory[n-1] != '/') {
        // KFar also accepts an existing directory without a trailing slash.
        if (KFAR_COPY_DIALOG && !ft_stat(target_directory, info) && (info[1] & DIRECTORY)) return 0;
        while (n && target_directory[n-1] != '/') --n;
        copy_text(batch.target_name, sizeof batch.target_name, target_directory + n);
    }
    // Preserve the slash in / and 0:/ roots. Other directory names are
    // stored without a trailing slash, as in the two panels.
    if (n > 1 && target_directory[n-1] == '/' && !(n == 3 && target_directory[1] == ':')) --n;
    target_directory[n] = 0;
    if (target_directory[n-1] != '/' && compare_text(base, target_directory)) {
        if (ft_stat(target_directory, info) || !(info[1] & DIRECTORY))
            return "Destination folder not found.";
    }
    return 0;
}

static void start_batch(unsigned op) {
    copy_here = op == COPY_HERE;
    static unsigned selected_rows[ITEM_LIMIT];
    batch.rows = selected_rows;
    Pane *pane = panes + active;
    unsigned marked = marked_count(pane);
    batch.count = batch.cursor = batch.applying = 0;
    batch.target_name[0] = 0;
    if (transfer_dialog(op)) {
        // A bare new name in Shift+F5 still duplicates the cursor item.
        // A folder or a multi-selection copies the marked entries by name.
        const char *error = transfer_target(op, marked);
        if (error) { status = error; return; }
        if (copy_here && (!KFAR_COPY_DIALOG ||
                          (*batch.target_name && current() && !current()->parent))) marked = 0;
        op = op == MOVE_AS || op == MOVE_ITEMS ? MOVE_ITEMS : COPY_ITEMS;
    } else if (op != DELETE_ITEMS) {
        copy_text(target_directory, PATH_LIMIT, panes[active ^ 1].path);
    }
    batch.op = op;
    batch.paste = batch.preview = 0;
    batch.partial_change = batch.waiting = 0;
    batch.generation = media_generation;
    for (unsigned i = 0; i < pane->count; i++) {
        Item *item = pane->items + i;
        if (!item->parent && (marked ? item->marked : i == pane->selected))
            batch.rows[batch.count++] = i;
    }
    if (batch.count) {
        dialog = PROGRESS;
        batch.painted = clock_ticks();
    }
}

static int source_matches(const Item *item) {
    unsigned long info[8];
    return !ft_stat(source_path, info) && info[0] == item->bytes &&
           info[1] == item->attributes && (unsigned)info[2] == item->modified;
}

static const char *check_entry(Item *item) {
    if (!item_path(source_path, panes + active, item)) return "Source path too long.";
    if (!source_matches(item)) return "Source changed. Refresh the directory.";
    if (batch.op != COPY_ITEMS && (item->attributes & 1)) return "Read-only item.";
    if (batch.op == DELETE_ITEMS) return 0;
    const char *name = batch.target_name[0] ? batch.target_name : item->name;
    if (!child_path(dest_path, target_directory, name)) return "Target path too long.";
    unsigned long info[8];
    long rc = ft_stat(dest_path, info);
    if (!rc) return "Destination already exists.";
    return rc == -3 ? 0 : "Cannot check destination.";
}

static const char *batch_validate(unsigned row) {
    return check_entry(panes[active].items + row);
}
