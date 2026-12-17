// Graphics Board Library 0.5, A. Bogomaz (Albom), native SysV x86-64.
// Supply w*h*3 tightly packed BGR bytes. As upstream, alpha is reserved.
typedef struct {
    int w,h;
    unsigned char *bmp;
    unsigned char *alpha;
} GB_BMP;

void gb_pixel_set(GB_BMP *b, int x, int y, unsigned c);

int  gb_pixel_get(GB_BMP *b, int x, int y, unsigned *c);

void gb_line(GB_BMP *b, int x1, int y1, int x2, int y2, unsigned c);

void gb_rect(GB_BMP *b, int x, int y, int w, int h, unsigned c);

void gb_bar(GB_BMP *b, int x, int y, int w, int h, unsigned c);

void gb_circle(GB_BMP *b, int x, int y, int r, unsigned c);

void gb_image_set(GB_BMP *b_dest, int x_d, int y_d, GB_BMP *b_src, int x_s, int y_s, int w, int h);

void gb_image_set_t(GB_BMP *b_dest, int x_d, int y_d, GB_BMP *b_src, int x_s, int y_s, int w, int h, unsigned c);
