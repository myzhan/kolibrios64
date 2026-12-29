// SPDX-License-Identifier: GPL-2.0-only
#include <stddef.h>
#include <stdint.h>

enum { MOUSE_BUTTON_COUNT = 32 };
enum { AXIS_X, AXIS_Y, WHEEL, HWHEEL, BUTTON_1,
       BUTTON_2 = BUTTON_1 + 1, BUTTON_3 = BUTTON_1 + 2,
       IN_RANGE = BUTTON_1 + MOUSE_BUTTON_COUNT, CONFIDENCE, PRESSURE, FIELD_COUNT };
enum { MOUSE, PEN, TOUCHSCREEN, CONSUMER, KEYBOARD };
/* Same order as the original usbhid multimedia.inc and hid-consumer.inc. */
static const uint16_t media_usages[] = {
    0xb5, 0xb6, 0xb7, 0xcd, 0xe2, 0xe9, 0xea, 0x183, 0x18a,
    0x192, 0x194, 0x221, 0x223, 0x224, 0x225, 0x226, 0x227, 0x22a
};
enum { MEDIA_KEYS = sizeof media_usages / sizeof *media_usages };
enum { DIGITIZER_IN_RANGE = 1, DIGITIZER_CONFIDENT = 2 };
enum { SAMPLE_PRESSURE = 1 << 16, SAMPLE_CONTACT = 1 << 17, SAMPLE_ACTIVE = 1 << 18,
       SAMPLE_TOUCH = 1 << 19, SAMPLE_PRESENT = 1 << 20 };
enum { HID_REPORTS = 256, MAX_PACKET_BITS = 8192, GLOBAL_DEPTH = 8, LOCAL_USAGES = 32 };
/* The first 256 slots are indexed by wire ID. Additional applications
 * sharing a report use a bounded overflow area in the same endpoint bank. */
enum { HID_LAYOUTS = HID_REPORTS + 32 };
enum { FIELD_SIGNED = 1, FIELD_RELATIVE = 2, FIELD_ARRAY = 4 };
enum { REPORT_INVALID = 1, REPORT_USABLE = 2, REPORT_ENABLED = 4,
       REPORT_HAS_RANGE = 8, REPORT_HAS_CONFIDENCE = 16, REPORT_HAS_PRESSURE = 32 };

struct hid_field {
    uint16_t bit;
    uint8_t width, flags;
    uint32_t minimum, maximum;
};
/* Contiguous variable usages or an array of logical selectors. */
enum { KEY_SPANS = 12, KEY_WORDS = 4 };
struct hid_key_span {
    uint16_t bit, count, minimum;
    uint8_t first, last, width, variable;
};
struct hid_digitizer_state {
    uint32_t x, y, span_x, span_y;
    uint32_t buttons, status, pressed;
    uint32_t pressure, sample;
};

struct hid_pointer_layout {
    uint16_t bits, sibling;
    uint16_t collection;
    uint8_t flags, kind;
    struct hid_field fields[FIELD_COUNT];
    uint32_t media_mask, media_down;
    struct hid_field media[MEDIA_KEYS];
    struct hid_key_span keys[KEY_SPANS];
    uint32_t key_count, held[KEY_WORDS];
    uint8_t output_bits, led_bit[3];
    /* All IDs in one pointer application share the first X report's state.
     * Entry zero links the remaining button sources on this interface. */
    uint16_t owner, next_source;
    uint32_t pointer_down;
    struct hid_digitizer_state digitizer;
};
struct hid_pointer_packet {
    int64_t x, y;
    uint32_t span_x, span_y, buttons;
    int32_t wheel;
    uint32_t button_fields;
    int32_t hwheel;
};

_Static_assert(sizeof(struct hid_digitizer_state) == 36, "assembly digitizer state");
_Static_assert(offsetof(struct hid_digitizer_state, sample) == 32, "assembly digitizer sample");
_Static_assert(sizeof(struct hid_pointer_layout) == 888, "assembly layout size");
_Static_assert(sizeof(struct hid_pointer_packet) == 40, "assembly packet size");
_Static_assert(offsetof(struct hid_pointer_packet, span_x) == 16, "assembly X span");
_Static_assert(offsetof(struct hid_pointer_packet, buttons) == 24, "assembly buttons");
_Static_assert(offsetof(struct hid_pointer_packet, wheel) == 28, "assembly wheel");
_Static_assert(offsetof(struct hid_pointer_packet, button_fields) == 32, "assembly button fields");
_Static_assert(offsetof(struct hid_pointer_packet, hwheel) == 36, "assembly horizontal wheel");

struct hid_global {
    uint32_t page, width, count, id;
    int32_t minimum, signed_max;
    uint32_t unsigned_max;
};
/* Preserve descriptor order across interleaved Usage and Usage Min/Max
 * items. Store ranges without expanding a vendor page on the IRQ stack. */
struct hid_range { uint32_t first, last; };
struct hid_local {
    struct hid_range ranges[LOCAL_USAGES];
    unsigned count, pending;
    uint32_t minimum;
};

static uint32_t usage_value(unsigned bytes, uint32_t value, uint32_t page) {
    return bytes == 4 ? value : (page << 16) | value;
}

static int append_range(struct hid_local *local, uint32_t first, uint32_t last) {
    if (last < first || (first >> 16) != (last >> 16)) return 0;
    if (local->count) {
        struct hid_range *prev = &local->ranges[local->count - 1];
        if ((first >> 16) == (prev->last >> 16) && prev->last + 1 == first) {
            prev->last = last;
            return 1;
        }
    }
    if (local->count == LOCAL_USAGES) return 0;
    local->ranges[local->count++] = (struct hid_range){first, last};
    return 1;
}

static uint32_t field_usage(const struct hid_local *local, unsigned index) {
    for (unsigned i = 0; i < local->count; ++i) {
        const struct hid_range *r = &local->ranges[i];
        if (index <= r->last - r->first) return r->first + index;
        index -= r->last - r->first + 1;
    }
    return 0;
}

static int usage_index(const struct hid_local *local, uint32_t usage) {
    unsigned index = 0;
    for (unsigned i = 0; i < local->count; ++i) {
        const struct hid_range *r = &local->ranges[i];
        if (usage >= r->first && usage <= r->last) return index + (usage - r->first);
        index += r->last - r->first + 1;
    }
    return -1;
}

static int application_kind(uint32_t usage) {
    switch (usage) {
    case 0x00010001: case 0x00010002: return MOUSE;
    case 0x000c0001: return CONSUMER;
    case 0x00010006: case 0x00010007: return KEYBOARD;
    case 0x000d0002: return PEN;
    case 0x000d0004: return TOUCHSCREEN;
    default: return -1;
    }
}

static int field_kind(uint32_t usage, unsigned relative, unsigned kind) {
    if (kind == CONSUMER)
        return relative && usage == 0x000c0238 ? HWHEEL : -1;
    if (kind != MOUSE) {
        if (relative) return -1;
        switch (usage) {
        case 0x00010030: return AXIS_X;
        case 0x00010031: return AXIS_Y;
        case 0x000d0032: return IN_RANGE;
        case 0x000d0047: return CONFIDENCE;
        case 0x000d0030: return PRESSURE;
        case 0x000d0042: return BUTTON_1;
        case 0x000d0033: return kind == TOUCHSCREEN ? BUTTON_1 : -1;
        case 0x000d0044: return kind == PEN ? BUTTON_2 : -1;
        case 0x000d005a: return kind == PEN ? BUTTON_3 : -1;
        default: return -1;
        }
    }
    if (!relative && usage >= 0x00090001 && usage < 0x00090001 + MOUSE_BUTTON_COUNT)
        return BUTTON_1 + (usage - 0x00090001);
    switch (usage) {
    case 0x00010030: return AXIS_X;
    case 0x00010031: return AXIS_Y;
    case 0x00010038: return relative ? WHEEL : -1;
    case 0x000c0238: return relative ? HWHEEL : -1; /* Consumer AC Pan */
    default: return -1;
    }
}

/* A variable control has its own bit offset. Array controls share a
 * selector list. Save each selector as raw bits, including signed minima. */
static int record_control(struct hid_field *f, const struct hid_global *g,
                          const struct hid_local *local, uint32_t usage,
                          unsigned start, unsigned variable) {
    int index = usage_index(local, usage);
    if (index < 0 || (variable && (unsigned)index >= g->count)) return 0;
    if (!variable) {
        int64_t value = (int64_t)g->minimum + index;
        unsigned sign = g->minimum < 0;
        int64_t max = sign ? (int64_t)g->signed_max : g->unsigned_max;
        if (value > max || value >= (INT64_C(1) << (g->width - sign)) ||
            (sign && value < -(INT64_C(1) << (g->width - 1)))) return 0;
        f->flags = FIELD_ARRAY;
        f->minimum = (uint32_t)value & (UINT32_MAX >> (32 - g->width));
        f->maximum = g->count;
    }
    f->width = g->width;
    f->bit = start + (variable ? index * g->width : 0);
    return 1;
}

static void record_media(struct hid_pointer_layout *layout, const struct hid_global *g,
                         const struct hid_local *local, unsigned start, unsigned variable) {
    for (unsigned k = 0; k < MEDIA_KEYS; ++k) {
        struct hid_field *f = &layout->media[k];
        if (!f->width && record_control(f, g, local, 0xc0000u | media_usages[k], start, variable))
            layout->media_mask |= 1u << k;
    }
}

static void record_keys(struct hid_pointer_layout *layout, const struct hid_global *g,
                        const struct hid_local *local, unsigned bit, unsigned variable) {
    if (layout->key_count > KEY_SPANS) return;
    if (!variable && (g->minimum < 0 || g->minimum > 65535)) return;
    unsigned offset = 0;
    for (unsigned i = 0; i < local->count; ++i) {
        const struct hid_range *r = &local->ranges[i];
        unsigned index = offset;
        offset += r->last - r->first + 1;
        if (variable && index >= g->count) break;
        if (r->first < 0x70000 || r->first > 0x700e7) continue;
        unsigned count = offset - index;
        if (count > 0x700e8 - r->first) count = 0x700e8 - r->first;
        if (variable && count > g->count - index) count = g->count - index;
        if (layout->key_count == KEY_SPANS || (!variable && g->minimum + index > 65535)) {
            layout->key_count = KEY_SPANS + 1;
            return;
        }
        struct hid_key_span *span = &layout->keys[layout->key_count++];
        span->bit = bit + (variable ? index * g->width : 0);
        span->count = variable ? count : g->count;
        span->minimum = variable ? 0 : g->minimum + index;
        span->first = (uint8_t)r->first;
        span->last = span->first + count - 1;
        span->width = g->width;
        span->variable = !!variable;
    }
}

/* Output and Input have independent bit offsets. Never overwrite
 * non-LED data in a vendor-specific output report. Positions are 1-based. */
static void record_output(struct hid_pointer_layout *layout, const struct hid_global *g,
                          const struct hid_local *local, unsigned flags, int keyboard) {
    unsigned start = layout->output_bits;
    if (!g->width || !g->count || start + g->width * g->count > 120) {
        layout->output_bits = 255;
        return;
    }
    layout->output_bits += g->width * g->count;
    if (flags & 1) return;
    if (!keyboard || (flags & 6) != 2 || g->width != 1) {
        layout->output_bits = 255;
        return;
    }
    for (unsigned i = 0; i < g->count; ++i) {
        unsigned led = field_usage(local, i) - 0x80001u;
        if (led > 4) {
            layout->output_bits = 255;
            return;
        }
        if (led < 3) layout->led_bit[led] = start + i + 1;
    }
}

static void record_input(struct hid_pointer_layout *layouts, unsigned *used, const struct hid_global *global,
                         const struct hid_local *local, unsigned flags, unsigned collection, unsigned type) {
    struct hid_pointer_layout *layout = &layouts[global->id];
    if (!global->width || !global->count || (layout->flags & REPORT_INVALID)) return;
    unsigned start = layout->bits, area = global->width * global->count;
    if (area > MAX_PACKET_BITS - start) {
        layout->flags |= REPORT_INVALID;
        return;
    }
    layout->bits += area;
    if (collection && type == KEYBOARD) {
        if (!(flags & 5)) {
            record_keys(layout, global, local, start, flags & 2);
            /* Some keyboards place Consumer Page fields directly in the
             * Keyboard application, alongside the modifier bitmap. */
            record_media(layout, global, local, start, flags & 2);
        }
        return;
    }
    if (!collection || (flags & 1)) return;
    if (type == CONSUMER) {
        record_media(layout, global, local, start, flags & 2);
        /* Receivers can put AC Pan alongside the multimedia controls.
         * Only a relative variable is motion. Never map volume to a wheel. */
        if ((flags & 6) != 6 || usage_index(local, 0x000c0238) < 0) return;
    }
    /* The wire bit cursor, keyboard and media belong to the ID. Only
     * pointer fields and held state are private to each application. */
    while (layout->collection && layout->collection != collection) {
        if (!layout->sibling) {
            if (*used == HID_LAYOUTS) {
                layouts[global->id].flags |= REPORT_INVALID;
                return;
            }
            layout->sibling = (*used)++;
        }
        layout = &layouts[layout->sibling];
    }
    if (layout->flags & REPORT_INVALID) return;
    if (!(flags & 2)) {
        if (type != MOUSE || (flags & 4)) return;
        for (unsigned i = 0; i < MOUSE_BUTTON_COUNT; ++i) {
            struct hid_field button = {0};
            if (!record_control(&button, global, local, 0x90001u + i, start, 0)) continue;
            if (layout->fields[BUTTON_1+i].width) {
                layout->flags |= REPORT_INVALID;
                return;
            }
            layout->fields[BUTTON_1+i] = button;
            layout->collection = collection;
            layout->kind = MOUSE;
        }
        return;
    }
    unsigned relative = (flags >> 2) & 1;
    unsigned width = global->width;
    unsigned is_signed = global->minimum < 0;
    int64_t low = is_signed ? -(INT64_C(1) << (width - 1)) : 0;
    int64_t high = (INT64_C(1) << (width - is_signed)) - 1;
    int64_t max = is_signed ? (int64_t)global->signed_max : (int64_t)global->unsigned_max;
    for (unsigned i = 0; i < global->count; ++i) {
        int kind = field_kind(field_usage(local, i), relative, type);
        if (kind < 0) continue;
        struct hid_field *field = &layout->fields[kind];
        unsigned invalid_range = global->minimum < low || max > high || max <= global->minimum;
        if (kind == PRESSURE && (field->width || invalid_range)) continue;
        if (field->width || (kind <= AXIS_Y && !relative && invalid_range)) {
            layout->flags |= REPORT_INVALID;
            return;
        }
        layout->collection = collection;
        layout->kind = type == CONSUMER ? MOUSE : type;
        field->bit = start + i * width;
        field->width = width;
        field->flags = (is_signed ? FIELD_SIGNED : 0) | (relative ? FIELD_RELATIVE : 0);
        field->minimum = global->minimum;
        field->maximum = max;
    }
}

/* An interface may contain multiple applications and multiple report IDs.
 * Enable each application with usable axes and, for digitizers, a tip switch. */
static int select_collections(struct hid_pointer_layout *layouts, unsigned first,
                             unsigned end, unsigned packet_bytes) {
    /* Validate the full wire length, including padding and fields of
     * unrelated collections, before selecting any source from this ID. */
    for (unsigned id = first; id < HID_REPORTS; ++id) {
        struct hid_pointer_layout *root = layouts + id;
        if (!(root->flags & REPORT_INVALID) && (root->bits + 7u) / 8 + !!id <= packet_bytes) continue;
        for (unsigned slot = id; ; slot = layouts[slot].sibling) {
            layouts[slot].flags |= REPORT_INVALID;
            if (!layouts[slot].sibling) break;
        }
    }
    for (unsigned id = first; id < end; ++id) {
        struct hid_pointer_layout *layout = layouts + id;
        if ((layout->flags & REPORT_INVALID) || !layout->collection) continue;
        layout->flags |= REPORT_USABLE;
    }
    unsigned enabled = 0;
    for (unsigned id = first; id < end; ++id) {
        const struct hid_pointer_layout *layout = layouts + id;
        if (!(layout->flags & REPORT_USABLE) || (layout->flags & REPORT_ENABLED) ||
            !layout->fields[AXIS_X].width) continue;
        unsigned have_y = 0, have_switch = layout->kind == MOUSE, flags = 0;
        for (unsigned peer = first; peer < end; ++peer) {
            const struct hid_pointer_layout *other = layouts + peer;
            if (!(other->flags & REPORT_USABLE) || other->collection != layout->collection) continue;
            /* Mouse X and Y each have their own absolute/relative bit.
             * field_kind already excludes relative digitizer coordinates. */
            have_y |= other->fields[AXIS_Y].width != 0;
            have_switch |= other->fields[BUTTON_1].width != 0;
            if (other->fields[IN_RANGE].width) flags |= REPORT_HAS_RANGE;
            if (other->fields[CONFIDENCE].width) flags |= REPORT_HAS_CONFIDENCE;
            if (other->fields[PRESSURE].width) flags |= REPORT_HAS_PRESSURE;
        }
        if (!have_y || !have_switch) continue;
        for (unsigned peer = first; peer < end; ++peer) {
            struct hid_pointer_layout *other = layouts + peer;
            if ((other->flags & REPORT_USABLE) && other->collection == layout->collection) {
                other->flags |= REPORT_ENABLED | flags;
                other->owner = id;
            }
        }
        enabled = 1;
    }
    /* A receiver can expose a second Mouse application for side buttons
     * or scrolling. Keep its held state separate even on a shared wire ID.
     * Bit 3 distinguishes a controls-only interface from a full pointer. */
    for (unsigned id = first; id < end; ++id) {
        struct hid_pointer_layout *layout = &layouts[id];
        if (layout->kind == MOUSE && (layout->flags & REPORT_USABLE) &&
            !(layout->flags & REPORT_ENABLED) && !layout->fields[AXIS_X].width &&
            !layout->fields[AXIS_Y].width) {
            layout->flags |= REPORT_ENABLED;
            layout->owner = id;
            if (!enabled) enabled = 1 | 8;
        }
        if (!(layout->flags & REPORT_ENABLED)) continue;
        /* Digitizers combine split coordinates and switches before publishing.
         * A mouse can hold the same button on several independent IDs. */
        if (!id || (layout->kind != MOUSE && layout->owner != id)) continue;
        layout->next_source = layouts[0].next_source;
        layouts[0].next_source = id;
    }
    return enabled;
}

/* The transport clears the scratch bank first. Return pointer, media and keyboard bits. */
int hid_pointer_parse(const uint8_t *data, unsigned length, struct hid_pointer_layout *layouts,
                      unsigned packet_bytes) {
    struct hid_global globals[GLOBAL_DEPTH + 1];
    struct hid_global *global = globals;
    global->page = global->width = global->count = global->id = 0;
    global->minimum = global->signed_max = 0;
    global->unsigned_max = 0;
    struct hid_local local;
    local.count = local.pending = 0;
    unsigned used = HID_REPORTS;
    unsigned depth = 0, application_depth = 0, numbered = 0;
    unsigned collection = 0, next_collection = 0, type = MOUSE;
    while (length) {
        unsigned tag = *data++;
        --length;
        if (tag == 0xfe) {
            if (length < 2 || data[0] > length - 2) return 0;
            unsigned skip = data[0] + 2;
            data += skip;
            length -= skip;
            continue;
        }
        unsigned size = tag & 3;
        if (size == 3) size = 4;
        if (size > length) return 0;
        uint32_t value = 0;
        for (unsigned i = 0; i < size; ++i) value |= (uint32_t)data[i] << (8 * i);
        data += size;
        length -= size;
        int32_t signed_value = size == 1 ? (int8_t)value : size == 2 ? (int16_t)value : (int32_t)value;
        switch (tag & 0xfc) {
        case 0x04: if (value > 0xffff) return 0; global->page = value; break;
        case 0x14: global->minimum = signed_value; break;
        case 0x24: global->signed_max = signed_value; global->unsigned_max = value; break;
        case 0x74: if (value > 32) return 0; global->width = value; break;
        case 0x84: if (!value || value >= HID_REPORTS) return 0; global->id = value; numbered = 1; break;
        case 0x94: if (value > MAX_PACKET_BITS) return 0; global->count = value; break;
        case 0xa4:
            if (global == globals + GLOBAL_DEPTH) return 0;
            global[1] = *global;
            ++global;
            break;
        case 0xb4:
            if (global == globals) return 0;
            --global;
            break;
        case 0x08: {
            uint32_t usage = usage_value(size, value, global->page);
            if (local.pending || !append_range(&local, usage, usage)) return 0;
            break;
        }
        case 0x18:
            if (local.pending) return 0;
            local.minimum = usage_value(size, value, global->page);
            local.pending = 1;
            break;
        case 0x28:
            if (!local.pending || !append_range(&local, local.minimum,
                                                usage_value(size, value, global->page))) return 0;
            local.pending = 0;
            break;
        case 0x80:
            record_input(layouts, &used, global, &local, value, collection, type);
            break;
        case 0x90:
            record_output(&layouts[global->id], global, &local, value, collection && type == KEYBOARD);
            break;
        case 0xa0: {
            ++depth;
            int kind = application_kind(field_usage(&local, 0));
            if (!application_depth && value == 1 && kind >= 0) {
                application_depth = depth;
                type = kind;
                collection = ++next_collection;
            }
            break;
        }
        case 0xc0:
            if (!depth) return 0;
            if (depth == application_depth) application_depth = collection = 0;
            --depth;
            break;
        }
        if (!(tag & 0x0c)) {
            if (local.pending) return 0;
            local.count = 0;
        }
    }
    if (local.pending || depth || global != globals || (numbered && (layouts[0].bits || layouts[0].flags))) return 0;
    if (numbered) layouts[0].output_bits = 0;
    int result = select_collections(layouts, numbered, used, packet_bytes);
    for (unsigned i = 0; i < HID_REPORTS; ++i) {
        struct hid_pointer_layout *layout = layouts + i;
        if ((layout->flags & REPORT_INVALID) || (layout->bits + 7u) / 8 + !!i > packet_bytes)
            layout->media_mask = layout->key_count = 0;
        if (layout->key_count > KEY_SPANS) layout->key_count = 0;
        if (layout->key_count) result |= 4;
        if (layout->media_mask) result |= 2;
    }
    return result;
}

/* Only prefer Report over a working Boot keyboard when the validated
 * layouts cover the basic typing keys and all modifiers. A small bitmap
 * for hotkeys next to an ordinary six-slot array is not an NKRO layout. */
int hid_keyboard_extended(const struct hid_pointer_layout *layouts) {
    uint32_t letters = 0;
    unsigned modifiers = 0, enter = 0, space = 0;
    for (unsigned id = 0; id < HID_REPORTS; ++id) {
        const struct hid_pointer_layout *layout = layouts + id;
        for (unsigned k = 0; k < layout->key_count; ++k) {
            const struct hid_key_span *span = &layout->keys[k];
            for (unsigned code = span->first; code <= span->last; ++code) {
                if (!span->variable && (uint64_t)span->minimum + code - span->first >=
                    (UINT64_C(1) << span->width)) continue;
                if (code >= 0xe0) modifiers |= 1u << (code - 0xe0);
                if (code == 40) enter = 1;
                if (code == 44) space = 1;
                if ((span->variable || span->count > 6) && code >= 4 && code <= 29)
                    letters |= 1u << (code - 4);
            }
        }
    }
    return modifiers == 255 && enter && space && letters == (1u << 26) - 1;
}

/* A keyboard may split its lock LEDs across output IDs. Return the
 * SET_REPORT length in bits 0..7, ID in 8..15, and next safe ID in
 * 16..23 (zero after the last one). Never send a vendor data report.
 * A numbered report carries its ID both in wValue and the data prefix. */
unsigned hid_keyboard_leds(const struct hid_pointer_layout *layouts, unsigned mask,
                           uint8_t *out, unsigned start) {
    unsigned result = 0;
    for (unsigned id = start; id < HID_REPORTS; ++id) {
        const struct hid_pointer_layout *layout = layouts + id;
        if (!layout->output_bits || layout->output_bits > 120 ||
            !(layout->led_bit[0] | layout->led_bit[1] | layout->led_bit[2])) continue;
        if (result) return result | (id << 16);
        unsigned length = (layout->output_bits + 7) / 8 + !!id;
        for (unsigned i = 0; i < length; ++i) out[i] = 0;
        if (id) *out++ = id;
        for (unsigned i = 0; i < 3; ++i) {
            if (layout->led_bit[i] && (mask & (1u << i))) {
                unsigned bit = layout->led_bit[i] - 1;
                out[bit / 8] |= 1u << (bit % 8);
            }
        }
        result = (id << 8) | length;
    }
    return result;
}

static int64_t read_field(const uint8_t *data, const struct hid_field *field) {
    unsigned offset = field->bit & 7, count = (field->width + offset + 7) / 8;
    data += field->bit / 8;
    uint64_t word = 0;
    for (unsigned i = 0; i < count; ++i) word |= (uint64_t)data[i] << (8 * i);
    uint64_t mask = (UINT64_C(1) << field->width) - 1;
    uint64_t value = (word >> offset) & mask;
    if ((field->flags & FIELD_SIGNED) && (value >> (field->width - 1)))
        return (int64_t)value - (INT64_C(1) << field->width);
    return (int64_t)value;
}

/* Usages 4..102 keep their original bit numbers. The top byte of the
 * bitmap stores the eight modifiers. Commit only after a complete packet. */
int hid_keyboard_decode(const uint8_t *data, unsigned length, struct hid_pointer_layout *layouts,
                        uint32_t *out) {
    struct hid_pointer_layout *layout = layouts;
    if (!layout->key_count) {
        if (!length || !*data) return 0;
        layout += *data++;
        --length;
    }
    if (!layout->key_count || length < (layout->bits + 7u) / 8) return 0;
    uint32_t down[KEY_WORDS] = {0};
    for (unsigned k = 0; k < layout->key_count; ++k) {
        const struct hid_key_span *span = &layout->keys[k];
        struct hid_field field = {span->bit, span->width, 0, 0, 0};
        for (unsigned i = 0; i < span->count; ++i, field.bit += field.width) {
            uint32_t value = read_field(data, &field);
            unsigned usage = span->first;
            if (span->variable) {
                if (!value) continue;
                usage += i;
            } else {
                unsigned index = value - span->minimum;
                if (index > (unsigned)(span->last - span->first)) continue;
                usage += index;
            }
            /* ErrorRollOver, POSTFail and ErrorUndefined invalidate the
             * whole report, including errors in a variable NKRO bitmap. */
            if (usage && usage < 4) return 0;
            if (usage >= 0xe0) usage -= 0xe0 - 120;
            else if (usage < 4 || usage > 102) continue;
            down[usage / 32] |= 1u << (usage % 32);
        }
    }
    for (unsigned i = 0; i < KEY_WORDS; ++i) out[i] = layout->held[i] = down[i];
    if (layout != layouts) {
        for (unsigned id = 1; id < HID_REPORTS; ++id)
            if (layouts[id].key_count)
                for (unsigned i = 0; i < KEY_WORDS; ++i) out[i] |= layouts[id].held[i];
    }
    return 1;
}

/* A halted endpoint may have lost a release packet. Preserve its map. */
void hid_release_reports(struct hid_pointer_layout *layouts) {
    for (unsigned id = 0; id < HID_LAYOUTS; ++id) {
        layouts[id].media_down = 0;
        layouts[id].pointer_down = 0;
        layouts[id].digitizer = (struct hid_digitizer_state){0};
        for (unsigned i = 0; i < KEY_WORDS; ++i) layouts[id].held[i] = 0;
    }
}

static int control_down(const uint8_t *data, const struct hid_field *control) {
    if (!(control->flags & FIELD_ARRAY)) return read_field(data, control) != 0;
    struct hid_field f = *control;
    for (unsigned i = 0; i < f.maximum; ++i, f.bit += f.width)
        if (read_field(data, &f) == f.minimum) return 1;
    return 0;
}

/* Unknown or truncated packets must leave previously held usages alone. */
int hid_consumer_decode(const uint8_t *data, unsigned length, struct hid_pointer_layout *layouts) {
    struct hid_pointer_layout *layout = layouts;
    if (!layout->media_mask) {
        if (!length || !*data) return -1;
        layout += *data++;
        --length;
    }
    if (!layout->media_mask || length < (layout->bits + 7u) / 8) return -1;
    uint32_t down = 0;
    for (unsigned k = 0; k < MEDIA_KEYS; ++k) {
        if (!(layout->media_mask & (1u << k))) continue;
        if (control_down(data, &layout->media[k])) down |= 1u << k;
    }
    layout->media_down = down;
    for (unsigned i = 0; i < HID_REPORTS; ++i) down |= layouts[i].media_down;
    return (int)down;
}

static uint32_t absolute_axis(int64_t value, const struct hid_field *field, uint32_t *span) {
    int64_t low = field->flags & FIELD_SIGNED ? (int64_t)(int32_t)field->minimum : field->minimum;
    int64_t high = field->flags & FIELD_SIGNED ? (int64_t)(int32_t)field->maximum : field->maximum;
    if (value < low) value = low;
    if (value > high) value = high;
    *span = high - low;
    return value - low;
}

static int64_t decode_axis(const uint8_t *data, const struct hid_field *field, uint32_t *span) {
    *span = 0;
    if (!field->width) return 0;
    int64_t value = read_field(data, field);
    return field->flags & FIELD_RELATIVE ? value : absolute_axis(value, field, span);
}

static void digitizer_packet(const uint8_t *data, const struct hid_pointer_layout *layout,
                             struct hid_digitizer_state *state, struct hid_pointer_packet *packet) {
    const struct hid_field *range = &layout->fields[IN_RANGE], *confidence = &layout->fields[CONFIDENCE];
    if (range->width) {
        state->status &= ~DIGITIZER_IN_RANGE;
        if (read_field(data, range)) state->status |= DIGITIZER_IN_RANGE;
    }
    if (confidence->width) {
        state->status &= ~DIGITIZER_CONFIDENT;
        if (read_field(data, confidence)) state->status |= DIGITIZER_CONFIDENT;
    }
    state->buttons = (state->buttons & ~packet->button_fields) | packet->buttons;
    unsigned reject = ((layout->flags & REPORT_HAS_RANGE) && !(state->status & DIGITIZER_IN_RANGE)) ||
                      ((layout->flags & REPORT_HAS_CONFIDENCE) && !(state->status & DIGITIZER_CONFIDENT));
    unsigned touch = layout->kind == TOUCHSCREEN;
    unsigned lift = touch && (packet->button_fields & 1) && !(packet->buttons & 1);

    if (reject || lift) {
        state->buttons = state->span_x = state->span_y = state->pressed = 0;
    } else {
        /* A tip transition may arrive separately from its coordinates. */
        if (packet->span_x) { state->x = packet->x; state->span_x = packet->span_x; }
        if (packet->span_y) { state->y = packet->y; state->span_y = packet->span_y; }
    }
    unsigned contact = state->buttons & 1;
    unsigned ready = state->span_x && state->span_y;
    unsigned active = !reject && ready && (!touch || contact);
    const struct hid_field *pressure = &layout->fields[PRESSURE];
    if (reject || ((packet->button_fields & 1) && !contact)) {
        state->pressure = 0;
    } else if (pressure->width) {
        uint32_t span;
        uint32_t value = absolute_axis(read_field(data, pressure), pressure, &span);
        state->pressure = ((uint64_t)value * UINT16_MAX + span / 2) / span;
    }
    state->sample = SAMPLE_PRESENT | (touch ? SAMPLE_TOUCH : 0) |
                    ((layout->flags & REPORT_HAS_PRESSURE) ? SAMPLE_PRESSURE : 0) |
                    (active ? SAMPLE_ACTIVE : 0) |
                    ((active && contact) ? SAMPLE_CONTACT | state->pressure : 0);
    if (reject || (touch && (!contact || !ready))) {
        packet->span_x = packet->span_y = packet->x = packet->y = 0;
    } else if (state->buttons && ready && !state->pressed) {
        packet->x = state->x;
        packet->y = state->y;
        packet->span_x = state->span_x;
        packet->span_y = state->span_y;
    }
    state->pressed = ready && state->buttons;
    packet->buttons = ready ? state->buttons : 0;
    packet->button_fields = 7;
}

static void decode_source(const uint8_t *data, struct hid_pointer_layout *layout,
                          struct hid_pointer_layout *owner, struct hid_pointer_packet *packet) {
    packet->x = decode_axis(data, &layout->fields[AXIS_X], &packet->span_x);
    packet->y = decode_axis(data, &layout->fields[AXIS_Y], &packet->span_y);
    packet->buttons = packet->button_fields = 0;
    for (unsigned i = 0; i < MOUSE_BUTTON_COUNT; ++i) {
        const struct hid_field *button = &layout->fields[BUTTON_1 + i];
        if (!button->width) continue;
        packet->button_fields |= 1u << i;
        if (control_down(data, button)) packet->buttons |= 1u << i;
    }
    if (layout->kind != MOUSE)
        digitizer_packet(data, layout, &owner->digitizer, packet);
    owner->pointer_down = (owner->pointer_down & ~packet->button_fields) | packet->buttons;
}

static int32_t limit_wheel(int64_t steps) {
    return steps > 127 ? 127 : steps < -127 ? -127 : steps;
}

int hid_pointer_decode(const uint8_t *data, unsigned length, struct hid_pointer_layout *layouts,
                       struct hid_pointer_packet *packet, struct hid_digitizer_state *digitizer) {
    struct hid_pointer_layout *layout = layouts;
    if (!layout->bits) {
        if (!length || !*data) return 0;
        layout += *data++;
        --length;
    }
    if (length < (layout->bits + 7u) / 8) return 0;
    unsigned found = 0, position_rank = 0, sample_rank = 0;
    unsigned shared = layout->sibling != 0;
    int64_t dx = 0, dy = 0, wheel = 0, hwheel = 0;
    struct hid_pointer_packet part;
    do {
        if (layout->flags & REPORT_ENABLED) {
            struct hid_pointer_layout *owner = layout->kind == MOUSE ? layout : layouts + layout->owner;
            decode_source(data, layout, owner, &part);
            if (!found) {
                packet->button_fields = 0;
                found = 1;
            }
            packet->button_fields |= part.button_fields;
            if (layout->fields[WHEEL].width) wheel -= read_field(data, &layout->fields[WHEEL]);
            if (layout->fields[HWHEEL].width) hwheel += read_field(data, &layout->fields[HWHEEL]);
            /* Prefer a touching pen/finger over hover. When several
             * absolute sources are active, keep one complete position. */
            unsigned rank = part.buttons ? 3 : 1;
            if (layout->kind != MOUSE) {
                unsigned sample = owner->digitizer.sample;
                rank = sample & SAMPLE_CONTACT ? 3 : sample & SAMPLE_ACTIVE ? 2 : 1;
                /* A shared tip-only packet can transfer focus between
                 * contacts that were both already down. Use the position
                 * belonging to that contact, even without fresh axes. */
                if (shared && (sample & SAMPLE_CONTACT)) {
                    part.x = owner->digitizer.x;
                    part.y = owner->digitizer.y;
                    part.span_x = owner->digitizer.span_x;
                    part.span_y = owner->digitizer.span_y;
                }
                if (rank > sample_rank) {
                    *digitizer = owner->digitizer;
                    sample_rank = rank;
                }
            }
            if (part.span_x || part.span_y) {
                if (rank > position_rank) {
                    position_rank = rank;
                    packet->x = part.x;
                    packet->y = part.y;
                    packet->span_x = part.span_x;
                    packet->span_y = part.span_y;
                }
            } else {
                dx += part.x;
                dy += part.y;
            }
        }
        if (!layout->sibling) break;
        layout = &layouts[layout->sibling];
    } while (1);
    if (!found) return 0;
    /* A stationary absolute field must not swallow movement from a
     * relative mouse sharing the report. Held absolute contacts win. */
    if (!position_rank || (position_rank < 3 && (dx || dy))) {
        packet->x = dx;
        packet->y = dy;
        packet->span_x = packet->span_y = 0;
    }
    packet->wheel = limit_wheel(wheel);
    packet->hwheel = limit_wheel(hwheel);
    /* Aggregate only after all siblings have committed their new state.
     * A button handed off in either direction must never stick or flicker. */
    packet->buttons = 0;
    if (packet->button_fields) {
        uint32_t held = layouts[0].pointer_down;
        for (unsigned id = layouts[0].next_source; id; id = layouts[id].next_source)
            held |= layouts[id].pointer_down;
        packet->buttons = held & packet->button_fields;
    }
    return sample_rank ? 1 : 2;
}
