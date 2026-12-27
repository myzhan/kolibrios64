/* From ktcc/libc.obj/samples/clayer/dialog.c. Run with a terminal attached. */
#include <clayer/dialog.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ksys.h>

int main(void)
{
    open_dialog *dlg_open = kolibri_new_open_dialog(OPEN, 10, 10, 420, 320);
    color_dialog *color_select = kolibri_new_color_dialog(SELECT, 10, 10, 420, 320);
    int result = 1;
    if (!dlg_open || !color_select) goto done;
    OpenDialog_init(dlg_open);
    if (dlg_open->status == UNAVAILABLE || OpenDialog_start(dlg_open) == UNAVAILABLE) {
        puts("OpenDialog unavailable");
        goto done;
    }
    ColorDialog_init(color_select);
    if (color_select->status == UNAVAILABLE || ColorDialog_start(color_select) == UNAVAILABLE) {
        puts("ColorDialog unavailable");
        goto done;
    }

    if (dlg_open->status == SUCCESS) {
        printf("File selected '%s'\n", dlg_open->openfile_path);
    } else {
        puts("No file selected!");
    }

    if (color_select->status == SUCCESS) {
        unsigned color = color_select->color;
        printf("Color selected: #%06X\n", color);
        printf("Red:%u Green:%u Blue:%u\n", color >> 16, (color >> 8) & 255, color & 255);
    } else {
        puts("No color selected!");
    }
    result = 0;
done:
    free(dlg_open);
    free(color_select);
    return result;
}
