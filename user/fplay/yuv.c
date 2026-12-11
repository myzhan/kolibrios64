/* AVI YUV frames use top-down scanlines and studio-range BT.601 color. */
static unsigned color_byte(int value) {
    if (value < 0) return 0;
    return value > 255 ? 255 : value;
}

static unsigned yuv_rgb(int luma, int u, int v) {
    luma = 298*(luma-16);
    u -= 128;
    v -= 128;
    unsigned r = color_byte((luma + 409*v + 128) >> 8);
    unsigned g = color_byte((luma - 100*u - 208*v + 128) >> 8);
    unsigned b = color_byte((luma + 516*u + 128) >> 8);
    return r<<16 | g<<8 | b;
}

static void render_yuv_row(const unsigned char *packet, unsigned row, unsigned *output, unsigned width) {
    const unsigned char *luma = packet + row*movie.stride;
    if (movie.video_codec == VIDEO_YUY2 || movie.video_codec == VIDEO_UYVY) {
        unsigned y_at = movie.video_codec == VIDEO_UYVY;
        unsigned u_at = 1-y_at;
        for (unsigned x = 0; x < width; ++x) {
            unsigned source = source_columns[x];
            const unsigned char *pair = luma+(source & ~1u)*2;
            output[x] = yuv_rgb(pair[y_at+2*(source & 1)], pair[u_at], pair[u_at+2]);
        }
        return;
    }
    unsigned plane = movie.stride*movie.height;
    if (movie.video_codec == VIDEO_NV12) {
        const unsigned char *chroma = packet+plane+row/2*movie.stride;
        for (unsigned x = 0; x < width; ++x) {
            unsigned source = source_columns[x], uv = source & ~1u;
            output[x] = yuv_rgb(luma[source], chroma[uv], chroma[uv+1]);
        }
        return;
    }
    const unsigned char *u = packet+plane+row/2*(movie.stride/2);
    const unsigned char *v = u+plane/4;
    if (movie.video_codec == VIDEO_YV12) {
        const unsigned char *swap = u;
        u = v;
        v = swap;
    }
    for (unsigned x = 0; x < width; ++x) {
        unsigned source = source_columns[x];
        output[x] = yuv_rgb(luma[source], u[source/2], v[source/2]);
    }
}
