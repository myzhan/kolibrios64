/* The same native record can be reused for Save As and folder selection. */
#include <clayer/dialog.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    if (kolibri_new_open_dialog(SELECT + 1, 0, 0, 0, 0) ||
        OpenDialog_start(NULL) != UNAVAILABLE ||
        ColorDialog_start(NULL) != UNAVAILABLE) return 1;
    open_dialog *d = kolibri_new_open_dialog(SAVE, 0, 0, 420, 320);
    if (!d) return 2;
    d->dir_default_path = "/test";
    OpenDialog_init(d);
    if (d->status != NOT_SUCCESS ||
        OpenDialog_set_file_name(d, "bad/name") ||
        !OpenDialog_set_file_name(d, "draft.dat") ||
        !OpenDialog_set_file_ext(d, ".txt") ||
        strcmp(d->filename_area, "draft.txt")) return 3;
    if (OpenDialog_start(d) != SUCCESS ||
        strcmp(d->openfile_path, "/test/draft.txt") ||
        strcmp(d->opendir_path, "/test/")) return 4;
    d->mode = SELECT;
    if (OpenDialog_start(d) != SUCCESS ||
        strcmp(d->openfile_path, "/test") ||
        strcmp(d->opendir_path, "/test")) return 5;
    d->mode = OPEN;
    if (OpenDialog_start(d) != NOT_SUCCESS ||
        strcmp(d->openfile_path, "/test")) return 6;
    free(d);
    puts("Dialog reuse OK");
    return 0;
}
