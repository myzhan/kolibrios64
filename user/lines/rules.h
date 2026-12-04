/* Color Lines board order matches the original, with y varying first. */
enum { SIDE = 9, CELLS = SIDE * SIDE };
typedef struct {
    unsigned char board[CELLS], preview[3];
    int selected, occupied;
    unsigned seed, score, record;
} Lines;

static unsigned pick(Lines *g, unsigned limit) {
    g->seed = g->seed * 134775813u + 1;
    return g->seed % limit;
}
static int cell_at(int x, int y) {
    if ((unsigned)x >= SIDE || (unsigned)y >= SIDE) return -1;
    return x * SIDE + y;
}
static int connected(const Lines *g, int from, int to) {
    static const signed char step[4][2] = {{1,0},{-1,0},{0,1},{0,-1}};
    unsigned char visited[CELLS] = {0}, queue[CELLS];
    int tail = 1;
    queue[0] = from;
    visited[from] = 1;
    for (int head = 0; head < tail; ++head) {
        int here = queue[head];
        for (int d = 0; d < 4; ++d) {
            int next = cell_at(here / SIDE + step[d][0], here % SIDE + step[d][1]);
            if (next < 0 || visited[next] || g->board[next]) continue;
            if (next == to) return 1;
            visited[next] = 1;
            queue[tail++] = next;
        }
    }
    return 0;
}
/* Count all axes before changing the board. The crossing piece scores once. */
static int clear_lines(Lines *g, int at) {
    static const signed char axis[4][2] = {{0,1},{1,0},{1,1},{1,-1}};
    unsigned char marked[CELLS] = {0};
    int removed = 0;
    for (int d = 0; d < 4; ++d) {
        int dx = axis[d][0], dy = axis[d][1], span[SIDE], count = 1;
        span[0] = at;
        for (int sign = -1; sign <= 1; sign += 2) {
            int x = at / SIDE, y = at % SIDE;
            for (;;) {
                x += sign * dx;
                y += sign * dy;
                int i = cell_at(x,y);
                if (i < 0 || g->board[i] != g->board[at]) break;
                span[count++] = i;
            }
        }
        if (count >= 5)
            for (int k = 0; k < count; ++k) marked[span[k]] = 1;
    }
    for (int i = 0; i < CELLS; ++i) {
        if (!marked[i]) continue;
        g->board[i] = 0;
        ++removed;
    }
    g->score += removed;
    g->occupied -= removed;
    return removed;
}
static void add_piece(Lines *g, unsigned color) {
    unsigned slot = pick(g, CELLS - g->occupied);
    for (int i = 0; i < CELLS; ++i) {
        if (g->board[i] || slot-- != 0) continue;
        g->board[i] = color;
        ++g->occupied;
        clear_lines(g,i);
        return;
    }
}
static void next_colors(Lines *g) {
    for (int i = 0; i < 3; ++i) g->preview[i] = 1 + pick(g,7);
}
static void new_board(Lines *g) {
    for (int i = 0; i < CELLS; ++i) g->board[i] = 0;
    g->selected = -1;
    g->score = g->occupied = 0;
    while (g->occupied < 5) add_piece(g,1 + pick(g,7));
    next_colors(g);
}
static void play_cell(Lines *g, int at) {
    if (g->board[at]) {
        g->selected = g->selected == at ? -1 : at;
        return;
    }
    int from = g->selected;
    if (from < 0 || !connected(g,from,at)) return;
    g->board[at] = g->board[from];
    g->board[from] = 0;
    g->selected = -1;
    if (clear_lines(g,at)) return;
    for (int i = 0; i < 3; ++i) {
        add_piece(g,g->preview[i]);
        if (g->occupied == CELLS) {
            if (g->score > g->record) g->record = g->score;
            return;
        }
    }
    next_colors(g);
}
