#ifndef K64_SYS_WINDOW_H
#define K64_SYS_WINDOW_H
#include <kolibri.h>
#include <sys/gui.h>

/* Original functions 0 and 71.1 accept a one-byte encoding tag before
 * the NUL-terminated caption. Native captions hold 63 UTF-8 bytes. */
enum KSYS_TITLE_ENCODING {
    KSYS_TITLE_CP866 = 1, KSYS_TITLE_UTF16LE = 2, KSYS_TITLE_UTF8 = 3
};

static inline unsigned k64_title_cp866(unsigned c)
{
    /* Non-contiguous ranges of the same code page used by the caption font. */
    static const unsigned short other[] = {
        0x2591,0x2592,0x2593,0x2502,0x2524,0x2561,0x2562,0x2556,
        0x2555,0x2563,0x2551,0x2557,0x255d,0x255c,0x255b,0x2510,
        0x2514,0x2534,0x252c,0x251c,0x2500,0x253c,0x255e,0x255f,
        0x255a,0x2554,0x2569,0x2566,0x2560,0x2550,0x256c,0x2567,
        0x2568,0x2564,0x2565,0x2559,0x2558,0x2552,0x2553,0x256b,
        0x256a,0x2518,0x250c,0x2588,0x2584,0x258c,0x2590,0x2580,
        0x0401,0x0451,0x0404,0x0454,0x0407,0x0457,0x040e,0x045e,
        0x00b0,0x2219,0x00b7,0x221a,0x2116,0x00a4,0x25a0,0x00a0
    };
    if (c < 0x80) return c;
    if (c < 0xb0) return 0x410 + c - 0x80;
    if (c >= 0xe0 && c < 0xf0) return 0x440 + c - 0xe0;
    return other[c < 0xe0 ? c - 0xb0 : c - 0xc0];
}

static inline unsigned k64_title_sequence(const unsigned char *p)
{
    if (*p < 0x80) return 1;
    if (*p < 0xc2 || *p > 0xf4 || (p[1] & 0xc0) != 0x80) return 0;
    if (*p < 0xe0) return 2;
    if ((*p == 0xe0 && p[1] < 0xa0) || (*p == 0xed && p[1] >= 0xa0) ||
        (p[2] & 0xc0) != 0x80) return 0;
    if (*p < 0xf0) return 3;
    if ((*p == 0xf0 && p[1] < 0x90) || (*p == 0xf4 && p[1] >= 0x90) ||
        (p[3] & 0xc0) != 0x80) return 0;
    return 4;
}

static inline const char *k64_title_text(char out[64], const char *title, unsigned encoding)
{
    if (!title) return NULL;
    const unsigned char *p = (const unsigned char *)title;
    unsigned n = 0;
    if (encoding > KSYS_TITLE_UTF8) encoding = 0;
    if (!encoding && *p >= 1 && *p <= 3) encoding = *p++;
    while (n < 63) {
        unsigned c;
        if (encoding == KSYS_TITLE_UTF16LE) {
            /* The tag can leave the first UTF-16 word unaligned. */
            c = p[0] | (p[1] << 8);
            p += 2;
            if (!c) break;
            if (c >= 0xd800 && c <= 0xdbff) {
                unsigned lo = p[0] | (p[1] << 8);
                if (lo >= 0xdc00 && lo <= 0xdfff) {
                    c = 0x10000 + ((c - 0xd800) << 10) + lo - 0xdc00;
                    p += 2;
                } else c = '?';
            } else if (c >= 0xdc00 && c <= 0xdfff) c = '?';
        } else if (!*p) break;
        else if (encoding == KSYS_TITLE_CP866) c = k64_title_cp866(*p++);
        else {
            unsigned len = k64_title_sequence(p);
            if (len) {
                if (n + len > 63) break;
                while (len--) out[n++] = *p++;
                continue;
            }
            if (!encoding) {
                /* Retain untagged native UTF-8. A legacy non-UTF-8 title
                 * uses the original implicit CP866 for the whole string. */
                encoding = KSYS_TITLE_CP866;
                p = (const unsigned char *)title;
                n = 0;
                continue;
            }
            ++p;
            c = '?';
        }
        unsigned len = c < 0x80 ? 1 : c < 0x800 ? 2 : c < 0x10000 ? 3 : 4;
        if (n + len > 63) break;
        for (unsigned i = len - 1; i; --i) {
            out[n+i] = 0x80 | (c & 63);
            c >>= 6;
        }
        out[n] = c | (len == 1 ? 0 : len == 2 ? 0xc0 : len == 3 ? 0xe0 : 0xf0);
        n += len;
    }
    out[n] = 0;
    return out;
}

/* Like 71.2, an explicit encoding selects the entire buffer, without a tag. */
static inline void _ksys_set_window_title_enc(const char *title, enum KSYS_TITLE_ENCODING encoding)
{
    char text[64];
    _ksys_set_window_title(k64_title_text(text, title, encoding));
}

static inline void k64_set_window_title(const char *title)
{
    _ksys_set_window_title_enc(title, 0);
}

static inline void k64_create_window(unsigned x, unsigned y, unsigned w, unsigned h,
                                     const char *title, ksys_color_t color, unsigned style)
{
    char text[64];
    _ksys_create_window(x, y, w, h, k64_title_text(text, title, 0), color, style);
}

#define _ksys_set_window_title k64_set_window_title
#define _ksys_create_window k64_create_window

/* Function 18 window services, implemented by SYSTEM_WINDOW_CONTROL.
 * Native GET_LAYER and MINIMIZE_ALL return their result in RDX. */
typedef struct { long status, value; } k64_window_result_t;
extern k64_window_result_t k64_window_query(long, long, long, long, long)
    __asm__("k64_call");

/* A slot can be reused after a thread exits. Address the specific lifetime
 * returned by function 9, including the tag of an attached worker window.
 * Zero is reserved by the native service for the caller's own window. */
static inline long k64_window_slot_tid(long slot)
{
    ksys_thread_t info;
    if (slot <= 0 || slot > 0x7fffffffL ||
        _ksys_thread_info(&info, (int)slot) < 0 || info.slot_state == KSYS_SLOT_STATE_FREE)
        return 0;
    return info.pid;
}

static inline void _ksys_unfocus_window(int slot)
{
    long tid = k64_window_slot_tid(slot);
    if (tid > 0) k64_call(13, 99, 9, tid, 0);
}

static inline void _ksys_focus_window(int slot)
{
    long tid = k64_window_slot_tid(slot);
    if (tid > 0) k64_call(13, 99, 4, tid, 0);
}

/* Original 18.10 minimizes the active window, even for background callers. */
static inline void _ksys_minimize_current_window(void)
{
    k64_call(13, 99, 11, 0, 0);
}

typedef enum KSYS_WIN_REMOTE_CONTROL {
    WIN_MINIMIZE_BY_SLOT = 0,
    WIN_MINIMIZE_BY_PID = 1,
    WIN_RESTORE_BY_SLOT = 2,
    WIN_RESTORE_BY_PID = 3
} ksys_win_remote_control_t;

/* Keep the full native PID/TID width used by ksys_thread_t.pid. Restoring
 * alone preserves keyboard focus. _ksys_focus_window restores and raises. */
static inline int _ksys_window_remote_control(ksys_win_remote_control_t type, long param)
{
    if ((unsigned)type > WIN_RESTORE_BY_PID) return -1;
    long id = (type & 1) ? param : k64_window_slot_tid(param);
    if (id <= 0) return -1;
    return k64_call(13, 99, (type & 2) ? 3 : 2, id, 0) ? -1 : 0;
}

static inline int _ksys_minimize_all_windows(void)
{
    k64_window_result_t r = k64_window_query(13, 99, 12, 0, 0);
    return r.status ? 0 : (int)r.value;
}

typedef enum KSYS_ZPOS {
    KSYS_ZPOS_DESKTOP = -2,
    KSYS_ZPOS_ALWAYS_BACK = -1,
    KSYS_ZPOS_NORMAL = 0,
    KSYS_ZPOS_ALWAYS_TOP = 1
} ksys_zpos_t;

/* Original 18.25 uses -1 for self. Failure returns zero for both calls. */
static inline ksys_zpos_t _ksys_get_window_zposition(long pid)
{
    if (pid != -1 && pid <= 0) return KSYS_ZPOS_NORMAL;
    k64_window_result_t r = k64_window_query(13, 99, 0, pid == -1 ? 0 : pid, 0);
    return r.status ? KSYS_ZPOS_NORMAL : (ksys_zpos_t)r.value;
}

static inline int _ksys_set_window_zposition(long pid, ksys_zpos_t position)
{
    if (pid != -1 && pid <= 0) return 0;
    return k64_call(13, 99, 1, pid == -1 ? 0 : pid, (long)position) == 0;
}
#endif
