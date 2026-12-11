extern long native_call(long, long, long, long, long);
extern long clock_ticks(void), resolve_start(const char *), resolve_poll(void);
extern unsigned key_event(void);
extern int click_event(void);
extern void irc_text(int, int, unsigned, const char *);
extern void irc_box(int, int, int, int, unsigned);
extern void present(int, int);
extern void *memset(void *, int, unsigned long);
extern void *memcpy(void *, const void *, unsigned long);

#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
#define NET(op, a, b) OS(13, op, a, b, 0)
enum { WIDTH = 760, HEIGHT = 414, TAB_LIMIT = 20, TAB_PAGE = 6, TAB_W = 125,
       HISTORY = 96, VISIBLE_ROWS = 20, LOG_Y = 49, LOG_COLUMNS = 70,
       NAME_LIMIT = 96, NAME_BYTES = 36, NAME_X = 592, NAME_ROWS = 20,
       LINE_CAPACITY = 510, TX_CAPACITY = 8192, IO_AGAIN = -12 };
enum { BACK = 0x182532, PANEL = 0x263b4c, ACTIVE = 0x365672,
       TEXT = 0xe9edf2, TITLE = 0xade8f4, MUTED = 0xacbccd, ALERT = 0xffa5a0 };
enum { OFFLINE, RESOLVING, CONNECTING, REGISTERING, ONLINE, QUITTING };
typedef struct { unsigned color; char text[4 * LOG_COLUMNS + 1]; } Row;
typedef struct {
    char name[64], topic[256], names[NAME_LIMIT][NAME_BYTES];
    Row history[HISTORY];
    unsigned first, count, scroll, channel, joined, names_count, names_scroll, receiving_names;
} Tab;

static Tab tabs[TAB_LIMIT];
static unsigned active, input_len, phase, port, dirty, exit_after_quit;
static long deadline;
static char nick[32], realname[64], server[254], input[401];
static char rx_line[LINE_CAPACITY + 2], tx[TX_CAPACITY];
static unsigned rx_len, rx_discard, tx_start, tx_end;

static unsigned copy(char *out, unsigned cap, const char *s) {
    unsigned n = 0;
    while (n + 1 < cap && s[n]) { out[n] = s[n]; ++n; }
    out[n] = 0;
    return n;
}
static unsigned char fold(unsigned char c) {
    if (c >= 'A' && c <= 'Z') return c + ('a' - 'A');
    if (c >= '[' && c <= '^') return c + ('{' - '[');
    return c;
}
static int equal(const char *a, const char *b) {
    while (*a && fold(*a) == fold(*b)) { ++a; ++b; }
    return fold(*a) == fold(*b);
}
static int is_channel(const char *s) {
    return *s == '#' || *s == '&' || *s == '+' || *s == '!';
}
static int token(const char *s, unsigned cap) {
    if (!*s || *s == ':') return 0;
    for (unsigned i = 0; s[i]; ++i)
        if (i >= cap || (unsigned char)s[i] <= 32 || s[i] == ',') return 0;
    return 1;
}
static int find_tab(const char *name, int create) {
    if (!token(name, sizeof(tabs[0].name) - 1)) return -1;
    int free_slot = -1;
    for (int i = 1; i < TAB_LIMIT; ++i) {
        if (!*tabs[i].name) {
            if (free_slot < 0) free_slot = i;
        } else if (equal(tabs[i].name, name)) return i;
    }
    if (!create || free_slot < 0) return -1;
    Tab *t = &tabs[free_slot];
    memset(t, 0, sizeof(*t));
    copy(t->name, sizeof(t->name), name);
    t->channel = is_channel(name);
    dirty = 1;
    return free_slot;
}
static const char *skip_prefix(const char *s) {
    while (*s == '@' || *s == '+' || *s == '%' || *s == '&' || *s == '~') ++s;
    return s;
}
static int lookup_name(const Tab *t, const char *name) {
    for (unsigned i = 0; i < t->names_count; ++i)
        if (equal(skip_prefix(t->names[i]), name)) return i;
    return -1;
}
static void add_name(Tab *t, const char *name) {
    if (!token(skip_prefix(name), NAME_BYTES - 5)) return;
    int found = lookup_name(t, skip_prefix(name));
    if (found >= 0) {
        if (name != skip_prefix(name)) copy(t->names[found], NAME_BYTES, name);
    } else if (t->names_count < NAME_LIMIT)
        copy(t->names[t->names_count++], NAME_BYTES, name);
}
static void remove_member(Tab *t, unsigned i) {
    if (i != --t->names_count) copy(t->names[i], NAME_BYTES, t->names[t->names_count]);
    if (t->names_scroll && t->names_scroll + NAME_ROWS > t->names_count) --t->names_scroll;
}
static void remove_name(Tab *t, const char *name) {
    int i = lookup_name(t, name);
    if (i >= 0) remove_member(t, i);
}
static void rename_member(Tab *t, unsigned member, const char *name) {
    char *old = t->names[member];
    unsigned prefix = skip_prefix(old) - old;
    copy(old + prefix, NAME_BYTES - prefix, name);
}
static void push_row(Tab *t, unsigned color, const char *text, unsigned bytes) {
    unsigned index = (t->first + t->count) % HISTORY;
    if (t->count == HISTORY) t->first = (t->first + 1) % HISTORY;
    else ++t->count;
    if (t->scroll && t->scroll + VISIBLE_ROWS < t->count) ++t->scroll;
    t->history[index].color = color;
    memcpy(t->history[index].text, text, bytes);
    t->history[index].text[bytes] = 0;
}
static void log_event(unsigned index, unsigned color, const char *a, const char *b,
                      const char *c, const char *d) {
    char text[512];
    const char *parts[] = {a,b,c,d};
    unsigned bytes = 0;
    for (unsigned i = 0; i < 4; ++i) {
        for (const unsigned char *p = (const unsigned char *)parts[i]; *p && bytes < sizeof(text); ++p)
            if (*p >= 32 && *p != 127) text[bytes++] = *p;
    }
    unsigned start = 0, columns = 0;
    for (unsigned i = 0; i < bytes; ++i) {
        if (((unsigned char)text[i] & 0xc0) != 0x80) {
            if (columns == LOG_COLUMNS || i - start >= 4 * LOG_COLUMNS - 4) {
                push_row(&tabs[index], color, text + start, i - start);
                start = i;
                columns = 0;
            }
            ++columns;
        } else if (i - start == 4 * LOG_COLUMNS) {
            push_row(&tabs[index], color, text + start, i - start);
            start = i;
            columns = 0;
        }
    }
    if (bytes > start) push_row(&tabs[index], color, text + start, bytes - start);
    dirty = 1;
}
static void info(const char *message) { log_event(active, MUTED, message, "", "", ""); }

#include "encoding.c"

static int send_parts(const char *a, const char *b, const char *c, const char *d) {
    const char *parts[] = {a,b,c,d};
    char wire[LINE_CAPACITY];
    unsigned n = 0;
    for (unsigned i = 0; i < 4; ++i) {
        const unsigned char *p = (const unsigned char *)parts[i];
        while (*p) {
            if (n == sizeof(wire)) return 0;
            wire[n++] = encode_wire(&p);
        }
    }
    if (!n || n + 2 > TX_CAPACITY - (tx_end - tx_start)) return 0;
    if (tx_end + n + 2 > TX_CAPACITY) {
        unsigned remaining = tx_end - tx_start;
        for (unsigned i = 0; i < remaining; ++i) tx[i] = tx[tx_start + i];
        tx_start = 0;
        tx_end = remaining;
    }
    memcpy(tx + tx_end, wire, n);
    tx_end += n;
    tx[tx_end++] = '\r';
    tx[tx_end++] = '\n';
    return 1;
}

#include "protocol.c"

static void disconnect(const char *why) {
    if (phase == RESOLVING) NET(24, 0, 0);
    else if (phase != OFFLINE) NET(48, 0, 0);
    phase = OFFLINE;
    tx_start = tx_end = rx_len = rx_discard = 0;
    for (unsigned i = 1; i < TAB_LIMIT; ++i) {
        Tab *t = &tabs[i];
        if (!*t->name) continue;
        t->joined = t->names_count = t->names_scroll = t->receiving_names = 0;
        if (*why) log_event(i, MUTED, why, "", "", "");
    }
    if (*why) log_event(0, MUTED, why, "", "", "");
    dirty = 1;
}
static void begin_tcp(unsigned ip) {
    if (NET(45, ip, port) < 0) {
        disconnect("Cannot connect to server.");
        return;
    }
    phase = CONNECTING;
    deadline = clock_ticks() + 1500;
}
static void connect_to(const char *address) {
    unsigned split = 0, service = 6667;
    while (address[split] && address[split] != ':' && address[split] != ' ') ++split;
    if (!split || split >= sizeof(server)) { info("Use /server host[:port]."); return; }
    if (address[split] == ':') {
        const char *p = address + split + 1;
        service = 0;
        while (*p >= '0' && *p <= '9' && service <= 65535)
            service = service * 10 + (*p++ - '0');
        if (*p || !service || service > 65535) { info("Invalid IRC port."); return; }
    } else if (address[split]) { info("Use /server host[:port]."); return; }
    if (phase != OFFLINE) disconnect("Previous connection closed.");
    memcpy(server, address, split);
    server[split] = 0;
    port = service;
    active = 0;
    log_event(0, TITLE, "Connecting to ", server, "...", "");
    long peer = resolve_start(server);
    phase = RESOLVING;
    if (peer < 0) disconnect("Could not resolve server.");
    else if (peer) { NET(24, 0, 0); begin_tcp(peer); }
    else deadline = clock_ticks() + 800;
}
static void pump(void) {
    if (phase == OFFLINE) return;
    if (phase == RESOLVING) {
        long peer = resolve_poll();
        if (peer < 0 || (!peer && clock_ticks() >= deadline)) disconnect("Could not resolve server.");
        else if (peer) { NET(24, 0, 0); begin_tcp(peer); }
        return;
    }
    if (phase == CONNECTING) {
        long ready = NET(51, 0, 0);
        if (ready < 0 || (!ready && clock_ticks() >= deadline)) disconnect("Could not connect to server.");
        else if (ready) {
            send_parts("NICK ", nick, "", "");
            send_parts("USER ", nick, " 0 * :", realname);
            phase = REGISTERING;
            deadline = clock_ticks() + 4500;
        }
        return;
    }
    if (phase == REGISTERING && clock_ticks() >= deadline) {
        disconnect("IRC registration timed out.");
        return;
    }
    if (tx_start != tx_end) {
        long sent = NET(46, tx + tx_start, tx_end - tx_start);
        if (sent > 0) tx_start += sent;
        else if (sent != IO_AGAIN) { disconnect("IRC write failed."); return; }
    }
    if (tx_start == tx_end) {
        tx_start = tx_end = 0;
        if (phase == QUITTING) { disconnect("Connection closed."); return; }
    }
    if (phase == QUITTING && clock_ticks() >= deadline) {
        disconnect("Connection closed.");
        return;
    }
    char incoming[1024];
    for (unsigned pass = 0; pass < 4 && tx_end - tx_start < TX_CAPACITY - 2048; ++pass) {
        long bytes = NET(47, incoming, sizeof(incoming));
        if (bytes == IO_AGAIN) break;
        if (bytes <= 0) {
            disconnect(bytes ? "IRC read failed." : "Server closed the connection.");
            break;
        }
        feed(incoming, bytes);
    }
}
static void say(int index, const char *target, const char *text, int action) {
    if (phase != ONLINE) { info("Wait until logged in."); return; }
    if (!*text) return;
    char prefix[96];
    unsigned n = copy(prefix, sizeof(prefix), "PRIVMSG ");
    n += copy(prefix + n, sizeof(prefix) - n, target);
    copy(prefix + n, sizeof(prefix) - n, action ? " :\001ACTION " : " :");
    if (!send_parts(prefix, text, action ? "\001" : "", "")) {
        info("Message too long or send queue full.");
        return;
    }
    log_event(index, action ? TITLE : TEXT, action ? "* " : "<", nick,
              action ? " " : "> ", text);
}
static void quit_session(const char *reason) {
    if (phase == ONLINE || phase == REGISTERING) {
        send_parts("QUIT :", *reason ? reason : "KolibriOS", "", "");
        phase = QUITTING;
        deadline = clock_ticks() + 350;
    } else if (phase != QUITTING) disconnect("Connection closed.");
}
static void help(void) {
    info("/server host[:port] /nick name /real name /join #room /part");
    info("/query nick /msg nick text /me action /ctcp nick request");
    info("/quit [reason] /close /help . Tab switches tabs.");
    info("/code cp866|cp1251|utf8 . Change the server code page.");
}
static void change_codepage(const char *name) {
    if (equal(name, "cp866")) wire_encoding = IRC_CP866;
    else if (equal(name, "cp1251")) wire_encoding = IRC_CP1251;
    else if (equal(name, "utf8") || equal(name, "utf-8")) wire_encoding = IRC_UTF8;
    else { info("Use /code cp866, cp1251 or utf8."); return; }
    static const char *const labels[] = {"UTF-8", "CP866", "CP1251"};
    log_event(active, MUTED, "Code page: ", labels[wire_encoding], "", "");
}
static void submit(void) {
    if (!input_len) return;
    Tab *t = &tabs[active];
    if (input[0] != '/') {
        if (!active || (t->channel && !t->joined)) info("Join a channel or open /query first.");
        else say(active, t->name, input, 0);
        return;
    }
    char command_line[sizeof(input)];
    copy(command_line, sizeof(command_line), input + 1);
    char *args = command_line;
    const char *command = next_word(&args);
    while (*args == ' ') ++args;
    if (equal(command, "server") || equal(command, "serv")) { connect_to(args); return; }
    if (equal(command, "help")) { help(); return; }
    if (equal(command, "code")) { change_codepage(args); return; }
    if (equal(command, "quit")) { quit_session(args); return; }
    if (equal(command, "close")) {
        if (active && !(t->channel && t->joined)) { t->name[0] = 0; active = 0; }
        else if (active) send_parts("PART ", t->name, "", "");
        return;
    }
    if (equal(command, "nick")) {
        if (!token(args, sizeof(nick) - 1)) info("Use /nick name.");
        else if (phase == REGISTERING || phase == ONLINE) {
            if (!send_parts("NICK ", args, "", "")) info("Send queue full.");
        } else copy(nick, sizeof(nick), args);
        return;
    }
    if (equal(command, "real")) {
        if (phase != OFFLINE) info("Set /real before connecting.");
        else if (*args) copy(realname, sizeof(realname), args);
        return;
    }
    if (phase != ONLINE) { info("Wait until logged in."); return; }
    if (equal(command, "query") || equal(command, "msg") || equal(command, "ctcp")) {
        char *target = next_word(&args);
        while (*args == ' ') ++args;
        int index = find_tab(target, 1);
        if (index < 0) info("Invalid target or no free tabs.");
        else if (equal(command, "query")) active = index;
        else if (equal(command, "ctcp")) {
            char body[sizeof(input)];
            unsigned n = copy(body, sizeof(body), "\001");
            n += copy(body + n, sizeof(body) - n, args);
            copy(body + n, sizeof(body) - n, "\001");
            if (*args) say(index, target, body, 0);
        } else say(index, target, args, 0);
        return;
    }
    if (equal(command, "me")) {
        if (active && (!t->channel || t->joined)) say(active, t->name, args, 1);
        else info("Join a channel or open /query first.");
        return;
    }
    if (equal(command, "part") && (!*args || !is_channel(args))) {
        if (t->joined) send_parts("PART ", t->name, *args ? " :" : "", args);
        else info("Choose a joined channel.");
        return;
    }
    /* Other IRC commands go directly to the server, as in the original client. */
    for (char *p = command_line; *p; ++p)
        if (*p >= 'a' && *p <= 'z') *p -= 'a' - 'A';
    if (!send_parts(command_line, *args ? " " : "", args, "")) info("Invalid command or send queue full.");
}

static void paint(void) {
    irc_box(0, 0, WIDTH, HEIGHT, BACK);
    unsigned page = active / TAB_PAGE * TAB_PAGE;
    for (unsigned i = page; i < page + TAB_PAGE && i < TAB_LIMIT; ++i) {
        if (!*tabs[i].name) continue;
        char label[15];
        copy(label, sizeof(label), tabs[i].name);
        int x = 4 + (i - page) * TAB_W;
        irc_box(x, 5, TAB_W - 3, 21, i == active ? ACTIVE : PANEL);
        irc_text(x + 4, 7, TEXT, label);
    }
    const Tab *t = &tabs[active];
    char title[93];
    copy(title, sizeof(title), *t->topic ? t->topic : t->name);
    irc_text(8, 29, TITLE, title);
    irc_box(NAME_X - 4, LOG_Y - 1, WIDTH - NAME_X + 4, NAME_ROWS * 16 + 2, PANEL);
    unsigned end = t->count > t->scroll ? t->count - t->scroll : 0;
    unsigned start = end > VISIBLE_ROWS ? end - VISIBLE_ROWS : 0;
    for (unsigned i = start; i < end; ++i) {
        const Row *row = &t->history[(t->first + i) % HISTORY];
        irc_text(8, LOG_Y + (i - start)*16, row->color, row->text);
    }
    for (unsigned i = t->names_scroll; i < t->names_count && i < t->names_scroll + NAME_ROWS; ++i)
        irc_text(NAME_X, LOG_Y + (i - t->names_scroll)*16, TEXT, t->names[i]);
    irc_box(4, 380, WIDTH - 8, 28, PANEL);
    irc_text(8, 386, TITLE, ">");
    irc_text(25, 386, TEXT, input + (input_len > 90 ? input_len - 90 : 0));
    present(WIDTH, HEIGHT);
    dirty = 0;
}
static void handle_key(unsigned event) {
    unsigned scan = event >> 8, ascii = event & 255;
    if (!scan || (scan & 128)) return;
    Tab *t = &tabs[active];
    switch (scan) {
    case 1:
        exit_after_quit = 1;
        quit_session("");
        break;
    case 0xf:
        do { active = (active + 1) % TAB_LIMIT; } while (!*tabs[active].name);
        break;
    case 0x149:
        if (t->scroll + VISIBLE_ROWS < t->count) ++t->scroll;
        break;
    case 0x151:
        if (t->scroll) --t->scroll;
        break;
    case 0x148:
        if (t->names_scroll) --t->names_scroll;
        break;
    case 0x150:
        if (t->names_scroll + NAME_ROWS < t->names_count) ++t->names_scroll;
        break;
    case 0x1c:
        submit();
        input[input_len = 0] = 0;
        break;
    case 0xe:
        if (input_len) input[--input_len] = 0;
        break;
    default:
        if (ascii >= 32 && ascii < 127 && input_len < sizeof(input) - 1) {
            input[input_len++] = ascii;
            input[input_len] = 0;
        }
        break;
    }
    dirty = 1;
}
static void handle_click(int point) {
    if (point < 0) return;
    unsigned x = point & 65535, y = (unsigned)point >> 16;
    if (y >= 5 && y < 26 && x >= 4 && x < 4 + TAB_PAGE * TAB_W) {
        unsigned index = active / TAB_PAGE * TAB_PAGE + (x - 4) / TAB_W;
        if (index < TAB_LIMIT && *tabs[index].name) { active = index; dirty = 1; }
    } else if (x >= NAME_X && y >= LOG_Y && y < LOG_Y + NAME_ROWS * 16) {
        Tab *t = &tabs[active];
        unsigned i = t->names_scroll + (y - LOG_Y) / 16;
        if (i < t->names_count) {
            int index = find_tab(skip_prefix(t->names[i]), 1);
            if (index >= 0) { active = index; dirty = 1; }
        }
    }
}
void irc_main(const char *argument) {
    copy(tabs[0].name, sizeof(tabs[0].name), "Server");
    copy(nick, sizeof(nick), "kolibri_user");
    copy(realname, sizeof(realname), "KolibriOS");
    info("IRC for KolibriOS");
    info("Use /server host[:port] to connect. /help lists local commands.");
    if (*argument) connect_to(argument);
    while (!(exit_after_quit && phase == OFFLINE)) {
        if (dirty) paint();
        long event = OS(15, 3, phase == OFFLINE ? -1 : 3, 0, 0);
        if (event & 1) handle_key(key_event());
        if (event & 2) handle_click(click_event());
        pump();
    }
}
