// Native port of O. Bogomaz's programs/games/console15/c_code.c.
extern unsigned system_seed(void);
extern long console_out(const char *, unsigned long);
extern long read_key(unsigned char *);

static const char mention[] = "Arrows to move left, up, right or down, or 'Esc' to exit: \n\n";
static const char not_valid_move[] = "Not valid move.\n\n";
static unsigned char field[4][4];
static int emptyCell_x, emptyCell_y;
static unsigned seed_o;

static int send(const char *p, unsigned n)
{
    while (n) {
        long written = console_out(p,n);
        if (written <= 0) return 0;
        p += written;
        n -= written;
    }
    return 1;
}

#define PRINT(s) send(s, sizeof(s)-1)

// Original generator from console15/system/stdlib.c.
static unsigned next_random(void)
{
    seed_o = seed_o * 0x15a4e35 + 1;
    return seed_o >> 16;
}

// Original win rule: positions 1 through 13. The remaining two tiles
// necessarily occur in order when the deal is solvable.
static int notEndYet(void)
{
    for (int i=0; i<13; ++i)
        if (field[i%4][i/4] != i+1) return 0;
    return 1;
}

static void init(void)
{
    seed_o = system_seed();
    do {
        for (int x=0; x<4; ++x)
            for (int y=0; y<4; ++y)
                field[x][y] = 0;
        for (int i=1; i<=15;) {
            int x=next_random()%4, y=next_random()%4;
            if (!field[x][y]) field[x][y] = i++;
        }
        int inversions=0;
        for (int i=0; i<16; ++i) {
            int value=field[i%4][i/4];
            if (!value) {
                emptyCell_x=i%4;
                emptyCell_y=i/4;
            } else {
                for (int j=0; j<i; ++j)
                    if (field[j%4][j/4] > value) ++inversions;
            }
        }
        // A 4x4 puzzle requires odd parity of inversions + row from bottom.
        // Swap two numbered tiles if necessary, leaving the blank in place.
        if (!((inversions + 4 - emptyCell_y) & 1)) {
            int y = emptyCell_y == 0 ? 1 : 0;
            unsigned char tmp=field[0][y];
            field[0][y]=field[1][y];
            field[1][y]=tmp;
        }
    } while (notEndYet());
}

static int printField(void)
{
    char board[4*(4*3+2)+2];
    unsigned n=0;
    for (int i=0; i<4; ++i) {
        for (int j=0; j<4; ++j) {
            unsigned v=field[j][i];
            board[n++]=' ';
            board[n++]=v>=10 ? '1' : ' ';
            board[n++]=v ? '0'+v%10 : '_';
        }
        board[n++]='\n';
        board[n++]='\n';
    }
    board[n++]='\n';
    board[n++]='\n';
    return send(board,n);
}

// Arrows indicate the direction of the numbered tile, not the blank.
static int move(void)
{
    unsigned char c;
    while (read_key(&c)==1) {
        int x=emptyCell_x, y=emptyCell_y;
        switch (c) {
        case 6:  --x; break; // Right
        case 14: --y; break; // Down
        case 2:  ++x; break; // Left
        case 16: ++y; break; // Up
        case 3: case 4: case 27: return 0;
        default:
            if (!PRINT(mention)) return 0;
            continue;
        }
        if ((unsigned)x>=4 || (unsigned)y>=4) {
            if (!PRINT(not_valid_move)) return 0;
            continue;
        }
        field[emptyCell_x][emptyCell_y]=field[x][y];
        field[x][y]=0;
        emptyCell_x=x;
        emptyCell_y=y;
        return 1;
    }
    return 0;
}

int tool_main(const char *args)
{
    (void)args;
    init();
    if (!PRINT("Console15 by O.Bogomaz\n") || !PRINT(mention)) return 1;
    do {
        if (!printField()) return 1;
        if (notEndYet()) {
            unsigned char c;
            if (!PRINT("\nYou win!\n")) return 1;
            read_key(&c);
            return 0;
        }
    } while (move());
    return 0;
}
