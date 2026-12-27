/* SPDX-License-Identifier: GPL-2.0-only
 * BoxLib TextEditor syntax tables, after IgorA's t_edit.asm (2021).
 * The editor owns the uncompressed .syn bytes. The on-disk TexColViv
 * contains a 32-bit offset, never a pointer into the writer's address space.
 */
#include <clayer/t_edit.h>
#include <string.h>

typedef struct {
    unsigned char word[40];
    unsigned help;
    unsigned char flags, end, escape, color;
} SyntaxWord;
typedef char syntax_record_size[sizeof(SyntaxWord) == 48 ? 1 : -1];

enum {
    SYN_LEFT = 1, SYN_RIGHT = 2, SYN_RANGE = 4,
    SYN_LEFT_ALPHA = 8, SYN_RIGHT_ALPHA = 16
};

int ted_init_syntax_file(tedit *t)
{
    if (!t) return 0;
    /* A failed reload may already have overwritten the old file. Disable
       every derived view before validating the new bytes. */
    t->help_id = ~0u;
    t->help_text_f1 = NULL;
    t->key_words_count = 0;
    t->key_words_data = NULL;
    t->colors_text_count = 1;
    t->text_colors = &t->color_wnd_text;
    if (t->colors) memset(t->colors, 0, t->length);
    if (!t->arr_key_pos) return 0;
    memset(t->arr_key_pos, 0xff, 256 * sizeof(unsigned));

    unsigned size = t->syntax_file_size;
    if (!t->syntax_file || size < 36 || size > t->syntax_capacity) return 0;
    unsigned *header = (unsigned *)t->syntax_file;
    unsigned palette = header[0], count = header[1];
    if (!palette || palette > 256 || palette > (size - 32) / 4) return 0;
    unsigned start = 32 + 4 * palette;
    if (count > (size - start) / sizeof(SyntaxWord)) return 0;
    SyntaxWord *words = (SyntaxWord *)(t->syntax_file + start);
    char *help = (char *)(words + count);
    unsigned help_size = size - start - count * sizeof(SyntaxWord);
    /* Every nonzero relative offset must have a terminating NUL before EOF.
       Trimming once avoids repeatedly scanning shared dictionary strings. */
    while (help_size && help[help_size - 1]) --help_size;
    unsigned first[256];
    memset(first, 0xff, sizeof(first));
    for (unsigned i = 0; i < count; ++i) {
        SyntaxWord *k = words + i;
        unsigned c = k->word[0];
        if (!c || !memchr(k->word, 0, sizeof(k->word)) ||
            k->color >= palette || (k->flags & ~31u) ||
            (k->help && k->help >= help_size)) return 0;
        /* KTCC's table indexes a contiguous group for each initial byte.
           Groups can be ordered by signed CP866 bytes or unsigned bytes. */
        if (first[c] == ~0u) first[c] = i;
        else if (words[i-1].word[0] != c) return 0;
    }

    memcpy(t->arr_key_pos, first, sizeof(first));
    t->colors_text_count = palette;
    t->key_words_count = count;
    t->color_cursor = header[2];
    t->color_wnd_capt = header[3];
    t->color_wnd_work = header[4];
    t->color_wnd_bord = header[5];
    t->color_select = header[6];
    t->color_cur_text = header[7];
    t->text_colors = header + 8;
    t->color_wnd_text = t->text_colors[0];
    t->key_words_data = (unsigned char *)words;
    t->help_text_f1 = help;
    ted_init_scroll_bars(t, 1);
    ted_text_colored(t);
    return 1;
}

/* The original tab_alpha includes '_' and the ASCII letters. Extended
 * bytes can occur in the keys themselves but do not block a boundary. */
static int ted_alpha(unsigned c)
{
    return c == '_' || ((c | 32u) - 'a') < 26u;
}

static int ted_boundary(unsigned flags, unsigned c)
{
    if ((flags & (SYN_LEFT | SYN_LEFT_ALPHA)) && ted_alpha(c)) return 0;
    if ((flags & SYN_LEFT) && c - '0' < 10u) return 0;
    return 1;
}

typedef struct {
    unsigned end;
    unsigned char common, ordered;
} SyntaxGroup;

/* Find the longest keyword, narrowing the range after each byte. The
 * original asm.inc has a few out-of-order SF_ and SSF_ names, so keep
 * a linear fallback for those groups. */
static unsigned ted_match(SyntaxWord *words, SyntaxGroup *group, unsigned start,
                          const unsigned char *p, unsigned length, unsigned before,
                          unsigned *span)
{
    if (!ted_boundary(group->common, before)) return ~0u;
    unsigned end = group->end;
    unsigned result = ~0u, matched = 0;
    for (unsigned n = 1; start < end; ++n) {
        if (!group->ordered || end - start < 8) {
            for (; start < end; ++start) {
                SyntaxWord *k = words + start;
                unsigned j = n;
                while (j < length && k->word[j] && k->word[j] == p[j]) ++j;
                if (!k->word[j] && j > matched) {
                    result = start;
                    matched = j;
                }
            }
            break;
        }
        if (!words[start].word[n]) {
            result = start++;
            matched = n;
        }
        /* Binary documents may contain NUL. Do not match it against
           a keyword's terminator, even with duplicate dictionary keys. */
        if (n == length || !p[n]) break;
        unsigned lo = start, hi = end;
        while (lo < hi) {
            unsigned mid = lo + (hi - lo) / 2;
            if (words[mid].word[n] < p[n]) lo = mid + 1;
            else hi = mid;
        }
        start = lo;
        hi = end;
        while (lo < hi) {
            unsigned mid = lo + (hi - lo) / 2;
            if (words[mid].word[n] <= p[n]) lo = mid + 1;
            else hi = mid;
        }
        end = lo;
    }
    if (result == ~0u) return result;
    SyntaxWord *key = words + result;
    unsigned after = matched < length ? p[matched] : 0;
    if (!ted_boundary(key->flags, before) || !ted_boundary(key->flags >> 1, after))
        return ~0u;
    if (key->flags & SYN_RANGE) {
        /* The terminating byte is colored too. The file format stores
           one escape character and one end character, including CR. */
        unsigned previous = 0;
        while (matched < length) {
            unsigned c = p[matched++];
            if (c == key->end && (!key->escape || previous != key->escape)) break;
            previous = c;
        }
    }
    *span = matched;
    return result;
}

/* Use the same tokenizer for F1 as for painting. Adjacent words can
 * share a palette index, and a string can span several visible rows. */
static unsigned ted_scan(tedit *t, unsigned cursor)
{
    if (!t->length || !t->tex || !t->key_words_count ||
        !t->key_words_data || !t->arr_key_pos) return ~0u;
    SyntaxWord *words = (SyntaxWord *)t->key_words_data;
    SyntaxGroup groups[256];
    for (unsigned i = 0; i < t->key_words_count; ++i) {
        unsigned c = words[i].word[0];
        SyntaxGroup *g = groups + c;
        if (i == t->arr_key_pos[c]) {
            g->common = words[i].flags;
            g->ordered = 1;
        } else {
            g->common &= words[i].flags;
            if (memcmp(words[i-1].word, words[i].word, 40) > 0) g->ordered = 0;
        }
        g->end = i + 1;
    }
    const unsigned char *s = (const unsigned char *)t->tex;
    for (unsigned i = 0; i < t->length && i <= cursor; ) {
        unsigned first = t->arr_key_pos[s[i]];
        unsigned span = 0;
        if (first < t->key_words_count) {
            unsigned id = ted_match(words, groups + s[i], first, s + i,
                                    t->length - i, i ? s[i-1] : 0, &span);
            if (id != ~0u) {
                if (cursor - i < span) return id;
                if (cursor == ~0u) memset(t->colors + i, words[id].color, span);
            }
        }
        i += span ? span : 1;
    }
    return ~0u;
}

void ted_text_colored(tedit *t)
{
    if (!t) return;
    t->tim_co = t->tim_ch - t->tim_undo;
    t->help_id = ~0u;
    if (!t->colors) return;
    memset(t->colors, 0, t->length);
    ted_scan(t, ~0u);
}

int ted_show_help_f1(tedit *t)
{
    if (!t) return 0;
    t->help_id = ~0u;
    unsigned row = t->cur_y + (t->scr_w ? t->scr_w->position : 0);
    unsigned col = t->cur_x + (t->scr_h ? t->scr_h->position : 0);
    if (!t->tex || row < t->cur_y || col < t->cur_x) return 0;
    unsigned offset = ted_offset(t, row, col);
    if (offset >= t->length) return 0;
    t->help_id = ted_scan(t, offset);
    return t->help_id != ~0u;
}

const char *ted_help_word(tedit *t)
{
    if (!t || !t->key_words_data || t->help_id >= t->key_words_count) return NULL;
    return (const char *)((SyntaxWord *)t->key_words_data)[t->help_id].word;
}

const char *ted_help_text(tedit *t)
{
    if (!ted_help_word(t) || !t->help_text_f1) return NULL;
    unsigned offset = ((SyntaxWord *)t->key_words_data)[t->help_id].help;
    return offset ? t->help_text_f1 + offset : NULL;
}
