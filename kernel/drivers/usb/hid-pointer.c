// SPDX-License-Identifier: GPL-2.0-only
#include <stddef.h>
#include <stdint.h>

enum { MOUSE_BUTTON_COUNT = 32 };
enum { AXIS_X, AXIS_Y, WHEEL, HWHEEL, BUTTON_1,
       BUTTON_2 = BUTTON_1 + 1, BUTTON_3 = BUTTON_1 + 2,
       IN_RANGE = BUTTON_1 + MOUSE_BUTTON_COUNT, CONFIDENCE, FIELD_COUNT };
enum { MOUSE, PEN, TOUCHSCREEN };
enum { DIGITIZER_IN_RANGE = 1, DIGITIZER_CONFIDENT = 2 };
enum { HID_REPORTS = 256, MAX_PACKET_BITS = 8192, GLOBAL_DEPTH = 8, LOCAL_USAGES = 32 };
enum { FIELD_SIGNED = 1, FIELD_RELATIVE = 2 };
enum { REPORT_INVALID = 1, REPORT_USABLE = 2, REPORT_ENABLED = 4,
       REPORT_HAS_RANGE = 8, REPORT_HAS_CONFIDENCE = 16 };

struct hid_field {
    uint16_t bit;
    uint8_t width, flags;
    uint32_t minimum, maximum;
};
struct hid_pointer_layout {
    uint32_t bits;
    uint16_t collection;
    uint8_t flags, kind;
    struct hid_field fields[FIELD_COUNT];
};
struct hid_pointer_packet {
    int64_t x, y;
    uint32_t span_x, span_y, buttons;
    int32_t wheel;
    uint32_t button_fields;
    int32_t hwheel;
};

struct hid_digitizer_state {
    uint32_t x, y, span_x, span_y;
    uint32_t buttons, status, pressed;
};

_Static_assert(sizeof(struct hid_digitizer_state) == 28, "assembly digitizer state");
_Static_assert(sizeof(struct hid_pointer_layout) == 464, "assembly layout size");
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
struct hid_local {
    uint32_t usages[LOCAL_USAGES], min, max;
    unsigned count, has_min, has_max;
};

static uint32_t usage_value(unsigned bytes, uint32_t value, uint32_t page) {
    return bytes == 4 ? value : (page << 16) | value;
}

static uint32_t field_usage(const struct hid_local *local, unsigned index) {
    if (index < local->count) return local->usages[index];
    if (local->has_min && local->has_max && local->max >= local->min &&
        (local->max >> 16) == (local->min >> 16)) {
        index -= local->count;
        return index <= local->max - local->min ? local->min + index : 0;
    }
    return 0;
}

static int application_kind(uint32_t usage) {
    switch (usage) {
    case 0x00010001: case 0x00010002: return MOUSE;
    case 0x000d0002: return PEN;
    case 0x000d0004: return TOUCHSCREEN;
    default: return -1;
    }
}

static int field_kind(uint32_t usage, unsigned relative, unsigned kind) {
    if (kind != MOUSE) {
        if (relative) return -1;
        switch (usage) {
        case 0x00010030: return AXIS_X;
        case 0x00010031: return AXIS_Y;
        case 0x000d0032: return IN_RANGE;
        case 0x000d0047: return CONFIDENCE;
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

static void record_input(struct hid_pointer_layout *layout, const struct hid_global *global,
                         const struct hid_local *local, unsigned flags, unsigned collection, unsigned type) {
    if (!global->width || !global->count || (layout->flags & REPORT_INVALID)) return;
    unsigned start = layout->bits, area = global->width * global->count;
    if (area > MAX_PACKET_BITS - start) {
        layout->flags |= REPORT_INVALID;
        return;
    }
    layout->bits += area;
    if (!collection || (flags & 3) != 2) return; /* Data, Variable only. */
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
        if ((layout->collection && layout->collection != collection) ||
            field->width || (kind <= AXIS_Y && !relative &&
                             (global->minimum < low || max > high || max <= global->minimum))) {
            layout->flags |= REPORT_INVALID;
            return;
        }
        layout->collection = collection;
        layout->kind = type;
        field->bit = start + i * width;
        field->width = width;
        field->flags = (is_signed ? FIELD_SIGNED : 0) | (relative ? FIELD_RELATIVE : 0);
        field->minimum = global->minimum;
        field->maximum = max;
    }
}

/* An interface may contain multiple applications and multiple report IDs.
 * Select one application with usable axes, and a tip switch for a digitizer. */
static int select_collection(struct hid_pointer_layout *layouts, unsigned first,
                             unsigned end, unsigned packet_bytes) {
    for (unsigned id = first; id < end; ++id) {
        struct hid_pointer_layout *layout = layouts + id;
        const struct hid_field *x = &layout->fields[AXIS_X], *y = &layout->fields[AXIS_Y];
        if ((layout->flags & REPORT_INVALID) || !layout->collection ||
            (layout->bits + 7) / 8 + !!id > packet_bytes ||
            (x->width && y->width && ((x->flags ^ y->flags) & FIELD_RELATIVE))) continue;
        layout->flags |= REPORT_USABLE;
    }
    unsigned collection = 0, policy = 0;
    for (unsigned id = first; id < end; ++id) {
        const struct hid_pointer_layout *layout = layouts + id;
        if (!(layout->flags & REPORT_USABLE) || !layout->fields[AXIS_X].width) continue;
        unsigned have_y = 0, have_switch = layout->kind == MOUSE, flags = 0;
        for (unsigned peer = first; peer < end; ++peer) {
            const struct hid_pointer_layout *other = layouts + peer;
            if (!(other->flags & REPORT_USABLE) || other->collection != layout->collection) continue;
            have_y |= other->fields[AXIS_Y].width &&
                      !((layout->fields[AXIS_X].flags ^ other->fields[AXIS_Y].flags) & FIELD_RELATIVE);
            have_switch |= other->fields[BUTTON_1].width != 0;
            if (other->fields[IN_RANGE].width) flags |= REPORT_HAS_RANGE;
            if (other->fields[CONFIDENCE].width) flags |= REPORT_HAS_CONFIDENCE;
        }
        if (have_y && have_switch) {
            collection = layout->collection;
            policy = flags;
            break;
        }
    }
    if (!collection) return 0;
    for (unsigned id = first; id < end; ++id)
        if ((layouts[id].flags & REPORT_USABLE) && layouts[id].collection == collection)
            layouts[id].flags |= REPORT_ENABLED | policy;
    return 1;
}

/* The transport zeroes this bank before parsing and swaps it in on success. */
int hid_pointer_parse(const uint8_t *data, unsigned length, struct hid_pointer_layout *layouts,
                      unsigned packet_bytes) {
    struct hid_global globals[GLOBAL_DEPTH + 1];
    struct hid_global *global = globals;
    global->page = global->width = global->count = global->id = 0;
    global->minimum = global->signed_max = 0;
    global->unsigned_max = 0;
    struct hid_local local;
    local.count = local.has_min = local.has_max = 0;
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
        case 0x08:
            if (local.count < LOCAL_USAGES)
                local.usages[local.count++] = usage_value(size, value, global->page);
            break;
        case 0x18: local.min = usage_value(size, value, global->page); local.has_min = 1; break;
        case 0x28: local.max = usage_value(size, value, global->page); local.has_max = 1; break;
        case 0x80:
            record_input(&layouts[global->id], global, &local, value, collection, type);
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
        if (!(tag & 0x0c)) local.count = local.has_min = local.has_max = 0;
    }
    if (depth || global != globals || (numbered && (layouts[0].bits || layouts[0].flags))) return 0;
    return select_collection(layouts, numbered ? 1 : 0, numbered ? HID_REPORTS : 1, packet_bytes);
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

static int32_t decode_wheel(const uint8_t *data, const struct hid_field *field, int direction) {
    int64_t steps = field->width ? direction * read_field(data, field) : 0;
    return steps > 127 ? 127 : steps < -127 ? -127 : steps;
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
    if (reject || (touch && (!contact || !ready))) {
        packet->span_x = packet->span_y = packet->x = packet->y = 0;
        packet->wheel = packet->hwheel = 0;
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

int hid_pointer_decode(const uint8_t *data, unsigned length, const struct hid_pointer_layout *layouts,
                       struct hid_pointer_packet *packet, struct hid_digitizer_state *digitizer) {
    const struct hid_pointer_layout *layout = layouts;
    if (!(layout->flags & REPORT_ENABLED)) {
        if (!length || !*data) return 0;
        layout += *data++;
        --length;
    }
    if (!(layout->flags & REPORT_ENABLED) || length < (layout->bits + 7) / 8) return 0;
    packet->x = decode_axis(data, &layout->fields[AXIS_X], &packet->span_x);
    packet->y = decode_axis(data, &layout->fields[AXIS_Y], &packet->span_y);
    packet->buttons = packet->button_fields = 0;
    for (unsigned i = 0; i < MOUSE_BUTTON_COUNT; ++i) {
        const struct hid_field *button = &layout->fields[BUTTON_1 + i];
        if (!button->width) continue;
        packet->button_fields |= 1u << i;
        if (read_field(data, button)) packet->buttons |= 1u << i;
    }
    packet->wheel = decode_wheel(data, &layout->fields[WHEEL], -1);
    packet->hwheel = decode_wheel(data, &layout->fields[HWHEEL], 1);
    if (layout->kind != MOUSE) digitizer_packet(data, layout, digitizer, packet);
    return 1;
}
