/* K64 console and file bindings for the unmodified KolibriOS C release
 * of GNU UnRTF by Zachary Thayer Smith. Distributed under GPL-2.0-or-later. */
#define attrstack_drop nested_attrstack_drop
#define attr_push unchecked_attr_push
#include "attr.c"
#undef attrstack_drop
#undef attr_push
#define word_string raw_word_string
#include "word.c"
#undef word_string
#undef main
#undef printf
#undef fopen
#undef fclose
#undef fread
#undef strcat
#include <stdarg.h>

extern int unrtf_main(int, char **);
extern int nopict_mode;
static const char *output;
static FILE *document;

/* attr.c restores the parent stack after a pop. At the outermost level
 * the parent it finds is the very stack it has just freed. */
void attrstack_drop(void) {
    AttrStack *stack = stack_of_stacks_top;
    if (stack && stack == stack_of_stacks) {
        attr_pop_all();
        stack_of_stacks_top = stack_of_stacks = NULL;
        my_free((char *)stack);
    } else nested_attrstack_drop();
}

void attr_push(int attr, char *param) {
    /* tos is the last occupied slot. The original checks before ++tos. */
    if (stack_of_stacks_top && stack_of_stacks_top->tos >= MAX_ATTRS-1)
        error_handler("too many attributes");
    unchecked_attr_push(attr, param);
}

char *word_string(Word *word) {
    /* main.c parses -n, but the original cmd_pict ignores it. Use the
     * converter's own ignore-group command. Dumps still use raw words. */
    char *s = raw_word_string(word);
    if (nopict_mode && s && !strcmp(s, "\\pict")) return "\\*";
    return s;
}

char *unrtf_append(char *dest, const char *src, size_t capacity) {
    if (strlen(dest)+strlen(src) >= capacity) error_handler("string too long");
    return strcat(dest, src);
}

FILE *unrtf_open(const char *path, const char *mode) {
    if (*mode == 'r') {
        FILE *input = fopen(path, "rb");
        /* On open failure main.c copies the name and ".rtf" into 200 bytes. */
        if (!input && strlen(path) > 195) error_handler("cannot open input file");
        return input;
    }
    /* The only other files the original converter opens are pictures.
     * Never overwrite an existing file in the working directory. */
    FILE *picture = fopen(path, "wbx");
    if (!picture) error_handler("cannot create picture");
    return picture;
}

int unrtf_close(FILE *stream) {
    /* convert.c ignores the result of each picture byte write. */
    int failed = ferror(stream);
    if (fclose(stream) || failed) error_handler("file I/O failed");
    return 0;
}

size_t unrtf_read(void *buf, size_t width, size_t n, FILE *input) {
    /* parse.c reads byte chunks into a private buffer before recursing.
     * Carry the escape state across buffer boundaries. */
    static int escaped, depth;
    size_t count = fread(buf, width, n, input);
    if (ferror(input)) error_handler("cannot read input file");
    const unsigned char *p = buf;
    for (size_t i = 0; i < count*width; ++i) {
        if (escaped) escaped = 0;
        else if (p[i] == '\\') escaped = 1;
        else if (p[i] == '{' && ++depth > 128) error_handler("too many nested groups");
        else if (p[i] == '}' && depth) --depth;
    }
    return count;
}

int unrtf_print(const char *fmt, ...) {
    if (!document) {
        /* Defer file creation until parsing succeeds. Preserve stderr for
         * the original progress messages and word statistics. */
        document = output ? fopen(output, "wbx") : stdout;
        if (!document) error_handler("cannot create output file");
    }
    if (!fmt) return 0;
    int count = 0;
    if (op && (fmt == op->document_begin || fmt == op->table_begin || fmt == op->table_end)) {
        /* Document prologues and table literals take no arguments.
         * ps.c mixes % and %% as literal comment markers in these strings. */
        for (; *fmt; ++fmt) {
            if (fmt[0] == '%' && fmt[1] == '%') ++fmt;
            if (fputc(*fmt, document) == EOF) error_handler("cannot write output");
            ++count;
        }
    } else {
        va_list args;
        va_start(args, fmt);
        count = vfprintf(document, fmt, args);
        va_end(args);
        if (count < 0) error_handler("cannot write output");
    }
    return count;
}

int main(int argc, char **argv) {
    /* Preserve GNU UnRTF's stdout mode. Also support the installed K64
     * program's -o option without changing any original source file. */
    int dst = 1;
    for (int i = 1; i < argc; ++i) {
        if (!strcmp(argv[i], "-o")) {
            if (output || ++i == argc || !*argv[i]) error_handler("expected one output path");
            output = argv[i];
        } else argv[dst++] = argv[i];
    }
    argv[dst] = NULL;
    int status = unrtf_main(dst, argv);
    if (document && output && fclose(document)) error_handler("cannot close output file");
    return status;
}
