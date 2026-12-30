#ifndef K64_SYS_BACKGROUND_H
#define K64_SYS_BACKGROUND_H
#include <sys/gui.h>

/* KTCC function 15 uses tightly packed blue, green, red triples. */
typedef struct {
    unsigned char blue, green, red;
} rgb_t;
typedef rgb_t ksys_bitmap_t;

enum KSYS_BG_MODES {
    KSYS_BG_MODE_PAVE = 1,
    KSYS_BG_MODE_STRETCH = 2
};

void _ksys_bg_set_size(unsigned w, unsigned h);
void _ksys_bg_put_pixel(unsigned x, unsigned y, unsigned w, ksys_color_t color);
void _ksys_bg_redraw(void);
void _ksys_bg_set_mode(unsigned mode);
void _ksys_bg_put_bitmap(ksys_bitmap_t *bitmap, unsigned long bitmap_size,
                         unsigned x, unsigned y, unsigned w);
/* The owner closes its writable BGR24 snapshot. Redraw also publishes
 * changes. There can be one outstanding map per process. */
ksys_bitmap_t *_ksys_bg_get_map(void);
int _ksys_bg_close_map(ksys_bitmap_t *bitmap);
/* Drain the caller's inclusive rectangle. (0,0)-(0,0) is valid. */
int _ksys_bg_get_damage(ksys_pos_t *first, ksys_pos_t *last);
void _ksys_bg_redraw_bar(ksys_pos_t angle1, ksys_pos_t angle2);
#endif
