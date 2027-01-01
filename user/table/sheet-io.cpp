#include "table.h"

enum { FILE_LIMIT = 6 * 1024 * 1024, HEAP_RESIZE = 57,
       STREAM_BEGIN = 6, STREAM_APPEND = 7, STREAM_COMMIT = 8, STREAM_CANCEL = 9 };

struct Storage {
    Sheet sheet, incoming;
    char clipboard[SIDE][SIDE][CELL_BYTES];
    char *file() { return reinterpret_cast<char *>(this + 1); }
};

static Storage *storage;
static const char signature[] = "KolibriTable File";
static char write_buffer[4096];
static unsigned write_size;
static int write_failed;

void *memset(void *dst, int value, Size size) {
    auto *d = static_cast<unsigned char *>(dst);
    for (Size i = 0; i < size; ++i) d[i] = value;
    return dst;
}

void *memcpy(void *dst, const void *src, Size size) {
    auto *d = static_cast<unsigned char *>(dst);
    const auto *s = static_cast<const unsigned char *>(src);
    for (Size i = 0; i < size; ++i) d[i] = s[i];
    return dst;
}

static void empty_sheet(Sheet *s) {
    memset(s, 0, sizeof *s);
    for (unsigned i=0;i<SIDE;++i) { s->width[i]=82; s->height[i]=21; }
}

static int csv_name(const char *name) {
    unsigned n = length(name);
    return n >= 4 && name[n-4]=='.' && upper(name[n-3])=='C' &&
           upper(name[n-2])=='S' && upper(name[n-1])=='V';
}

static int bounded_integer(const char **text, unsigned *value, unsigned limit) {
    const char *s = *text;
    unsigned n = 0;
    if (!digit(*s)) return 0;
    do {
        n = n * 10 + (*s++ - '0');
        if (n > limit) return 0;
    } while (digit(*s));
    *value = n;
    *text = s;
    return 1;
}

static int line_end(const char **text) {
    const char *s = *text;
    if (*s == '\r') ++s;
    if (*s != '\n') return 0;
    *text = s + 1;
    return 1;
}

static int sizes(const char **text, unsigned short *out) {
    const char *s = *text;
    for (unsigned i = 0; i < SIDE; ++i) {
        unsigned size;
        if (!bounded_integer(&s, &size, 4096) || size < 15) return 0;
        out[i] = size;
        if (i+1 < SIDE) {
            if (*s != ',') return 0;
            ++s;
        }
    }
    if (!line_end(&s)) return 0;
    *text = s;
    return 1;
}

static int import_table(Sheet *s, const char *p) {
    for (unsigned i=0;signature[i];++i) if (*p++ != signature[i]) return 0;
    if (!line_end(&p) || !sizes(&p, s->width) || !sizes(&p, s->height)) return 0;
    while (*p) {
        unsigned col, row, count = 0;
        if (!bounded_integer(&p, &col, SIDE) || !col || *p++ != ' ' ||
            !bounded_integer(&p, &row, SIDE) || !row || *p++ != ':') return 0;
        char *cell = s->cell[row-1][col-1].text;
        while (*p && *p != '\r' && *p != '\n') {
            if (count == CELL_BYTES-1) return 0;
            cell[count++] = *p++;
        }
        cell[count] = 0;
        if (*p && !line_end(&p)) return 0;
    }
    return 1;
}

static char separator(const char *p) {
    unsigned commas = 0, semicolons = 0, sampled = 0;
    int quoted = 0;
    while (*p && sampled++ < 512) {
        char c = *p++;
        if (c == '"') quoted = !quoted;
        if (!quoted) {
            if (c == ',') ++commas;
            if (c == ';') ++semicolons;
        }
    }
    return semicolons > commas ? ';' : ',';
}

static int import_csv(Sheet *s, const char *p) {
    char sep = separator(p);
    unsigned row = 0;
    while (*p) {
        if (row == SIDE) return 0;
        for (unsigned col=0;;++col) {
            // The original writer emits a trailing delimiter after every field.
            if (col == SIDE) {
                if (*p && *p != '\r' && *p != '\n') return 0;
                break;
            }
            char *cell = s->cell[row][col].text;
            unsigned n = 0;
            if (*p == '"') {
                ++p;
                for (;;) {
                    char c = *p;
                    if (!c || c == '\n' || c == '\r') return 0;
                    ++p;
                    if (c == '"') {
                        if (*p != '"') break;
                        ++p;
                    }
                    if (n == CELL_BYTES-1) return 0;
                    cell[n++] = c;
                }
            } else {
                while (*p && *p != sep && *p != '\r' && *p != '\n') {
                    if (n == CELL_BYTES-1) return 0;
                    cell[n++] = *p++;
                }
            }
            cell[n] = 0;
            if (*p != sep) break;
            ++p;
        }
        if (*p && !line_end(&p)) return 0;
        ++row;
    }
    return 1;
}

static int load_sheet(const char *path) {
    struct { Size size; char rest[56]; } stat;
    if (OS(SYS_STAT,path,&stat,0,0) || stat.size > FILE_LIMIT) return 0;
    if (OS(SYS_SYSTEM,HEAP_RESIZE,sizeof *storage + stat.size + 1,0,0) < 0) return 0;
    long fd = OS(SYS_OPEN,path,0,0,0);
    Size pos = 0;
    if (fd >= 0) {
        while (pos < stat.size) {
            long got = OS(SYS_READ,fd,storage->file()+pos,stat.size-pos,0);
            if (got <= 0) break;
            pos += got;
        }
        char extra;
        long end = OS(SYS_READ,fd,&extra,1,0);
        OS(SYS_CLOSE,fd,0,0,0);
        if (end != 0) fd = -1;
    }
    int ok = 0;
    if (fd >= 0 && pos == stat.size) {
        storage->file()[pos] = 0;
        if (length(storage->file()) == pos) {
            empty_sheet(&storage->incoming);
            ok = csv_name(path) ? import_csv(&storage->incoming,storage->file()) :
                                  import_table(&storage->incoming,storage->file());
            if (ok) memcpy(&storage->sheet, &storage->incoming, sizeof(Sheet));
        }
    }
    OS(SYS_SYSTEM,HEAP_RESIZE,sizeof *storage,0,0);
    return ok;
}

static void flush_output(void) {
    if (write_size && !write_failed)
        write_failed = OS(SYS_MUTATE,STREAM_APPEND,write_buffer,write_size,0) != 0;
    write_size = 0;
}

static void emit_char(char c) {
    if (write_size == sizeof write_buffer) flush_output();
    write_buffer[write_size++] = c;
}
static void emit_text(const char *text) { while (*text) emit_char(*text++); }
static void emit_number(unsigned number) {
    char buf[12];
    uint_text(buf,number);
    emit_text(buf);
}
static void emit_sizes(const unsigned short *list) {
    for (unsigned i=0;i<SIDE;++i) {
        if (i) emit_char(',');
        emit_number(list[i]);
    }
    emit_char('\n');
}

static void export_table(Sheet *s) {
    emit_text(signature); emit_char('\n');
    emit_sizes(s->width); emit_sizes(s->height);
    for (unsigned row=0;row<SIDE;++row)
        for (unsigned col=0;col<SIDE;++col) {
            const char *text = s->cell[row][col].text;
            if (!*text) continue;
            emit_number(col+1); emit_char(' '); emit_number(row+1); emit_char(':');
            emit_text(text); emit_char('\n');
        }
}

static void export_csv(Sheet *s) {
    int left=SIDE, right=-1, top=SIDE, bottom=-1;
    for (int row=0;row<SIDE;++row)
        for (int col=0;col<SIDE;++col)
            if (s->cell[row][col].text[0]) {
                left=smaller(left,col); right=greater(right,col);
                top=smaller(top,row); bottom=greater(bottom,row);
            }
    for (int row=top;row<=bottom;++row) {
        for (int col=left;col<=right;++col) {
            if (col != left) emit_char(',');
            char number[32];
            const char *text = formatted_cell(s,row,col,number);
            if (!*text) continue;
            emit_char('"');
            while (*text) {
                if (*text == '"') emit_char('"');
                emit_char(*text++);
            }
            emit_char('"');
        }
        emit_char('\n');
    }
}

static int save_sheet(const char *path) {
    if (OS(SYS_MUTATE,STREAM_BEGIN,path,0,0)) return 0;
    write_size=0;
    write_failed=0;
    if (csv_name(path)) export_csv(&storage->sheet);
    else export_table(&storage->sheet);
    flush_output();
    if (!write_failed && !OS(SYS_MUTATE,STREAM_COMMIT,0,0,0)) return 1;
    OS(SYS_MUTATE,STREAM_CANCEL,0,0,0);
    return 0;
}
