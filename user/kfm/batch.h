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
static void start_batch(unsigned op) {
    // Shift+F5 copies only the cursor item, independent of panel marks.
    copy_here = op == COPY_HERE;
    if (copy_here) op = COPY_AS;
    static unsigned selected_rows[ITEM_LIMIT];
    batch.rows = selected_rows;
    Pane *pane = panes + active;
    unsigned marked = copy_here ? 0 : marked_count(pane);
    batch.count = batch.cursor = batch.applying = 0;
    batch.target_name[0] = 0;
    if (op == COPY_AS || op == MOVE_AS) {
        copy_text(batch.target_name, sizeof batch.target_name, prompt);
        op = op == COPY_AS ? COPY_ITEMS : MOVE_ITEMS;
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
    if (!child_path(dest_path, panes[copy_here ? active : active ^ 1].path, name)) return "Target path too long.";
    unsigned long info[8];
    long rc = ft_stat(dest_path, info);
    if (!rc) return "Destination already exists.";
    return rc == -3 ? 0 : "Cannot check destination.";
}

static const char *batch_validate(unsigned row) {
    return check_entry(panes[active].items + row);
}
