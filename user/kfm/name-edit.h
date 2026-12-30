static int name_dialog(void) {
    return dialog == NEW_FOLDER || dialog == NEW_FILE || dialog == RENAME_ITEM ||
           transfer_dialog(dialog);
}

static void begin_name(unsigned action, const char *name) {
    begin_edit(name, !transfer_dialog(action));
    dialog = action;
}

static void begin_destination(unsigned action, unsigned side) {
    begin_name(action, panes[side].path);
    if (caret && prompt[caret-1] != '/') {
        if (caret+1 == sizeof prompt) {
            dialog = BROWSE;
            status = "Target path too long.";
            return;
        }
        prompt[caret++] = '/';
        prompt[caret] = 0;
    }
}

static void paint_name(void) {
    char value[NAME_CELLS * 4 + 1];
    unsigned column = caret_column();
    clipped(value, prompt + view_start, NAME_CELLS);
    int group = transfer_group(dialog, dialog == COPY_HERE ? marked_count(panes + active) : 0);
    const char *heading = group ? (dialog == MOVE_ITEMS ? "Move marked items to folder" :
                                                         "Copy marked items to folder") :
                          dialog == COPY_HERE ? "Copy under a new name in this folder" :
                          KFAR_COPY_DIALOG && dialog == COPY_AS ? "Copy to file or folder" :
                          KFAR_COPY_DIALOG && dialog == MOVE_AS ? "Move to file or folder" :
                          dialog == COPY_AS ? "Copy to the other pane?" :
                          dialog == MOVE_AS ? "Move to the other pane?" :
                          dialog == RENAME_ITEM ? "Rename selected item" :
                          dialog == NEW_FILE ? "Create file in the active pane" :
                                               "Create folder in the active pane";
    dialog_text(16, transfer_dialog(dialog) ? 20 : 14, TITLE, heading);
    kfm_box(dialog_x()+16, dialog_y()+44, 540, 22, BACK);
    unsigned left, width = selection_columns(&left);
    if (width) kfm_box(dialog_x()+20+8*left, dialog_y()+44, 8*width, 22, SELECTED);
    dialog_text(20, 47, TEXT, value);
    if (anchor == caret) kfm_box(dialog_x()+20+8*column, dialog_y()+47, 1, 16, TITLE);
    if (transfer_dialog(dialog)) {
        clipped(value, transfer_base(dialog), NAME_CELLS - 13);
        dialog_text(16, 76, MUTED, "Relative to");
        dialog_text(112, 76, MUTED, value);
    }
    dialog_text(16, 106, edit_error ? MARKED : MUTED, edit_error ? edit_error :
                group ? "Use an existing folder. Relative paths start at the path above." :
                transfer_dialog(dialog) ? "Use folder/name or end with / to keep the original name." :
                "Ctrl+C/X copies or cuts the name. Ctrl+V pastes text.");
    kfm_box(dialog_x()+336, dialog_y()+134, 98, 24, SELECTED);
    kfm_box(dialog_x()+446, dialog_y()+134, 110, 24, BACK);
    dialog_text(370, 138, TEXT, "OK");
    dialog_text(476, 138, TEXT, "Cancel");
}
