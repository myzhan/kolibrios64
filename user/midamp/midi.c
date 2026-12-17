/* Standard MIDI Files with metrical or SMPTE timing, one melody channel. */
typedef unsigned char Byte;
typedef unsigned long Wide;
enum { TRACK_LIMIT = 64, TEMPO_LIMIT = 1024, SEGMENT_LIMIT = 8192, MAX_TICKS = 2160000 };
typedef struct { const Byte *data, *end; unsigned channels; } Track;
typedef struct { Track tracks[TRACK_LIMIT]; unsigned format, count, time_units, fixed_tick; } Song;
typedef struct { const Byte *at, *end; Wide tick; unsigned running, ended, failed; } Reader;
typedef struct { unsigned status, a, b, tempo; } Event;
typedef struct { Wide tick; unsigned value; } Tempo;
typedef struct { unsigned end; int note; } Segment;
typedef struct { Segment spans[SEGMENT_LIMIT]; unsigned count, length; } Plan;
static Tempo tempo_map[TEMPO_LIMIT];

static unsigned be(const Byte *data, unsigned n) {
    unsigned value = 0;
    while (n--) value = (value << 8) | *data++;
    return value;
}
static int vlq(Reader *r, unsigned *out) {
    unsigned value = 0;
    for (unsigned i = 0; i < 4 && r->at < r->end; ++i) {
        unsigned b = *r->at++;
        value = (value << 7) | (b & 127);
        if (b < 128) { *out = value; return 1; }
    }
    return 0;
}
static int next(Reader *r, Event *e) {
    if (r->ended || r->failed) return 0;
    unsigned dt;
    if (!vlq(r, &dt) || r->at == r->end) goto bad;
    r->tick += dt;
    unsigned status = *r->at;
    if (status & 128) ++r->at;
    else status = r->running;
    e->status = status;
    e->tempo = 0;
    if (status >= 0x80 && status < 0xf0) {
        unsigned cmd = status >> 4;
        unsigned count = cmd == 0xc || cmd == 0xd ? 1 : 2;
        if ((Wide)(r->end - r->at) < count || r->at[0] >= 128) goto bad;
        e->a = *r->at++;
        e->b = 0;
        if (count == 2) {
            e->b = *r->at++;
            if (e->b >= 128) goto bad;
        }
        r->running = status;
        return 1;
    }
    r->running = 0;
    if (status != 0xff && status != 0xf0 && status != 0xf7) goto bad;
    unsigned type = 0, size;
    if (status == 0xff) {
        if (r->at == r->end) goto bad;
        type = *r->at++;
    }
    if (!vlq(r, &size) || (Wide)(r->end - r->at) < size) goto bad;
    if (status == 0xff && type == 0x51) {
        if (size != 3 || !(e->tempo = be(r->at, 3))) goto bad;
    }
    if (status == 0xff && type == 0x2f) {
        if (size) goto bad;
        r->ended = 1;
    }
    r->at += size;
    return 1;
bad:
    r->failed = 1;
    return 0;
}
static Reader reader(const Track *track) {
    return (Reader){.at = track->data, .end = track->end};
}
static int set_timebase(Song *song, unsigned division) {
    if (!(division & 0x8000)) {
        song->time_units = division * 10000;
        song->fixed_tick = 0;
        return division != 0;
    }
    unsigned fps = 256 - (division >> 8);
    unsigned ticks_per_frame = division & 255;
    if (!ticks_per_frame) return 0;
    /* Accumulate fixed_tick per file tick, then divide by time_units for centiseconds. */
    switch (fps) {
    case 24: case 25: case 30:
        song->time_units = fps * ticks_per_frame;
        song->fixed_tick = 100;
        return 1;
    case 29:  /* 30 drop-frame timecode runs at 30000/1001 frames/sec. */
        song->time_units = 30000 * ticks_per_frame;
        song->fixed_tick = 100100;
        return 1;
    default:
        return 0;
    }
}
static int parse_song(Song *song, const Byte *data, unsigned len) {
    if (len < 14 || be(data, 4) != 0x4d546864) return 0;
    unsigned header = be(data + 4, 4);
    if (header < 6 || header > len - 8) return 0;
    song->format = be(data + 8, 2);
    song->count = be(data + 10, 2);
    if (song->format > 2 || !song->count || song->count > TRACK_LIMIT ||
        (!song->format && song->count != 1) || !set_timebase(song, be(data + 12, 2))) return 0;
    const Byte *p = data + header + 8, *end = data + len;
    unsigned found = 0;
    while (found < song->count && end - p >= 8) {
        unsigned kind = be(p, 4), chunk = be(p + 4, 4);
        p += 8;
        if ((Wide)(end - p) < chunk) return 0;
        if (kind == 0x4d54726b) {
            Track *track = &song->tracks[found++];
            *track = (Track){p, p + chunk, 0};
            Reader r = reader(track);
            Event e;
            while (next(&r, &e))
                if ((e.status >> 4) == 9 && e.b) track->channels |= 1u << (e.status & 15);
            if (r.failed || !r.ended) return 0;
        }
        p += chunk;
    }
    return found == song->count;
}
static unsigned read_tempos(const Track *track) {
    unsigned count = 1;
    tempo_map[0] = (Tempo){0, 500000};
    Reader r = reader(track);
    Event e;
    while (next(&r, &e)) {
        if (!e.tempo) continue;
        if (tempo_map[count-1].tick == r.tick) tempo_map[count-1].value = e.tempo;
        else {
            if (count == TEMPO_LIMIT) return 0;
            tempo_map[count++] = (Tempo){r.tick, e.tempo};
        }
    }
    return r.failed ? 0 : count;
}
static int advance_time(Wide *sum, Wide distance, unsigned tempo, Wide limit) {
    if (distance > (limit - *sum) / tempo) return 0;
    *sum += distance * tempo;
    return 1;
}
static int append_span(Plan *plan, unsigned tick, int note) {
    if (tick == plan->length) return 1;
    if (plan->count && plan->spans[plan->count - 1].note == note)
        plan->spans[plan->count - 1].end = tick;
    else {
        if (plan->count == SEGMENT_LIMIT) return 0;
        plan->spans[plan->count++] = (Segment){tick,note};
    }
    plan->length = tick;
    return 1;
}
static int latest_note(const unsigned *notes) {
    unsigned latest = 0;
    int note = -1;
    for (int i = 0; i < 128; ++i)
        if (notes[i] > latest) { latest = notes[i]; note = i; }
    return note;
}
static int plan_song(Plan *plan, const Song *song, unsigned track, unsigned channel) {
    if (!(song->tracks[track].channels & (1u << channel))) return 0;
    unsigned count;
    if (song->fixed_tick) {
        tempo_map[0] = (Tempo){0, song->fixed_tick};
        count = 1;
    } else {
        count = read_tempos(&song->tracks[song->format == 1 ? 0 : track]);
        if (!count) return 0;
    }
    plan->count = plan->length = 0;
    Wide sum = 0, previous = 0, units = song->time_units;
    Wide limit = units * MAX_TICKS;
    unsigned position = 0, serial = 0, sustain = 0, notes[128] = {0};
    Byte held[128] = {0};
    int note = -1;
    Reader r = reader(&song->tracks[track]);
    Event e;
    while (next(&r, &e)) {
        while (position + 1 < count && tempo_map[position + 1].tick <= r.tick) {
            Wide at = tempo_map[position + 1].tick;
            if (!advance_time(&sum, at - previous, tempo_map[position].value, limit)) return 0;
            previous = at;
            ++position;
        }
        if (!advance_time(&sum, r.tick - previous, tempo_map[position].value, limit)) return 0;
        previous = r.tick;
        if (!append_span(plan, sum / units, note)) return 0;
        if ((e.status & 15) != channel) continue;
        unsigned code = e.status >> 4;
        if (code == 9 && e.b) {
            held[e.a] = 1;
            notes[e.a] = ++serial;
            note = e.a;
        } else if (code == 8 || code == 9) {
            held[e.a] = 0;
            if (!sustain) {
                notes[e.a] = 0;
                if (note == (int)e.a) note = latest_note(notes);
            }
        } else if (code == 0xb && e.a == 64) {
            sustain = e.b >= 64;
            if (!sustain) {
                for (unsigned i = 0; i < 128; ++i) if (!held[i]) notes[i] = 0;
                note = latest_note(notes);
            }
        } else if (code == 0xb && (e.a == 120 || e.a == 123)) {
            for (unsigned i = 0; i < 128; ++i) held[i] = notes[i] = 0;
            note = -1;
        }
    }
    return !r.failed && r.ended && plan->length != 0;
}
