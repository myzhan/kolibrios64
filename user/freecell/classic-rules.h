/* Alexandr Gorbovets' FreeCell for MeOS, programs/games/freecell/freecell.asm.
 * Each card is rank * 4 + suit. The low two suits are the same color.
 * Piles 0..7 are columns, 8..11 are cells, 12..15 are foundations.
 */
static int selected, count[16], cards[16][52];
static unsigned randseed, history[100], times_called, seeded;

static void clear_table(void) {
    selected = -1;
    for (int p = 0; p < 16; ++p) {
        count[p] = 0;
        for (int i = 0; i < 52; ++i) cards[p][i] = -1;
    }
}

/* The first window is empty. New game continues the generator's history. */
static void init_rules(unsigned seed) {
    clear_table();
    randseed = seed * 0xa59e3f1cu;
    seeded = 1;
    times_called = 0;
    for (int i = 0; i < 100; ++i) history[i] = 0;
}

static unsigned draw_index(void) {
    static const unsigned char increments[] = {58, 1, 4, 79, 3, 2, 151};
    static const unsigned char taps[] = {8, 9, 88, 43, 12, 63, 24};
    unsigned i = randseed % 7;
    randseed += increments[i] + history[taps[i]];
    /* The original DIV BX divides DX:AX with DX cleared by SHL EDX,16. */
    randseed += history[(randseed & 65535u) % 100] * history[47] + 0x4ae783au;
    unsigned result = (randseed + history[history[6] % 100]) % 52;
    times_called = (times_called + 1) % 100;
    history[times_called] = randseed;
    return result;
}

static void deal(unsigned seed) {
    if (!seeded) init_rules(seed);
    else clear_table();
    unsigned long long used = 0;
    for (int i = 0; i < 52; ++i) {
        unsigned j = draw_index();
        if (used & (1ULL << j)) {
            int forward = draw_index() < 26;
            /* Preserve unsigned DEC followed by DIV 52. Underflow maps
             * to 47, so escape that cycle if only 48..51 remain. */
            do {
                if (!j && (used & ((1ULL << 48) - 1)) == ((1ULL << 48) - 1))
                    forward = 1;
                j = (forward ? j + 1 : j - 1) % 52;
            } while (used & (1ULL << j));
        }
        used |= 1ULL << j;
        int column = i % 8;
        cards[column][count[column]++] = (int)j;
    }
}

static void click(int pile) {
    if ((unsigned)pile >= 16) return;
    if (selected < 0) {
        if (pile < 12 && count[pile]) selected = pile;
        return;
    }
    if (selected == pile) {
        selected = -1;
        return;
    }

    int card = cards[selected][count[selected]-1];
    int n = count[pile];
    if (pile >= 12) {
        /* An ace establishes the suit in any empty foundation. */
        if (n ? card != cards[pile][n-1] + 4 : card >= 4) return;
    } else if (pile >= 8) {
        if (n) return;
    } else if (n) {
        int top = cards[pile][n-1];
        if (top / 4 != card / 4 + 1 || !((top ^ card) & 2)) return;
    }

    cards[selected][--count[selected]] = -1;
    cards[pile][count[pile]++] = card;
    selected = -1;
}
