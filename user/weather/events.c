// KolibriOS64 adapter for Weather 1.6e, GPLv2.
// generate.py inserts the original BUTTONS enum before this file and
// the event loop from upstream/weather.c after it, in one C translation unit.
enum { KSYS_EVENT_NONE = 0, KSYS_EVENT_REDRAW = 1, KSYS_EVENT_BUTTON = 3 };
enum { KEY = 1, POINTER = 2, CLOSE = 16, REDRAW = 2048 };
enum { HTTP_IDLE = 0, HTTP_COMPLETE = 5, HTTP_FAILED = 6 };
extern unsigned phase, status_code;
extern char url[sizeof weather_url];
extern void weather_release(void), weather_proxy(void), weather_colors(void);
extern int weather_parse_url(void);
extern void weather_begin(void), weather_advance(void);
extern long weather_wait(unsigned long timeout);
extern unsigned key_event(void), click_event(void);
extern unsigned long clock_ticks(void);
extern void present(int width, int height);

static unsigned long wake_at;
static int dirty, button;

// The shared HTTP reader supplies decoded body spans, including for chunked
// transfers. Keep the 16-byte JSON guard outside the response capacity.
long weather_write(const char *data, size_t count) {
    if (wire_size > WIRE_LIMIT || count > WIRE_LIMIT - wire_size) return -10;
    memcpy(wire + wire_size, data, count);
    wire_size += count;
    return 0;
}

// A successful response can start a second request (city -> report -> icon).
// DNS and TCP errors can also complete synchronously inside weather_begin.
static void request_next(int pending) {
    while (pending) {
        append(url, weather_url);
        status_code = 0;
        phase = HTTP_FAILED;
        if (weather_parse_url()) weather_begin();
        if (phase < HTTP_COMPLETE) return;
        pending = received(phase == HTTP_COMPLETE, status_code);
    }
    phase = HTTP_IDLE;
    if (interval_ticks) wake_at = clock_ticks() + interval_ticks;
}

static void update(void) {
    weather_release();
    weather_proxy();
    weather_colors();
    request_next(refresh_weather());
    dirty = 1;
}

static void redraw_gui(void) {
    paint_weather();
    present(frame_w, H);
    dirty = 0;
}

// A timer tick while downloading only advances the transport. Only an
// expired idle deadline is an upstream KSYS_EVENT_NONE. Redraws and input
// must neither postpone the deadline nor restart the HTTP conversation.
static int weather_event(unsigned interval) {
    while (!dirty) {
        unsigned long timeout = 1;
        if (phase == HTTP_IDLE) {
            timeout = ~0UL;
            if (interval) {
                unsigned long now = clock_ticks();
                if (now >= wake_at) return KSYS_EVENT_NONE;
                timeout = wake_at - now;
            }
        }
        long events = weather_wait(timeout);
        if (events < 0 || (events & CLOSE)) {
            button = BTN_QUIT;
            return KSYS_EVENT_BUTTON;
        }
        if (events & KEY) {
            unsigned key = key_event();
            if ((key & 255) == 27) {
                button = BTN_QUIT;
                return KSYS_EVENT_BUTTON;
            }
            if ((key & 255) == 13 || ((key >> 8) & 255) == 0x3f) {
                button = BTN_UPDATE; // Enter or F5
                return KSYS_EVENT_BUTTON;
            }
        } else if (events & POINTER) {
            unsigned p = click_event(); // releases and motion yield ~0U
            if ((p & 65535) - refresh_left < REFRESH_WIDTH &&
                (p >> 16) - REFRESH_TOP < REFRESH_HEIGHT) {
                button = BTN_UPDATE;
                return KSYS_EVENT_BUTTON;
            }
        }
        if (phase != HTTP_IDLE) {
            weather_advance();
            if (phase >= HTTP_COMPLETE) {
                request_next(received(phase == HTTP_COMPLETE, status_code));
                return KSYS_EVENT_REDRAW;
            }
        }
        if (events & REDRAW) return KSYS_EVENT_REDRAW;
    }
    return KSYS_EVENT_REDRAW;
}
