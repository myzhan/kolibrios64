/* Pixel operations work on the source raster, independently of preview scale. */
enum Effect {
    EDGE, INVERT, SOLARIZE, ROTATE_COLOR, MAX_RGB, COMICS, GRAYSCALE, SEPIA,
    MIRROR, REFLECTION, NOISE, WAVE, SWIRL, FISH_EYE, INVERSE_FISH_EYE, EMBOSS,
    EFFECT_COUNT
};

static int clamp(int value, int low, int high) {
    return value < low ? low : value > high ? high : value;
}
static Pixel rgb(int red, int green, int blue) {
    return (Pixel)clamp(red, 0, 255) << 16 | (Pixel)clamp(green, 0, 255) << 8 |
           (Pixel)clamp(blue, 0, 255);
}
static int intensity(Pixel p) {
    return (77 * (p >> 16) + 150 * ((p >> 8) & 255) + 29 * (p & 255) + 128) >> 8;
}
static Pixel sample(const Pixel *src, int width, int height, int x, int y) {
    return src[clamp(y, 0, height - 1) * width + clamp(x, 0, width - 1)];
}
static int edge_value(const Pixel *src, int w, int h, int x, int y) {
    int top_left = intensity(sample(src, w, h, x - 1, y - 1));
    int top_right = intensity(sample(src, w, h, x + 1, y - 1));
    int bottom_left = intensity(sample(src, w, h, x - 1, y + 1));
    int bottom_right = intensity(sample(src, w, h, x + 1, y + 1));
    int dx = top_right + bottom_right - top_left - bottom_left +
             2 * (intensity(sample(src, w, h, x + 1, y)) -
                  intensity(sample(src, w, h, x - 1, y)));
    int dy = bottom_left + bottom_right - top_left - top_right +
             2 * (intensity(sample(src, w, h, x, y + 1)) -
                  intensity(sample(src, w, h, x, y - 1)));
    return ((dx < 0 ? -dx : dx) + (dy < 0 ? -dy : dy)) / 4;
}
static double sine(double a) {
    double b = a * a;
    return a * (1 - b * (1.0 / 6 - b * (1.0 / 120 - b / 5040)));
}
static Pixel distort(const Pixel *src, int w, int h, int x, int y, enum Effect effect) {
    if (effect == WAVE) {
        double phase = (y & 63) * (6.283185307179586 / 64);
        if (phase > 4.71238898038469) phase -= 6.283185307179586;
        else if (phase > 1.570796326794897) phase = 3.141592653589793 - phase;
        return sample(src, w, h, x + (int)(sine(phase) * (w / 16.0)), y);
    }
    double half_x = w * 0.5, half_y = h * 0.5;
    double nx = (x + 0.5 - half_x) / half_x, ny = (y + 0.5 - half_y) / half_y;
    double radius_sq = nx * nx + ny * ny;
    if (radius_sq >= 1) return src[y * w + x];
    if (effect == SWIRL) {
        double angle = 1.5 * (1 - radius_sq);
        double sn = sine(angle), cs = sine(1.570796326794897 - angle);
        double rotated_x = nx * cs - ny * sn;
        ny = nx * sn + ny * cs;
        nx = rotated_x;
    } else {
        double strength = effect == FISH_EYE ? -0.4 : 0.4;
        double factor = 1 + strength * (1 - radius_sq);
        nx *= factor;
        ny *= factor;
    }
    return sample(src, w, h, (int)((1 + nx) * half_x), (int)((1 + ny) * half_y));
}
static int solar(int channel) { return channel < 128 ? channel : 255 - channel; }

static void apply_pixels(Pixel *dst, const Pixel *src, int w, int h,
                         enum Effect effect, unsigned seed) {
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            Pixel p = src[y * w + x];
            int r = p >> 16, g = (p >> 8) & 255, b = p & 255;
            int v;
            switch (effect) {
            case EDGE:
                v = edge_value(src, w, h, x, y);
                p = rgb(v, v, v);
                break;
            case INVERT: p ^= 0xffffff; break;
            case SOLARIZE: p = rgb(solar(r), solar(g), solar(b)); break;
            case ROTATE_COLOR: p = rgb(g, b, r); break;
            case MAX_RGB:
                v = r > g ? r : g;
                if (b > v) v = b;
                p = rgb(r == v ? r : 0, g == v ? g : 0, b == v ? b : 0);
                break;
            case COMICS:
                p = edge_value(src, w, h, x, y) > 55 ? 0 :
                    rgb((r & 224) + 16, (g & 224) + 16, (b & 224) + 16);
                break;
            case GRAYSCALE:
                v = intensity(p);
                p = rgb(v, v, v);
                break;
            case SEPIA:
                p = rgb((393*r + 769*g + 189*b + 500) / 1000,
                        (349*r + 686*g + 168*b + 500) / 1000,
                        (272*r + 534*g + 131*b + 500) / 1000);
                break;
            case MIRROR: p = src[y * w + (w - x - 1)]; break;
            case REFLECTION: p = src[(h - y - 1) * w + x]; break;
            case NOISE:
                seed = seed * 1664525u + 1013904223u;
                v = (int)(seed >> 27) - 16;
                p = rgb(r + v, g + v, b + v);
                break;
            case WAVE: case SWIRL: case FISH_EYE: case INVERSE_FISH_EYE:
                p = distort(src, w, h, x, y, effect);
                break;
            case EMBOSS:
                v = 128 + intensity(sample(src, w, h, x + 1, y + 1)) -
                          intensity(sample(src, w, h, x - 1, y - 1));
                p = rgb(v, v, v);
                break;
            default: break;
            }
            dst[y * w + x] = p;
        }
    }
}
