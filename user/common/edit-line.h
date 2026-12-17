// One UTF-8 field per file manager. Callers supply prompt[], NAME_CELLS
// and ft_length. Keep byte offsets for storage and cell counts for display.
static unsigned caret, anchor, view_start;
static int single_component;
static const char *edit_error;
extern long text_clip_read(void *, unsigned long);
extern long text_clip_push(const char *, unsigned long);

static void begin_edit(const char *value, int component) {
    unsigned len = ft_length(value, sizeof prompt);
    if (len == sizeof prompt) len = 0;
    for (unsigned i = 0; i < len; ++i) prompt[i] = value[i];
    prompt[len] = 0;
    caret = len;
    view_start = 0;
    anchor = 0;
    single_component = component;
    edit_error = 0;
}

// Matches the U+3000..U+9FFF range in common/cjk16.inc. Check the
// continuations before consuming bytes from an untrusted clipboard string.
static unsigned name_cells(const char *name) {
    const unsigned char *s = (const unsigned char *)name;
    return s[0] >= 0xe3 && s[0] <= 0xe9 &&
           (s[1] & 192) == 128 && (s[2] & 192) == 128 ? 2 : 1;
}

static void clipped(char *out, const char *name, unsigned cells) {
    unsigned n = 0;
    // Even untrusted clipboard strings must fit in 4 bytes per cell.
    while (*name && cells) {
        unsigned width = name_cells(name);
        if (width > cells) break;
        cells -= width;
        out[n++] = *name++;
        for (unsigned extra = 0; extra < 3 && ((unsigned char)*name & 0xc0) == 0x80; ++extra)
            out[n++] = *name++;
    }
    out[n] = 0;
}

static unsigned next_char(unsigned pos) {
    if (prompt[pos]) {
        do ++pos; while (((unsigned char)prompt[pos] & 192) == 128);
    }
    return pos;
}

static unsigned prev_char(unsigned pos) {
    if (pos) {
        do --pos; while (pos && ((unsigned char)prompt[pos] & 192) == 128);
    }
    return pos;
}

static unsigned caret_column(void) {
    if (view_start > caret) view_start = 0;
    unsigned column = 0;
    for (unsigned pos = view_start; pos < caret; pos = next_char(pos))
        column += name_cells(prompt + pos);
    while (column > NAME_CELLS) {
        column -= name_cells(prompt + view_start);
        view_start = next_char(view_start);
    }
    return column;
}

static void place_caret(unsigned column) {
    caret = view_start;
    while (column && prompt[caret]) {
        unsigned width = name_cells(prompt + caret);
        if (width > column) break;
        column -= width;
        caret = next_char(caret);
    }
    anchor = caret;
}

static unsigned selection_start(void) { return caret < anchor ? caret : anchor; }
static unsigned selection_end(void) { return caret > anchor ? caret : anchor; }

// Return the visible highlight span in cells, excluding clipped characters.
static unsigned selection_columns(unsigned *left) {
    unsigned pos = view_start, col = 0;
    *left = 0;
    while (pos < selection_end()) {
        unsigned w = name_cells(prompt + pos);
        if (col + w > NAME_CELLS) break;
        col += w;
        pos = next_char(pos);
        if (pos <= selection_start()) *left = col;
    }
    return col - *left;
}

static int move_editor(unsigned raw, int extend) {
    if (raw == 0x147) caret = 0;
    else if (raw == 0x14f) caret = ft_length(prompt, sizeof prompt);
    else if (raw == 0x14b)
        caret = !extend && anchor != caret ? selection_start() : prev_char(caret);
    else if (raw == 0x14d)
        caret = !extend && anchor != caret ? selection_end() : next_char(caret);
    else return 0;
    if (!extend) anchor = caret;
    edit_error = 0;
    return 1;
}

// Validate all bytes before replacing a selection or shifting the suffix.
// The keyboard encoder and text_clip_read supply complete UTF-8 characters.
// Keep typed separators visible for the caller's submit-time validation.
// Silently removing one would change the requested filename.
static void replace_text(const char *s, unsigned n, int pasted) {
    unsigned end = ft_length(prompt, sizeof prompt);
    unsigned first = selection_start(), last = selection_end();
    if (n >= sizeof prompt - (end - (last - first))) {
        edit_error = "Text too long.";
        return;
    }
    for (unsigned i = 0; i < n; ++i) {
        unsigned c = (unsigned char)s[i];
        if (c < 32 || c == 127 || (pasted && single_component && (c == '/' || c == ':' || c == '\\'))) {
            edit_error = single_component ? "Enter a single name without separators." :
                                            "Only single-line text is allowed.";
            return;
        }
    }
    // Move the suffix including its terminator in the overlap-safe direction.
    unsigned target = first + n;
    if (target > last) {
        for (unsigned i = end + 1; i > last; --i) prompt[target + i - last - 1] = prompt[i-1];
    } else if (target < last) {
        for (unsigned i = last; i <= end; ++i) prompt[target + i - last] = prompt[i];
    }
    for (unsigned i = 0; i < n; ++i) prompt[first+i] = s[i];
    if (view_start > first) view_start = first;
    caret = anchor = target;
    edit_error = 0;
}

static int name_shortcut(unsigned raw) {
    if (raw == 0x1e) {
        caret = ft_length(prompt, sizeof prompt);
        anchor = 0;
    } else if (raw == 0x2e || raw == 0x2d) {
        unsigned first = caret == anchor ? 0 : selection_start();
        unsigned last = caret == anchor ? ft_length(prompt, sizeof prompt) : selection_end();
        if (last > first && text_clip_push(prompt + first, last - first) < 0) {
            edit_error = "Could not copy the text.";
            return 1;
        }
        if (raw == 0x2d) {
            anchor = first;
            caret = last;
            replace_text("", 0, 0);
        }
    } else if (raw == 0x2f) {
        static char edit_scratch[2 * sizeof prompt];
        long n = text_clip_read(edit_scratch, sizeof prompt);
        if (n <= 0) edit_error = "Cannot paste this clipboard item as text.";
        else replace_text(edit_scratch, n, 1);
        return 1;
    } else return 0;
    edit_error = 0;
    return 1;
}

static void edit_name(unsigned raw, unsigned character) {
    edit_error = 0;
    if (move_editor(raw, 0)) return;
    if (raw == 0x0e || raw == 0x153) {
        if (caret == anchor) anchor = raw == 0x0e ? prev_char(caret) : next_char(caret);
        replace_text("", 0, 0);
    } else if (character >= 32 && character <= 0x10ffff &&
               (character < 0xd800 || character > 0xdfff)) {
        char encoded[4];
        unsigned n = character < 128 ? 1 : character < 2048 ? 2 : character < 65536 ? 3 : 4;
        for (unsigned i = n; i > 1; --i) {
            encoded[i-1] = (char)(128 | (character & 63));
            character >>= 6;
        }
        encoded[0] = (char)(character | (n == 1 ? 0 : n == 2 ? 192 : n == 3 ? 224 : 240));
        replace_text(encoded, n, 0);
    }
}
