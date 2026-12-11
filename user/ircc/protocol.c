/* IRC messages are framed on the byte stream before any command is parsed. */
typedef struct {
    char *source, *command, *params[15];
    unsigned count;
} Message;

static char *next_word(char **tail) {
    while (**tail == ' ') ++*tail;
    char *start = *tail;
    while (**tail && **tail != ' ') ++*tail;
    if (**tail) *(*tail)++ = 0;
    return start;
}
static Message parse_message(char *line) {
    Message m = {0};
    if (*line == '@') next_word(&line);          /* tags precede an optional prefix */
    if (*line == ':') { ++line; m.source = next_word(&line); }
    m.command = next_word(&line);
    while (*line && m.count < 15) {
        while (*line == ' ') ++line;
        if (!*line) break;
        if (*line == ':') {
            m.params[m.count++] = line + 1;
            break;
        }
        m.params[m.count++] = next_word(&line);
    }
    return m;
}
static const char *param(const Message *m, unsigned n) {
    return n < m->count ? m->params[n] : "";
}
static char *exclusive_name(char *source) {
    for (char *p = source; *p; ++p)
        if (*p == '!' || *p == '@') { *p = 0; break; }
    return source;
}
static void set_names(Tab *t, char *names) {
    if (!t->receiving_names) {
        t->names_count = 0;
        t->names_scroll = 0;
        t->receiving_names = 1;
    }
    while (*names) {
        char *name = next_word(&names);
        if (*name) add_name(t, name);
    }
    dirty = 1;
}
static void send_ctcp_reply(const char *sender, const char *payload) {
    char prefix[76];
    if (!token(sender, 63)) return;
    unsigned n = copy(prefix, sizeof(prefix), "NOTICE ");
    n += copy(prefix + n, sizeof(prefix) - n, sender);
    copy(prefix + n, sizeof(prefix) - n, " :\001");
    send_parts(prefix, payload, "\001", "");
}
static void receive_ctcp(int index, const char *sender, char *request, int reply) {
    char *end = request;
    while (*end && *end != '\001') ++end;
    if (*end != '\001' || end[1]) return;
    *end = 0;
    char *arg = request;
    while (*arg && *arg != ' ') ++arg;
    char delimiter = *arg;
    *arg = 0;
    if (equal(request, "ACTION") && delimiter) {
        log_event(index, TITLE, "* ", sender, " ", arg + 1);
        return;
    }
    int ping = equal(request, "PING"), version = equal(request, "VERSION");
    int time = equal(request, "TIME");
    *arg = delimiter;
    log_event(index, MUTED, "CTCP from ", sender, ": ", request);
    if (!reply) return;
    if (ping) send_ctcp_reply(sender, request);
    else if (version) send_ctcp_reply(sender, "VERSION IRCC for KolibriOS64");
    else if (time) {
        long packed = OS(13, 3, 0, 0, 0);
        if (packed < 0) return;
        char clock[] = "TIME 00:00:00";
        for (unsigned i = 0; i < 3; ++i) {
            unsigned value = (packed >> (16 - i * 8)) & 255;
            clock[5 + i * 3] += value / 10;
            clock[6 + i * 3] += value % 10;
        }
        send_ctcp_reply(sender, clock);
    }
}
static void receive_message(char *line) {
    Message m = parse_message(line);
    if (!*m.command) return;
    if (equal(m.command, "PING")) {
        if (m.count) send_parts("PONG :", param(&m, 0), "", "");
        return;
    }
    if (equal(m.command, "001")) {
        phase = ONLINE;
        if (*param(&m, 0)) copy(nick, sizeof(nick), param(&m, 0));
        log_event(0, TITLE, "", param(&m, 1), "", "");
        return;
    }
    if (equal(m.command, "433") || equal(m.command, "432")) {
        log_event(0, ALERT, "", param(&m, 2), " Try /nick <new-name>.", "");
        return;
    }
    const char *sender = m.source ? exclusive_name(m.source) : "";
    const char *target = param(&m, 0);
    const char *body = param(&m, 1);
    int own = equal(sender, nick);
    if (equal(m.command, "PRIVMSG") || equal(m.command, "NOTICE")) {
        if (!m.count || !*target) return;
        int notice = equal(m.command, "NOTICE");
        const char *route = is_channel(target) || own ? target : sender;
        int index = find_tab(route, !notice && *route && (is_channel(route) || *sender));
        if (index < 0) index = 0;
        if ((unsigned char)*body == 1) {
            receive_ctcp(index, sender, m.params[1] + 1, !notice && !own && equal(target, nick));
        } else if (notice) {
            log_event(index, MUTED, "-", sender, "- ", body);
        } else {
            log_event(index, TEXT, "<", sender, "> ", body);
        }
        return;
    }
    if (equal(m.command, "JOIN") && *sender && is_channel(target)) {
        int index = find_tab(target, own);
        if (index < 0) return;
        Tab *t = &tabs[index];
        if (own) {
            t->joined = 1;
            t->topic[0] = 0;
            t->names_count = t->names_scroll = t->receiving_names = 0;
            active = index;
        }
        add_name(t, sender);
        log_event(index, MUTED, "* ", sender, " joined ", target);
        return;
    }
    if (equal(m.command, "PART") || equal(m.command, "KICK")) {
        int kick = equal(m.command, "KICK");
        int index = find_tab(target, 0);
        if (index < 0) return;
        Tab *t = &tabs[index];
        const char *leaving = kick ? body : sender;
        if (equal(leaving, nick)) {
            t->joined = 0;
            t->names_count = t->names_scroll = t->receiving_names = 0;
        } else remove_name(t, leaving);
        log_event(index, MUTED, "* ", leaving, kick ? " was kicked from " : " left ", target);
        return;
    }
    if (equal(m.command, "NICK") || equal(m.command, "QUIT")) {
        int rename = equal(m.command, "NICK");
        for (int i = 1; i < TAB_LIMIT; ++i) {
            Tab *t = &tabs[i];
            if (!*t->name) continue;
            int member = lookup_name(t, sender);
            int query = !t->channel && equal(t->name, sender);
            if (member < 0 && !query) continue;
            if (member >= 0) {
                if (rename) rename_member(t, member, target);
                else remove_member(t, member);
            }
            if (query && rename && find_tab(target, 0) < 0)
                copy(t->name, sizeof(t->name), target);
            log_event(i, MUTED, "* ", sender, rename ? " is now " : " quit: ", target);
        }
        if (own && rename && *target) copy(nick, sizeof(nick), target);
        return;
    }
    if (equal(m.command, "353") && m.count == 4) {
        int index = find_tab(param(&m, 2), 0);
        if (index >= 0) set_names(&tabs[index], m.params[3]);
        return;
    }
    if (equal(m.command, "366") && m.count >= 2) {
        int index = find_tab(body, 0);
        if (index >= 0) tabs[index].receiving_names = 0;
        return;
    }
    int numeric_topic = equal(m.command, "332");
    if (numeric_topic || equal(m.command, "TOPIC")) {
        int index = find_tab(numeric_topic ? body : target, 0);
        if (index >= 0) {
            const char *topic = param(&m, numeric_topic ? 2 : 1);
            copy(tabs[index].topic, sizeof(tabs[index].topic), topic);
            log_event(index, MUTED, "Topic: ", topic, "", "");
        }
        return;
    }
    if (equal(m.command, "ERROR")) {
        log_event(0, ALERT, "Server error: ", target, "", "");
        return;
    }
    if (m.count > 1) {
        unsigned idx = m.count - 1;
        log_event(0, MUTED, m.command, " ", m.params[idx], "");
    } else log_event(0, MUTED, m.command, " ", target, "");
}

static void feed(const char *bytes, unsigned count) {
    for (unsigned i = 0; i < count; ++i) {
        unsigned char byte = bytes[i];
        if (byte == '\n') {
            if (!rx_discard) {
                if (rx_len && rx_line[rx_len - 1] == '\r') --rx_len;
                if (rx_len <= LINE_CAPACITY) {
                    rx_line[rx_len] = 0;
                    if (wire_encoding == IRC_UTF8) receive_message(rx_line);
                    else {
                        char decoded[3 * LINE_CAPACITY + 1];
                        decode_wire(decoded, (const unsigned char *)rx_line, rx_len);
                        receive_message(decoded);
                    }
                }
            }
            rx_len = 0;
            rx_discard = 0;
        } else if (!byte || rx_len == LINE_CAPACITY + 1) {
            rx_discard = 1;
        } else if (!rx_discard) rx_line[rx_len++] = byte;
    }
}
