// Verify signed packed values, wide absolute spans and packet bounds.
#include <assert.h>
#include <string.h>
#include "../../kernel/drivers/usb/hid-pointer.c"

static struct hid_pointer_layout scratch[HID_REPORTS];

static void set_bits(uint8_t *packet, unsigned offset, unsigned width, uint32_t value) {
    for (unsigned i = 0; i < width; ++i)
        if ((value >> i) & 1)
            packet[(offset + i) / 8] |= 1u << ((offset + i) & 7);
}

int main(void) {
    static const uint8_t relative[] = {
        0x05,1, 0x09,2, 0xa1,1, 0x75,3, 0x95,1, 0x81,3,
        0x09,0x30, 0x09,0x31, 0x16,0,0xf8, 0x26,0xff,7,
        0x75,12, 0x95,2, 0x81,6,
        0x09,0x38, 0x16,0,0x80, 0x26,0xff,0x7f, 0x75,16, 0x95,1, 0x81,6,
        0x05,9, 0x19,1, 0x29,3, 0x15,0, 0x25,1, 0x75,1, 0x95,3, 0x81,2, 0xc0
    };
    struct hid_pointer_packet packet;
    struct hid_digitizer_state digitizer = {0};
    uint8_t data[8] = {0};
    assert(hid_pointer_parse(relative, sizeof relative, scratch, 6));
    set_bits(data, 3, 12, -1024);
    set_bits(data, 15, 12, 1000);
    set_bits(data, 27, 16, -511);
    set_bits(data, 43, 3, 5);
    assert(!hid_pointer_decode(data, 5, scratch, &packet, &digitizer));
    assert(hid_pointer_decode(data, 6, scratch, &packet, &digitizer));
    assert(packet.x == -1024 && packet.y == 1000 && !packet.span_x && !packet.span_y);
    assert(packet.buttons == 5 && packet.button_fields == 7 && packet.wheel == 127);
    memset(scratch, 0, sizeof scratch);
    assert(!hid_pointer_parse(relative, sizeof relative - 1, scratch, 6));
    memset(scratch, 0, sizeof scratch);
    assert(!hid_pointer_parse(relative, sizeof relative, scratch, 5));

    static const uint8_t absolute[] = {
        0x05,1, 0x09,2, 0xa1,1, 0x09,0x30, 0x09,0x31,
        0x15,0, 0x27,0xff,0xff,0xff,0xff, 0x75,32, 0x95,2, 0x81,2, 0xc0
    };
    memset(scratch, 0, sizeof scratch);
    assert(hid_pointer_parse(absolute, sizeof absolute, scratch, 8));
    memset(data, 0, sizeof data);
    set_bits(data, 0, 32, UINT32_MAX);
    set_bits(data, 32, 32, 0x12345678);
    assert(hid_pointer_decode(data, 8, scratch, &packet, &digitizer));
    assert(packet.x == UINT32_MAX && packet.y == 0x12345678);
    assert(packet.span_x == UINT32_MAX && packet.span_y == UINT32_MAX);
    static const uint8_t split[] = {
        0x05,1, 0x09,2, 0xa1,1,
        0x85,3, 0x09,0x30, 0x15,0, 0x25,127, 0x75,8, 0x95,1, 0x81,2,
        0x85,4, 0x09,0x31, 0x15,10, 0x25,100, 0x81,2,
        0x85,5, 0x05,9, 0x09,2, 0x15,0, 0x25,1, 0x81,2,
        0x85,6, 0x09,1, 0x81,2, 0xc0,
        0x05,1, 0x09,2, 0xa1,1, 0x85,7, 0x05,9, 0x09,3, 0x81,2, 0xc0
    };
    memset(scratch, 0, sizeof scratch);
    assert(hid_pointer_parse(split, sizeof split, scratch, 2));
    data[0] = 3; data[1] = 100;
    assert(!hid_pointer_decode(data, 1, scratch, &packet, &digitizer));
    assert(hid_pointer_decode(data, 2, scratch, &packet, &digitizer));
    assert(packet.x == 100 && packet.span_x == 127 && !packet.y && !packet.span_y && !packet.button_fields);
    data[0] = 4;
    assert(hid_pointer_decode(data, 2, scratch, &packet, &digitizer));
    assert(packet.y == 90 && packet.span_y == 90 && !packet.x && !packet.span_x && !packet.button_fields);
    data[0] = 5; data[1] = 1;
    assert(hid_pointer_decode(data, 2, scratch, &packet, &digitizer));
    assert(packet.buttons == 2 && packet.button_fields == 2);
    data[0] = 6; data[1] = 0;
    assert(hid_pointer_decode(data, 2, scratch, &packet, &digitizer));
    assert(!packet.buttons && packet.button_fields == 1);
    data[0] = 7;
    assert(!hid_pointer_decode(data, 2, scratch, &packet, &digitizer));

    static const uint8_t mouse[] = {
        0x05,1, 0x09,2, 0xa1,1, 0x85,1,
        0x09,0x30, 0x09,0x31, 0x15,0x81, 0x25,0x7f, 0x75,8, 0x95,2, 0x81,6,
        0x85,2, 0x05,9, 0x19,1, 0x29,33, 0x15,0, 0x25,1, 0x75,1, 0x95,33, 0x81,2,
        0x85,3, 0x75,3, 0x95,1, 0x81,3,
        0x0b,0x38,0,1,0, 0x0b,0x38,0x02,0x0c,0,
        0x16,0,0xf8, 0x26,0xff,7, 0x75,12, 0x95,2, 0x81,6, 0xc0
    };
    memset(scratch, 0, sizeof scratch);
    assert(hid_pointer_parse(mouse, sizeof mouse, scratch, 6));
    memset(data, 0, sizeof data);
    data[0] = 2;
    set_bits(data + 1, 0, 32, 0x80000018);
    data[5] = 1; /* Usage 33 lies outside the native button mask. */
    assert(!hid_pointer_decode(data, 5, scratch, &packet, &digitizer));
    assert(hid_pointer_decode(data, 6, scratch, &packet, &digitizer));
    assert(packet.buttons == UINT32_C(0x80000018) && packet.button_fields == UINT32_MAX);
    assert(!packet.wheel && !packet.hwheel);
    memset(data, 0, sizeof data);
    data[0] = 3;
    set_bits(data + 1, 3, 12, -4);
    set_bits(data + 1, 15, 12, -129);
    assert(hid_pointer_decode(data, 5, scratch, &packet, &digitizer));
    assert(packet.wheel == 4 && packet.hwheel == -127 && !packet.button_fields);

    static const uint8_t pen[] = {
        0x05,0x0d, 0x09,2, 0xa1,1,
        0x85,3, 0x05,1, 0x09,0x30, 0x09,0x31, 0x15,0, 0x25,127, 0x75,8, 0x95,2, 0x81,2,
        0x85,4, 0x05,0x0d, 0x09,0x42, 0x09,0x44, 0x09,0x32, 0x25,1, 0x75,1, 0x95,3, 0x81,2, 0xc0
    };
    memset(scratch, 0, sizeof scratch);
    assert(hid_pointer_parse(pen, sizeof pen, scratch, 3));
    data[0] = 3; data[1] = 70; data[2] = 80;
    assert(hid_pointer_decode(data, 3, scratch, &packet, &digitizer));
    assert(!packet.span_x && !packet.x && !packet.buttons);
    data[0] = 4; data[1] = 6; /* Barrel held, but no valid coordinates yet. */
    assert(hid_pointer_decode(data, 2, scratch, &packet, &digitizer));
    assert(!packet.buttons);
    data[1] = 4;
    assert(hid_pointer_decode(data, 2, scratch, &packet, &digitizer));
    assert(!packet.buttons);
    data[0] = 3; data[1] = 70;
    assert(hid_pointer_decode(data, 3, scratch, &packet, &digitizer));
    assert(packet.x == 70 && packet.y == 80 && packet.span_x == 127 && !packet.buttons);
    data[0] = 4; data[1] = 7;
    assert(hid_pointer_decode(data, 2, scratch, &packet, &digitizer));
    assert(packet.x == 70 && packet.y == 80 && packet.buttons == 3);
    data[1] = 3; /* Signal out of range while both old switch bits are still set. */
    assert(hid_pointer_decode(data, 2, scratch, &packet, &digitizer));
    assert(!packet.buttons && !packet.span_x && !packet.span_y && packet.button_fields == 7);
    data[1] = 4;
    assert(hid_pointer_decode(data, 2, scratch, &packet, &digitizer));
    assert(!packet.buttons);

    static const uint8_t touchscreen[] = {
        0x05,0x0d, 0x09,4, 0xa1,1, 0x09,0x22, 0xa1,2,
        0x85,3, 0x05,1, 0x09,0x30, 0x09,0x31, 0x15,0, 0x25,127, 0x75,8, 0x95,2, 0x81,2,
        0x85,4, 0x05,0x0d, 0x09,0x42, 0x09,0x47, 0x25,1, 0x75,1, 0x95,2, 0x81,2, 0xc0,0xc0
    };
    memset(&digitizer, 0, sizeof digitizer);
    memset(scratch, 0, sizeof scratch);
    assert(hid_pointer_parse(touchscreen, sizeof touchscreen, scratch, 3));
    data[0] = 4; data[1] = 1; /* Rejected contact with confidence clear. */
    assert(hid_pointer_decode(data, 2, scratch, &packet, &digitizer));
    assert(!packet.buttons);
    data[1] = 2;
    assert(hid_pointer_decode(data, 2, scratch, &packet, &digitizer));
    data[0] = 3; data[1] = 51; data[2] = 62;
    assert(hid_pointer_decode(data, 3, scratch, &packet, &digitizer));
    assert(!packet.x && !packet.y && !packet.buttons);
    data[0] = 4; data[1] = 3;
    assert(hid_pointer_decode(data, 2, scratch, &packet, &digitizer));
    assert(packet.x == 51 && packet.y == 62 && packet.buttons == 1);
    data[1] = 2;
    assert(hid_pointer_decode(data, 2, scratch, &packet, &digitizer));
    assert(!packet.buttons && !packet.x && !packet.y);
    return 0;
}
