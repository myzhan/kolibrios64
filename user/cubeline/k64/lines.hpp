// GL_LINES backend for Cubeline's modelview (translation, X, Y, Z) and
// perspective projection. Transform each endpoint once, then rasterize
// only intersecting lines in each band. Depth is reciprocal eye distance.
struct Vertex { int x, y, r, g, b; float inverse_z; };

struct Context {
    int left, header, w, h;
    int matrix, clear_mask;
    bool depth_test, drawing;
    float near_z, far_z, scale_x, scale_y, clear_depth;
    float tx, ty, tz, sine[3], cosine[3];
    int red, green, blue, count;
    Vertex vertices[3 * 4 * 2 * 12]; // 3 axes, 4 edges, 2 endpoints, 11 steps
};

static Context context;

static KOSGLContext kosglCreateContext(int, int) {
    return &context;
}

static void kosglMakeCurrent(int x, int y, int w, int h, KOSGLContext ctx) {
    ctx->left = x;
    ctx->header = y;
    ctx->w = w;
    ctx->h = h;
}

static void kosglDestroyContext(KOSGLContext ctx) {
    if (ctx == cgl) {
        restore();
        cgl = nullptr;
    }
}

static void glViewport(int x, int y, int w, int h) {
    kosglMakeCurrent(x, height - y - h, w, h, cgl);
}
static void glMatrixMode(int mode) { cgl->matrix = mode; }
static void glLoadIdentity() {
    if (cgl->matrix == GL_MODELVIEW) {
        cgl->tx = cgl->ty = cgl->tz = 0;
        for (int i = 0; i < 3; ++i) {
            cgl->sine[i] = 0;
            cgl->cosine[i] = 1;
        }
    } else {
        cgl->scale_x = cgl->scale_y = 1;
    }
}
static void gluPerspective(float fov, float aspect, float near_z, float far_z) {
    float s, c;
    angle_sincos(fov * 0.00872664626f, &s, &c);
    cgl->scale_y = c / (2 * s);
    cgl->scale_x = cgl->scale_y / aspect;
    cgl->near_z = near_z;
    cgl->far_z = far_z;
}
static void glTranslatef(float x, float y, float z) {
    cgl->tx += x;
    cgl->ty += y;
    cgl->tz += z;
}
static void glRotatef(float degrees, float x, float y, float z) {
    int axis = x ? 0 : y ? 1 : 2;
    if (x || y || z)
        angle_sincos(degrees * 0.01745329252f, &cgl->sine[axis], &cgl->cosine[axis]);
}
static void glClearDepth(float d) { cgl->clear_depth = d; }
static void glClear(int mask) { cgl->clear_mask = mask; }
static void glEnable(int cap) {
    // Face culling has no effect on line primitives.
    if (cap == GL_DEPTH_TEST) cgl->depth_test = true;
}

static int channel(float value) { return int(value * 255.0f + 0.5f); }
static void glColor3f(float r, float g, float b) {
    cgl->red = channel(r);
    cgl->green = channel(g);
    cgl->blue = channel(b);
}
static void glBegin(int mode) {
    cgl->drawing = mode == GL_LINES;
    cgl->count = 0;
}
static void glVertex3f(float x, float y, float z) {
    Context &g = *cgl;
    if (!g.drawing || g.count >= int(sizeof(g.vertices) / sizeof(Vertex))) fail();
    const float *s = g.sine, *c = g.cosine;
    // OpenGL post-multiplication applies Rz, Ry, Rx, then translation.
    float x1 = x * c[2] - y * s[2], y1 = x * s[2] + y * c[2];
    float x2 = x1 * c[1] + z * s[1], z2 = z * c[1] - x1 * s[1];
    float y3 = y1 * c[0] - z2 * s[0], z3 = y1 * s[0] + z2 * c[0];
    float distance = -g.tz - z3;
    if (distance < g.near_z || distance > g.far_z) fail();
    float inv = 1.0f / distance;
    Vertex &v = g.vertices[g.count++];
    v.x = int(g.left + g.w * (0.5f + (x2 + g.tx) * g.scale_x * inv));
    v.y = int(g.header + g.h * (0.5f - (y3 + g.ty) * g.scale_y * inv));
    v.r = g.red;
    v.g = g.green;
    v.b = g.blue;
    v.inverse_z = inv;
}
static void glEnd() {
    cgl->drawing = false;
    cgl->count &= ~1;
}

static void interpolate_line(const Vertex *a, const Vertex *b) {
    if ((a->y < top && b->y < top) || (a->y >= bottom && b->y >= bottom)) return;
    int dx = b->x - a->x, dy = b->y - a->y;
    int abs_x = dx < 0 ? -dx : dx, abs_y = dy < 0 ? -dy : dy;
    int steps = abs_x > abs_y ? abs_x : abs_y;
    float reciprocal = steps ? 1.0f / steps : 0;
    for (int i = 0; i <= steps; ++i) {
        float t = i * reciprocal;
        int x = (int)(a->x + t * dx + 0.5f), y = (int)(a->y + t * dy + 0.5f);
        if ((unsigned)x >= (unsigned)width || y < cgl->header || y < top || y >= bottom) continue;
        int index = (y - top) * width + x;
        unsigned z = (unsigned)((a->inverse_z + (b->inverse_z - a->inverse_z) * t) * 16777216);
        if (cgl->depth_test && z <= depth[index]) continue;
        depth[index] = z;
        int r = (int)(a->r + (b->r - a->r) * t + 0.5f);
        int g = (int)(a->g + (b->g - a->g) * t + 0.5f);
        int bl = (int)(a->b + (b->b - a->b) * t + 0.5f);
        pixels[index] = (r << 16) | (g << 8) | bl;
    }
}

static void kosglSwapBuffers() {
    for (top = 0; top < height; top += BAND) {
        bottom = top + BAND < height ? top + BAND : height;
        if (cgl->clear_mask & GL_COLOR_BUFFER_BIT) clear_pixels(pixels, width * (bottom - top));
        if ((cgl->clear_mask & GL_DEPTH_BUFFER_BIT) && cgl->clear_depth == 1.0f)
            clear_pixels(depth, width * (bottom - top));
        for (int i = 0; i < cgl->count; i += 2)
            interpolate_line(&cgl->vertices[i], &cgl->vertices[i + 1]);
        if (!top) overlay();
        if (fullscreen && upload_band(pixels, top, bottom - top) < 0) {
            restore();
            return;
        }
    }
    if (fullscreen) {
        if (native_call(13, 28, 2, 1, 0) < 0) restore();
    } else {
        present(width, height);
    }
}
