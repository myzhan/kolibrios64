// Dieter Marfurt's MOS3DE. Port of updateworld and the affine quad mapper
// in programs/demos/mos3de/mos3de.asm and its mos3d.bb reference.
enum { WIDTH = 320, HEIGHT = 240, ONE = 65536, EDGE = 63 * ONE };
typedef struct { int x, y, u, v; } Vertex;
typedef struct { Vertex p[4]; int depth; } Quad;

static int scaled(int n) { return n / 6553; }

// Interpolate on half-open spans so adjacent faces share their boundary.
static int interpolate(int a, int b, int t, int length) {
    return a + (long long)(b - a) * t / length;
}

static void paint(unsigned *dst, const unsigned *texture, const Vertex *p) {
    int top = HEIGHT, bottom = 0;
    for (int i = 0; i < 4; i++) {
        if (p[i].y < top) top = p[i].y;
        if (p[i].y > bottom) bottom = p[i].y;
    }
    if (top < 0) top = 0;
    if (bottom > HEIGHT) bottom = HEIGHT;
    for (int y = top; y < bottom; y++) {
        Vertex l = { .x = WIDTH }, r = { .x = -1 };
        for (int i = 0; i < 4; i++) {
            const Vertex *a = p+i, *b = p+((i+1)&3);
            if ((a->y <= y) == (b->y <= y)) continue;
            int t = y - a->y, h = b->y - a->y;
            Vertex point = {
                interpolate(a->x*ONE, b->x*ONE, t, h) >> 16, y,
                interpolate(a->u, b->u, t, h), interpolate(a->v, b->v, t, h)
            };
            if (point.x < l.x) l = point;
            if (point.x > r.x) r = point;
        }
        int w = r.x - l.x;
        if (w <= 0) continue;
        int du = (r.u - l.u) / w, dv = (r.v - l.v) / w;
        int x = l.x < 0 ? 0 : l.x;
        int u = l.u + du*(x-l.x), v = l.v + dv*(x-l.x);
        for (; x < r.x && x < WIDTH; x++, u += du, v += dv)
            dst[y*WIDTH+x] = texture[(v >> 16)*64 + (u >> 16)];
    }
}

void render(unsigned *dst, const int *mesh, const int *sine,
            const unsigned *texture, int angle, int factor) {
    int s = sine[angle], c = sine[(angle+900)%3600];
    int sg = sine[angle*2%3600], cg = sine[(angle*2+900)%3600];
    Quad faces[6];
    int order[6];
    for (int i = 0; i < 6; i++) {
        Quad *face = faces+i;
        face->depth = 0;
        for (int j = 0; j < 4; j++, mesh += 3) {
            int x = mesh[0], y = mesh[1], z = mesh[2];
            int x1 = scaled(z*sg + x*cg), z1 = scaled(z*cg - x*sg);
            int y2 = scaled(y*c - z1*s), z2 = scaled(y*s + z1*c);
            int x3 = scaled(y2*s + x1*c), y3 = scaled(y2*c - x1*s);
            int px = (x3*200 | 1)/(z2+500), py = (y3*200 | 1)/(z2+500);
            face->p[j] = (Vertex){
                160 + ((px*factor)>>5), 120 + ((py*factor)>>5),
                (j == 1 || j == 2) ? EDGE : 0, j >= 2 ? EDGE : 0
            };
            if (z2+256 > face->depth) face->depth = z2+256;
        }
        // Original z-buffer stores one face ID per depth. Six sorted
        // indices give the same far-to-near traversal without a 40KB table.
        int k = i;
        while (k && faces[order[k-1]].depth <= face->depth) {
            order[k] = order[k-1];
            k--;
        }
        order[k] = i;
    }
    for (int i = 0; i < 6; i++) paint(dst, texture, faces[order[i]].p);
}
