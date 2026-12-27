/* Native KTCC binding for BoxLib FileBrowser. See kolibri_filebrowse.h in
 * contrib/C_Layer/INCLUDE. The directory record layout stays byte-compatible.
 * Widget pointers and the directory request use the native pointer width.
 * Include <clayer/filebrowser.h> and link with -lbox_lib.
 */
#ifndef KOLIBRI_FILEBROWSER_H
#define KOLIBRI_FILEBROWSER_H

#include <sys/ksys.h>

struct fs_dirheader {
    uint32_t version, curn_blocks, totl_blocks;
    char other[20];
};

enum filetype {
    fs_readonly=1, fs_hidden=2, fs_system=4, fs_volumelabel=8,
    fs_folder=16, fs_nonarchived=32
};
struct fs_filetime { uint8_t sec, mm, hour, zero; };
struct fs_filedate { uint8_t day, month; uint16_t year; };

struct fsBDFE {
    uint32_t filetype, encoding;
    struct fs_filetime tm_created;
    struct fs_filedate dt_created;
    struct fs_filetime tm_accessed;
    struct fs_filedate dt_accessed;
    struct fs_filetime tm_modified;
    struct fs_filedate dt_modified;
    uint64_t size;
    char fname[264]; /* CP866. FileBrowser uses byte 259 for the mark. */
};

/* Function 70.1. Set size to zero and retval to the address of a header to
 * query the total. Then supply space for the header and size records.
 * Use ppath with zero=0, or an inline, terminated path. */
struct fs_dirinfo {
    uint32_t subfn, start, flags, size;
    uintptr_t retval;
    union {
        struct { uint8_t zero; const char *ppath; };
        char path[16];
    };
};
static inline int sf_file(int subfn, struct fs_dirinfo *di)
{
    if (!di || subfn != 1 || !di->retval || di->flags) return -1;
    di->subfn = subfn;
    const char *path = di->zero ? di->path : di->ppath;
    return k64_call6(11, 41, (long)path, di->retval, di->size, 0, di->start);
}

enum filebrowser_action {
    FB_DOWN=1, FB_UP, FB_PAGE_DOWN, FB_PAGE_UP, FB_HOME, FB_END, FB_ENTER,
    FB_MARK, FB_MARK_ALL, FB_UNMARK_ALL, FB_INVERT_MARK, FB_SEARCH
};

typedef struct {
    uint32_t type, x_w, y_h, icon_size_xy;
    uint16_t line_size_x, line_size_y, type_size_x, size_size_x;
    uint16_t date_size_x, attributes_size_x;
    void *icon_assoc_area, *icon_raw_area;
    uint32_t icon_resolution_raw;
    void *icon_palette_raw;
    char *directory_path_area, *file_name_area;
    uint32_t select_flag, background_color, select_color, select_text_color;
    uint32_t text_color, reduct_text_color, marked_text_color;
    uint32_t max_panel_line, select_panel_counter, folder_block, start_draw_line;
    uint16_t start_draw_cursor_line; /* pixels relative to the panel top */
    void *folder_data; /* writable fs_dirheader followed by curn_blocks fsBDFEs */
    uint32_t temp_counter, file_name_length, marked_file, extension_size;
    char *extension_start, *type_table, *ini_file_start, *ini_file_end;
    uint32_t draw_scroll_bar, font_size_xy;
    uint32_t mouse_keys, mouse_keys_old, mouse_pos, mouse_keys_delta;
    uint32_t mouse_key_delay, mouse_keys_tick;
    uint16_t start_draw_cursor_line_2;
    uint32_t all_redraw;
    struct fsBDFE *selected_BDVK_adress; /* original spelling */
    uint16_t key_action, key_action_num;
    char *name_temp_area;
    uint32_t max_name_temp_size, display_name_max_length;
    uint32_t draw_panel_selection_flag, mouse_pos_old, marked_counter;
    char *keymap_pointer;
    /* Set the number of icons before using custom associations. The first
       three slots are the folder, parent and generic file icons. */
    uint32_t icon_count;
    char type_storage[23], name_storage[256], keymap_storage[128];
} filebrowser;

extern const unsigned version_FileBrowser;
void FileBrowser_draw(filebrowser *fb);
void FileBrowser_key(filebrowser *fb);
void FileBrowser_mouse(filebrowser *fb);
#define filebrowse_draw FileBrowser_draw
#define filebrowse_key FileBrowser_key
#define filebrowse_mouse FileBrowser_mouse

/* The caller owns the icons, association text and directory. Set folder_data
   before drawing. A nonzero select_panel_counter enables the cursor. After
   Enter or a double click, consume mouse_keys_delta == 3 and reset it. */
static inline filebrowser *kolibri_filebrowser(filebrowser *fb, unsigned x_w,
    unsigned y_h, unsigned font, unsigned icons, void *pixels, void *palette,
    unsigned bpp, char *ini, char *end, unsigned selected_text, unsigned selection,
    unsigned normal, unsigned background, unsigned reduced)
{
    if (!fb) return NULL;
    memset(fb, 0, sizeof(*fb));
    fb->x_w = x_w;
    fb->y_h = y_h;
    fb->font_size_xy = font;
    fb->icon_size_xy = icons;
    fb->icon_raw_area = pixels;
    fb->icon_palette_raw = palette;
    fb->icon_resolution_raw = bpp;
    fb->icon_count = pixels ? 3 : 0;
    fb->line_size_y = max(icons & 65535, font & 65535) + 2;
    fb->mouse_key_delay = 50;
    fb->background_color = background;
    fb->select_color = selection;
    fb->select_text_color = selected_text;
    fb->text_color = normal;
    fb->reduct_text_color = fb->marked_text_color = reduced;
    fb->ini_file_start = ini;
    fb->ini_file_end = end;
    fb->type_table = fb->type_storage;
    fb->name_temp_area = fb->name_storage;
    fb->keymap_pointer = fb->keymap_storage;
    return fb;
}

static inline filebrowser *kolibri_new_filebrowser(unsigned x_w, unsigned y_h,
    unsigned font, unsigned icons, void *pixels, void *palette, unsigned bpp,
    char *ini, char *end, unsigned selected_text, unsigned selection,
    unsigned normal, unsigned background, unsigned reduced)
{
    return kolibri_filebrowser(malloc(sizeof(filebrowser)), x_w, y_h, font,
        icons, pixels, palette, bpp, ini, end, selected_text, selection,
        normal, background, reduced);
}

static inline void filebrowser_key(filebrowser *fb, ksys_oskey_t key)
{
    if (!fb || key.state || key.code == 0xe0) return;
    fb->key_action_num = key.ctrl_key;
    switch (key.ctrl_key) {
    case 80: fb->key_action = FB_DOWN; break;
    case 72: fb->key_action = FB_UP; break;
    case 81: fb->key_action = FB_PAGE_DOWN; break;
    case 73: fb->key_action = FB_PAGE_UP; break;
    case 71: fb->key_action = FB_HOME; break;
    case 79: fb->key_action = FB_END; break;
    case 28: fb->key_action = FB_ENTER; break;
    case 82: fb->key_action = FB_MARK; break;
    case 78: fb->key_action = FB_MARK_ALL; break;
    case 74: fb->key_action = FB_UNMARK_ALL; break;
    case 55: fb->key_action = FB_INVERT_MARK; break;
    default: fb->key_action = FB_SEARCH; break;
    }
    FileBrowser_key(fb);
}
#endif
