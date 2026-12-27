/* BoxLib tooltip. Link with -lbox_lib. The first nine initializers
 * follow the argument order of the tooltip macro in box_lib.mac.
 * Use CR to start a new line. The text and list must remain valid
 * until tooltip_delete. Times are in hundredths of a second. */
#ifndef K64_BOXLIB_TOOLTIP_H
#define K64_BOXLIB_TOOLTIP_H

#include <stdint.h>

typedef struct tooltip {
    const void *txt;
    struct tooltip *next;
    uint16_t zone_x, zone_w, zone_y, zone_h;
    uint32_t col_txt, col_bkg;
    uint16_t tm_wait;
    /* Runtime state. The saved background uses native BGRX pixels. */
    uint32_t font_sz, mouse, tm_strt;
    void *video;
    uint16_t video_y, video_x, video_h, video_w;
} tooltip;

unsigned get_font_size(unsigned color);
int tooltip_init(tooltip *first);
void tooltip_delete(tooltip *first);
void tooltip_test_show(tooltip *first); /* timer or event timeout */
void tooltip_mouse(tooltip *first);     /* mouse event */

#endif
