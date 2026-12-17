static long name_table_size(void) { return 2 * sizeof(Pane); }
static void release_names(Pane *pane) { release_pool(&pane->names); }
static const char *store_name(Pane *pane, const Dirent *entry) {
    return pool_name(&pane->names, entry);
}
