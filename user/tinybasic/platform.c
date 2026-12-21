/* Native console and FAT32 frontend for the stock TinyBasic IL interpreter. */
#include <stddef.h>

extern long native_call(long, long, long, long, long);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))

enum {
    SYS_EXIT = 0, SYS_OPEN = 4, SYS_READ = 5, SYS_CLOSE = 6, SYS_STAT = 8,
    SYS_PROCESS = 10, SYS_MUTATE = 11, SYS_CONSOLE = 14,
    PROC_SPAWN_CHECKED = 26, CONSOLE_READ = 0, CONSOLE_WRITE = 1,
    CONSOLE_INFO = 2, CONSOLE_ATTACHED = 1,
    STREAM_BEGIN = 6, STREAM_APPEND = 7, STREAM_COMMIT = 8, STREAM_ABORT = 9
};

static char argument[4096];
static char il_listing[65536];
static char script_buffer[512];
static unsigned script_offset, script_count;
static unsigned char transcript[512];
static unsigned transcript_count;
static int recording, record_failed;

static void console_byte(char ch) {
    OS(SYS_CONSOLE, CONSOLE_WRITE, &ch, 1, 0);
}

static void console_text(const char *text) {
    while (*text) console_byte(*text++);
}

static void flush_transcript(void) {
    if (transcript_count && !record_failed &&
        OS(SYS_MUTATE, STREAM_APPEND, transcript, transcript_count, 0)) {
        record_failed = 1;
        OS(SYS_MUTATE, STREAM_ABORT, 0, 0, 0);
        console_text("\nCould not write the transcript.\n");
    }
    transcript_count = 0;
}

static void close_transcript(void) {
    if (!recording) return;
    flush_transcript();
    if (!record_failed && OS(SYS_MUTATE, STREAM_COMMIT, 0, 0, 0)) {
        record_failed = 1;
        OS(SYS_MUTATE, STREAM_ABORT, 0, 0, 0);
        console_text("\nCould not save the transcript.\n");
    }
    recording = 0;
}

static _Noreturn void tiny_exit(int status) {
    close_transcript();
    OS(SYS_EXIT, record_failed && !status ? 1 : status, 0, 0, 0);
    __builtin_unreachable();
}

/* The included interpreter treats zero as end of the script. The native
   console sends LF, Backspace and Ctrl+D as individual bytes. */
static char script_byte(long handle) {
    if (script_offset == script_count) {
        long count = OS(SYS_READ, handle, script_buffer, sizeof(script_buffer), 0);
        if (count < 0) {
            console_text("\nCould not read the BASIC source.\n");
            tiny_exit(1);
        }
        if (!count) return 0;
        script_count = (unsigned)count;
        script_offset = 0;
    }
    return script_buffer[script_offset++];
}

static char console_input(void) {
    char ch;
    if (OS(SYS_CONSOLE, CONSOLE_READ, &ch, 1, 0) != 1 || ch == 4) tiny_exit(0);
    return ch;
}

static void transcript_byte(char ch) {
    if (!recording || record_failed) return;
    transcript[transcript_count++] = ch;
    if (transcript_count == sizeof(transcript)) flush_transcript();
}

static void bad_address(void) {
    console_text("\nTinyBasic memory address out of range.\n");
    tiny_exit(1);
}

static int hex_digit(unsigned char digit) {
    if (digit >= '0' && digit <= '9') return digit - '0';
    digit |= 0x20;
    if (digit >= 'a' && digit <= 'f') return digit - 'a' + 10;
    return -1;
}

static int write_il(const char *text, unsigned char *target, unsigned capacity) {
    unsigned count = 0;
    for (const char *line = text; *line;) {
        const char *end = line;
        while (*end && *end != '\n' && *end != '\r') ++end;
        if (end - line >= 5 && (line[4] == ' ' || line[4] == '\t') &&
            hex_digit(line[0]) >= 0 && hex_digit(line[1]) >= 0 &&
            hex_digit(line[2]) >= 0 && hex_digit(line[3]) >= 0) {
            const char *p = line + 5;
            while (p < end && (*p == ' ' || *p == '\t')) ++p;
            while (end - p >= 2) {
                int high = hex_digit(p[0]), low = hex_digit(p[1]);
                if (high < 0 || low < 0) break;
                if (count == capacity) return -1;
                target[count++] = (unsigned char)(high*16 + low);
                p += 2;
            }
        }
        line = *end ? end + 1 : end;
    }
    return count ? (int)count : -1;
}

#include "interpreter.c"

static int equal(const char *left, const char *right) {
    while (*left && *left == *right) { ++left; ++right; }
    return *left == *right;
}

static char *next_word(char **source) {
    char *p = *source;
    while (*p == ' ' || *p == '\t') ++p;
    if (!*p) return 0;
    int quoted = *p == '"';
    char *word = p + quoted;
    p = word;
    while (*p && (quoted ? *p != '"' : (*p != ' ' && *p != '\t'))) ++p;
    if (quoted && (*p != '"' || (p[1] && p[1] != ' ' && p[1] != '\t'))) {
        console_text("Unterminated or invalid quoted path.\n");
        tiny_exit(1);
    }
    if (*p) *p++ = 0;
    *source = p;
    return word;
}

static long load_listing(const char *path) {
    long handle = OS(SYS_OPEN, path, 0, 0, 0);
    if (handle < 0) return -1;
    unsigned used = 0;
    long count;
    do {
        count = OS(SYS_READ, handle, il_listing + used, sizeof(il_listing) - used, 0);
        if (count > 0) used += (unsigned)count;
    } while (count > 0 && used < sizeof(il_listing));
    OS(SYS_CLOSE, handle, 0, 0, 0);
    if (count < 0 || used == sizeof(il_listing)) return -1;
    il_listing[used] = 0;
    return used;
}

int tiny_main(const char *raw) {
    int attached = OS(SYS_CONSOLE, CONSOLE_INFO, 0, 0, 0) == CONSOLE_ATTACHED;
    const char prefix[] = "--exec /PROGRAMS/TINYBASIC.BIN ";
    unsigned used = 0;
    if (!attached) {
        for (; used < sizeof(prefix)-1; ++used) argument[used] = prefix[used];
    }
    while (*raw && used < sizeof(argument)-1) argument[used++] = *raw++;
    if (*raw) return 1;
    argument[used] = 0;
    if (!attached) return OS(SYS_PROCESS, PROC_SPAWN_CHECKED, "/PROGRAMS/TERM.BIN", argument, 0) < 0;

    char *source = argument, *word;
    const char *input = 0, *output = 0, *listing = 0;
    // Files passes a literal absolute path. Keep spaces when that entire
    // name exists, while still supporting positional input plus options.
    unsigned long info[8];
    if ((argument[0]=='/' || (argument[0]>='0' && argument[0]<='9' && argument[1]==':')) &&
        !OS(SYS_STAT, argument, info, 0, 0)) {
        input = argument;
        source += used;
    }
    while ((word = next_word(&source))) {
        const char **destination;
        if (equal(word,"-i")) destination = &input;
        else if (equal(word,"-o")) destination = &output;
        else if (equal(word,"-b")) destination = &listing;
        else if (*word != '-' && !input) { input = word; continue; }
        else goto usage;
        if (!(*destination = next_word(&source)) || !**destination) goto usage;
    }
    if (listing && load_listing(listing) <= 0) {
        console_text("Could not read the intermediate language listing.\n");
        return 1;
    }
    inFile = OS(SYS_OPEN, input ? input : "/TBASM.TXT", 0, 0, 0);
    if (input && inFile < 0) {
        console_text("Could not open the BASIC source.\n");
        return 1;
    }
    recording = !OS(SYS_MUTATE, STREAM_BEGIN, output ? output : "/TBOUT.TXT", 0, 0);
    if (output && !recording) {
        console_text("Could not open the transcript.\n");
        return 1;
    }
    StartTinyBasic(listing ? il_listing : 0);
    tiny_exit(0);
usage:
    console_text("Usage: tinybasic [-i source] [-o transcript] [-b IL listing]\n");
    return 1;
}
