/* Use the records without the inline adapters. The linker must pull the
 * one-argument C entry points from libbox_lib.a. */
#define option_box_draw native_option_box_draw
#define option_box_mouse native_option_box_mouse
#define dbutton_draw native_dbutton_draw
#define dbutton_mouse native_dbutton_mouse
#define frame_draw native_frame_draw
#include <clayer/box.h>
#undef option_box_draw
#undef option_box_mouse
#undef dbutton_draw
#undef dbutton_mouse
#undef frame_draw
#include <sys/gui.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>

extern void init_checkbox2(check_box *);
extern void PathShow_prepare(PathShow_data *);
extern void path_show_prepare(PathShow_data *);
extern void option_box_draw(option_box **);
extern void option_box_mouse(option_box **);
extern void dbutton_draw(pict_button *);
extern void dbutton_mouse(pict_button *);
extern void dynamic_button_draw(pict_button *);
extern void dynamic_button_mouse(pict_button *);
extern void frame_draw(box_frame *);
extern const unsigned version_ed, version_ch2, version_op;
extern const unsigned version_scrollbar, version_dbutton, version_PathShow, version_frame;

/* Substitute only the window services. Exercise the archive's mouse
 * forwarding and the real BOXLIB.K64 renderer against an in-memory canvas. */
static unsigned pixels[48][64], buttons, glyphs, pauses;
static unsigned glyph_x, glyph_y, glyph_color;
static char last_glyph[5];
static ksys_pos_t pointer;

void _ksys_draw_bar(unsigned x, unsigned y, unsigned w, unsigned h, unsigned rgb)
{
    assert(x < 64 && y < 48 && w <= 64 - x && h <= 48 - y);
    for (unsigned j = y; j < y + h; ++j)
        for (unsigned i = x; i < x + w; ++i) pixels[j][i] = rgb;
}

void _ksys_draw_text(const char *s, unsigned x, unsigned y, unsigned n, unsigned color)
{
    assert(n == 1 && strlen(s) <= 4);
    ++glyphs;
    glyph_x = x;
    glyph_y = y;
    glyph_color = color;
    strcpy(last_glyph, s);
}

ksys_pos_t _ksys_get_mouse_pos(int origin)
{
    assert(origin == KSYS_MOUSE_WINDOW_POS);
    return pointer;
}

unsigned _ksys_get_mouse_eventstate(void) { return buttons; }

void _ksys_delay(unsigned ticks)
{
    assert(ticks == 25 && pixels[10][8] == 0x660033);
    ++pauses;
}

static void check_options(void)
{
    option_box *selected;
    option_box a = { &selected, 3, 4, 4, 12, 1, 2, 3, "A!", 1, 0 };
    option_box b = { &selected, 3, 20, 4, 12, 4, 5, 6, "BC", 2, 0 };
    option_box *group[] = { &a, &b, NULL };
    selected = &a;
    option_box_draw(group);
    assert(glyphs == 3 && glyph_x == 25 && glyph_y == 23);
    assert(glyph_color == 6 && last_glyph[0] == 'C');
    assert(pixels[4][3] == 2 && pixels[5][4] == 1 && pixels[7][6] == 2);
    assert(pixels[23][6] == 4);
    pointer.x = 31;
    pointer.y = 32;
    buttons = 0;
    option_box_mouse(group);
    assert(selected == &a);
    buttons = 0x101;
    option_box_mouse(group);
    assert(selected == &b && pixels[7][6] == 1 && pixels[23][6] == 5);
    pointer.y = 5;
    option_box_mouse(group);
    assert(selected == &b);
    pointer.x = 9;
    buttons = 2;
    option_box_mouse(group);
    assert(selected == &a && glyphs == 3);
}

static void check_picture(void)
{
    unsigned char idle[20] = { 3, 2, 1, 3, 2, 1, 6, 5, 4, 0xff, 9, 8, 7 };
    unsigned char hover[20] = { 0xcc, 0xbb, 0xaa };
    unsigned char down[20] = { 0x33, 0, 0x66 };
    pict_button b = {0};
    b.x_w = (8u << 16) | 3;
    b.y_h = (10u << 16) | 2;
    b.resolution_raw = 24;
    b.offset_raw = 1;
    b.active_raw = hover;
    b.passive_raw = idle;
    b.click_raw = down;
    dynamic_button_draw(&b);
    assert(pixels[10][8] == 0x010203 && pixels[10][9] == 0x010203);
    assert(pixels[10][10] == 0x040506 && pixels[11][8] == 0x070809);
    pointer.x = 9;
    pointer.y = 10;
    buttons = 0;
    dynamic_button_mouse(&b);
    assert(b.mouse_pos == 0x9000a && b.select == 1 && pixels[10][8] == 0xaabbcc);
    buttons = 0x101;
    dbutton_mouse(&b);
    assert(b.mouse_keys == 1 && !b.mouse_keys_old && b.click && pauses == 1);
    assert(b.select == 1 && pixels[10][8] == 0xaabbcc);
    b.click = 0;
    buttons = 1;
    dynamic_button_mouse(&b);
    assert(b.mouse_keys_old == 1 && !b.click && pauses == 1);
    buttons = 0x10000;
    pointer.x = -1;
    dbutton_mouse(&b);
    assert(!b.mouse_keys && !b.select && pixels[10][8] == 0x010203);

    unsigned palette[] = { 0x123456, 0xabcdef, 0x78, 0x90 };
    unsigned char packed[] = { 0x6c, 0xc4 };
    b.passive_raw = packed + 1;
    b.palette_raw = palette;
    b.resolution_raw = 2;
    b.offset_raw = (unsigned)-2;
    dbutton_draw(&b);
    assert(pixels[10][8] == 0x90 && pixels[10][9] == 0x123456);
    assert(pixels[11][8] == 0xabcdef && pixels[11][9] == 0x78 && pixels[11][10] == 0x90);

    /* One pixel per other function 65 format. Check packed indices,
     * grayscale, RGB555, RGB565 and the ignored high byte in BGRX. */
    unsigned depths[] = { 1, 4, 8, 9, 15, 16, 32 };
    unsigned samples[] = { 0x80, 0x20, 3, 0x9a, 0x7fff, 0xffff, 0xab123456 };
    unsigned expected[] = { 0xabcdef, 0x78, 0x90, 0x9a9a9a, 0xf8f8f8, 0xf8fcf8, 0x123456 };
    b.x_w = b.y_h = 1;
    b.offset_raw = 0;
    for (unsigned i = 0; i < sizeof(depths)/sizeof(depths[0]); ++i) {
        b.resolution_raw = depths[i];
        b.passive_raw = &samples[i];
        dbutton_draw(&b);
        assert(pixels[0][0] == expected[i]);
    }
}

static void check_frame(void)
{
    box_frame f = {0};
    f.x_w = (8u << 16) | 32;
    f.y_h = (10u << 16) | 20;
    f.ext_col = 1;
    f.int_col = 2;
    f.font_bg_color = 3;
    f.font_color = 4;
    f.font_size_y = 9;
    f.text_pointer = "X";
    f.flags = FR_CAPTION | FR_FILLED | FR_ETCHED;
    frame_draw(&f);
    assert(pixels[10][8] == 2 && pixels[29][39] == 1);
    assert(pixels[11][9] == 1 && pixels[28][38] == 2);
    assert(pixels[14][16] == 3 && pixels[10][18] == 3);
    assert(glyph_x == 18 && glyph_y == 6 && glyph_color == 4 && last_glyph[0] == 'X');
    f.flags = FR_CAPTION | FR_RIDGED;
    f.text_position = FR_TEXT_POS_BOTTOM;
    f.font_number = 3;
    f.font_size_y = 16;
    f.text_pointer = "\xe4\xb8\xad";
    frame_draw(&f);
    assert(pixels[10][8] == 1 && pixels[29][39] == 2);
    assert(pixels[11][9] == 2 && pixels[28][38] == 1);
    assert(glyph_y == 21 && glyph_color == 0x30000004 && !strcmp(last_glyph, f.text_pointer));
    f.flags = FR_DOUBLE;
    frame_draw(&f);
    assert(pixels[10][8] == 1 && pixels[29][39] == 1);
    assert(pixels[11][9] == 2 && pixels[28][38] == 2);
    f.flags = FR_RAISED;
    frame_draw(&f);
    assert(pixels[10][8] == 1 && pixels[11][9] == 1 && pixels[28][38] == 2);
    f.flags = FR_SUNKEN;
    frame_draw(&f);
    assert(pixels[10][8] == 2 && pixels[11][9] == 2 && pixels[28][38] == 1);
}

int main(void)
{
    assert(version_ed == 1 && version_ch2 == 2 && version_op == 1);
    assert(version_scrollbar == 0x10001 && version_dbutton == 0x10001);
    assert(version_PathShow == 0x10001 && version_frame == 0x10001);
    check_box b = {0};
    b.text_margin = 10;
    b.text = "Label!";
    b.text_color = 0x123456;
    init_checkbox2(&b);
    assert(b.size_of_str == 46 && b.text_color == 0x80123456u);
    b.text = NULL;
    init_checkbox2(&b);
    assert(b.size_of_str == 10);

    char result[32];
    const char *path = "/kolibrios/develop/tcc/hello.c";
    PathShow_data p = {0};
    p.text_pointer = (unsigned long)path;
    p.work_area_pointer = (unsigned long)result;
    p.work_capacity = sizeof(result);
    p.font_w = 6;
    p.area_size_x = 14 * p.font_w;
    PathShow_prepare(&p);
    assert(p.temp_text_length == strlen(path));
    assert(!strcmp(result, "/kolib...llo.c"));
    p.work_capacity = 4;
    result[4] = '!';
    path_show_prepare(&p);
    assert(!strcmp(result, "o.c") && result[4] == '!');
    check_options();
    check_picture();
    check_frame();
    puts("KTCC BoxLib archive OK");
    return 0;
}
