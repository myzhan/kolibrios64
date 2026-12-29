// Verify signed packed values, wide absolute spans and packet bounds.
#include <assert.h>
#include <string.h>
#include "../../kernel/drivers/usb/hid-pointer.c"

static struct hid_pointer_layout scratch[HID_LAYOUTS];

static void set_bits(uint8_t *packet, unsigned offset, unsigned width, uint32_t value) {
    for (unsigned i = 0; i < width; ++i) {
        unsigned bit = offset + i;
        unsigned mask = 1u << (bit & 7);
        uint8_t *byte = &packet[bit / 8];
        *byte = (*byte & ~mask) | (((value >> i) & 1) ? mask : 0);
    }
}

static void test_consumer(void) {
    /* Two 16-bit array selectors on ID 5, three variable keys after
       five padding bits on ID 7, and a pointer sharing ID 7. */
    static const uint8_t descriptor[] = {
        5,12, 9,1, 0xa1,1, 0x85,5, 0x15,0, 0x26,0xff,3,
        0x19,0, 0x2a,0xff,3, 0x75,16, 0x95,2, 0x81,0,
        0x85,7, 0x75,1, 0x95,5, 0x81,3, 0x25,1,
        9,0xe2, 9,0xe9, 9,0xea, 0x95,3, 0x81,2, 0xc0,
        5,1, 9,2, 0xa1,1, 9,0x30, 9,0x31, 0x15,0x81, 0x25,127,
        0x75,8, 0x95,2, 0x81,6, 0xc0
    };
    memset(scratch, 0, sizeof scratch);
    assert(hid_pointer_parse(descriptor, sizeof descriptor, scratch, 5) == 3);
    uint8_t data[] = {5, 0, 0, 0xcd, 0};
    for (unsigned i = 0; i < MEDIA_KEYS; ++i) {
        data[1] = media_usages[i];
        data[2] = media_usages[i] >> 8;
        assert(hid_consumer_decode(data, 5, scratch) == (int)((1u << i) | 8));
    }
    data[1] = data[2] = 0;
    assert(hid_consumer_decode(data, 5, scratch) == 8);
    data[3] = 0;
    assert(hid_consumer_decode(data, 4, scratch) == -1);
    data[0] = 2;
    assert(hid_consumer_decode(data, 5, scratch) == -1);
    uint8_t combo[] = {7, 0x60, 2, 0xff};
    assert(hid_consumer_decode(combo, 4, scratch) == (8 | 16 | 32));
    struct hid_pointer_packet packet;
    struct hid_digitizer_state state = {0};
    assert(hid_pointer_decode(combo, 4, scratch, &packet, &state));
    assert(packet.x == 2 && packet.y == -1);
    combo[1] = 0;
    assert(hid_consumer_decode(combo, 4, scratch) == 8);
    data[0] = 5;
    assert(!hid_consumer_decode(data, 5, scratch));
    memset(scratch, 0, sizeof scratch);
    assert(!hid_pointer_parse(descriptor, sizeof descriptor, scratch, 3));
    memset(scratch, 0, sizeof scratch);
}

static void test_keyboard_consumer(void) {
    /* Keyboard application with a packed Consumer array and a constant
       Consumer field. The two-byte input also carries ordinary keys. */
    static const uint8_t descriptor[] = {
        5,1,9,6,0xa1,1, 5,7,0x15,0,0x25,1,0x19,4,0x29,7,0x75,1,0x95,4,0x81,2,
        5,12,9,0xe2,0x95,1,0x81,3, 9,0,9,0xe9,9,0xea,0x25,2,0x75,2,0x95,2,0x81,0,0xc0
    };
    uint8_t data[] = {0x32,1};
    uint32_t out[4];
    memset(scratch, 0, sizeof scratch);
    assert(hid_pointer_parse(descriptor, sizeof descriptor, scratch, 2) == 6);
    assert(hid_keyboard_decode(data, 2, scratch, out) && out[0] == 32);
    assert(hid_consumer_decode(data, 2, scratch) == (32 | 64));
    assert(hid_consumer_decode(data, 1, scratch) == -1);
    data[0] = 0x10;
    data[1] = 0;
    assert(!hid_consumer_decode(data, 2, scratch));
    assert(hid_keyboard_decode(data, 2, scratch, out) && !out[0]);
    memset(scratch, 0, sizeof scratch);
    assert(!hid_pointer_parse(descriptor, sizeof descriptor, scratch, 1));
}

static void test_bitmap_errors(void) {
    static const uint8_t desc[] = {
        5,1,9,6,0xa1,1,5,7,0x15,0,0x25,1,0x75,1,
        0x85,1,0x19,0,0x29,7,0x95,8,0x81,2,
        0x85,2,0x19,0xe0,0x29,0xe7,0x95,8,0x81,2,0xc0
    };
    uint8_t keys[] = {1,0x11}, mods[] = {2,2};
    uint32_t out[4];
    memset(scratch, 0, sizeof scratch);
    assert(hid_pointer_parse(desc, sizeof desc, scratch, 2) == 4);
    assert(hid_keyboard_decode(keys, 2, scratch, out) && out[0] == 16);
    for (unsigned error = 1; error <= 3; ++error) {
        keys[1] = 0x20 | (1u << error);
        assert(!hid_keyboard_decode(keys, 2, scratch, out));
        /* A valid packet on the other ID still sees A held, never B. */
        assert(hid_keyboard_decode(mods, 2, scratch, out));
        assert(out[0] == 16 && out[3] == (2u << 24));
    }
    keys[1] = 0;
    assert(hid_keyboard_decode(keys, 2, scratch, out));
    assert(!out[0] && out[3] == (2u << 24));
    memset(scratch, 0, sizeof scratch);
}

static void test_split_leds(void) {
    /* IDs are not in descriptor order. Never touch ID 7 (vendor bit)
       or 9 (more than the 15 bytes available after the report ID). */
    static const uint8_t desc[] = {
        5,1,9,6,0xa1,1, 5,7,0x15,0,0x25,1,
        0x85,1,0x19,4,0x29,11,0x75,1,0x95,8,0x81,2,
        5,8,0x85,255,0x95,119,0x91,3,0x95,1,9,3,0x91,2,
        0x85,7,9,1,0x91,2,5,0xff,9,1,0x91,2,
        5,8,0x85,9,9,2,0x91,2,0x95,120,0x91,3,
        0x85,10,0x95,8,0x91,3,0x95,1,9,2,0x91,2,
        0x85,3,9,1,0x91,2,0xc0
    };
    memset(scratch,0,sizeof scratch);
    assert(hid_pointer_parse(desc,sizeof desc,scratch,2)==4);
    for (unsigned mask=0; mask<8; mask++) {
        uint8_t leds[17];
        memset(leds,0xa5,sizeof leds);
        unsigned value=hid_keyboard_leds(scratch,mask,leds,0);
        assert(value==0x0a0302 && leds[0]==3 && leds[1]==(mask&1) && leds[2]==0xa5);
        value=hid_keyboard_leds(scratch,mask,leds,value>>16);
        assert(value==0xff0a03 && leds[0]==10 && !leds[1] && leds[2]==((mask>>1)&1) && leds[3]==0xa5);
        value=hid_keyboard_leds(scratch,mask,leds,value>>16);
        assert(value==0xff10 && leds[0]==255 && leds[15]==((mask&4)<<5) && leds[16]==0xa5);
        for (int i=1; i<15; i++) assert(!leds[i]);
        assert(!hid_keyboard_leds(scratch,mask,leds,256));
    }
    memset(scratch,0,sizeof scratch);
}

static void test_keyboard(void) {
    /* Split modifiers, packed NKRO bits, and a selector array. */
    static const uint8_t descriptor[] = {
        5,1,9,6,0xa1,1, 5,7,0x15,0,0x25,1,
        0x85,1, 0x19,0xe0,0x29,0xe7,0x75,1,0x95,8,0x81,2,
        0x85,2, 0x95,3,0x81,3, 0x19,4,0x29,102,0x95,99,0x81,2,
        0x85,3, 0x19,0,0x29,101,0x25,101,0x75,8,0x95,6,0x81,0,
        5,8,0x85,5,0x75,1,0x95,1,9,1,0x91,2, 5,0xff,9,1,0x91,2,
        5,8,0x85,6,0x95,7,0x91,3, 0x95,3,9,2,9,1,9,3,0x91,2,0xc0,
        5,12,9,1,0xa1,1,0x85,4,9,0xe9,0x75,1,0x95,1,0x81,2,0xc0
    };
    uint8_t shift[] = {1,2}, nkro[14] = {2}, array[] = {3,4,4,40,0,0,0};
    uint8_t media[] = {4,1};
    uint32_t out[4];
    uint8_t leds[16];
    memset(scratch, 0, sizeof scratch);
    assert(hid_pointer_parse(descriptor, sizeof descriptor, scratch, 14) == 6);
    assert(hid_keyboard_extended(scratch));
    assert(hid_keyboard_leds(scratch, 2, leds, 0) == 0x603);
    assert(leds[0] == 6 && leds[1] == 128 && !leds[2]);
    assert(hid_keyboard_leds(scratch, 5, leds, 0) == 0x603);
    assert(leds[0] == 6 && !leds[1] && leds[2] == 3);
    assert(hid_keyboard_decode(shift, 2, scratch, out) && out[3] == (2u << 24));
    set_bits(nkro + 1, 3, 9, 511);
    set_bits(nkro + 1, 101, 1, 1);
    assert(hid_keyboard_decode(nkro, 14, scratch, out));
    assert(out[0] == (511u << 4) && out[3] == ((2u << 24) | 64));
    assert(hid_keyboard_decode(array, 7, scratch, out) && out[1] == 256);
    assert(!hid_keyboard_decode(array, 6, scratch, out));
    assert(!hid_keyboard_decode(media, 2, scratch, out));
    assert(hid_consumer_decode(media, 2, scratch) == 32);
    for (unsigned error = 1; error <= 3; ++error) {
        array[1] = error;
        assert(!hid_keyboard_decode(array, 7, scratch, out));
    }
    memset(nkro + 1, 0, 13);
    assert(!hid_keyboard_decode(nkro, 13, scratch, out));
    assert(hid_keyboard_decode(nkro, 14, scratch, out));
    assert(out[0] == 16 && out[1] == 256 && out[3] == (2u << 24));
    memset(array + 1, 0, 6);
    assert(hid_keyboard_decode(array, 7, scratch, out) && !out[0] && !out[1]);
    shift[1] = 0;
    assert(hid_keyboard_decode(shift, 2, scratch, out) && !out[3]);
    memset(scratch, 0, sizeof scratch);
    assert(hid_pointer_parse(descriptor, sizeof descriptor, scratch, 7) == 6);
    assert(!hid_keyboard_extended(scratch));
    assert(!hid_keyboard_decode(nkro, 14, scratch, out));
    shift[1] = 2;
    assert(hid_keyboard_decode(shift, 2, scratch, out));
    assert(hid_consumer_decode(media, 2, scratch) == 32);
    hid_release_reports(scratch);
    assert(!scratch[4].media_down);
    assert(hid_keyboard_decode(array, 7, scratch, out) && !out[3]);
    assert(hid_keyboard_decode(shift, 2, scratch, out) && out[3] == (2u << 24));
    memset(scratch, 0, sizeof scratch);
}

static void test_pointer_collections(void) {
    /* A mouse, pen, and touchscreen on one interrupt endpoint. Each
     * digitizer splits axes and tip into separate numbered packets. */
    static const uint8_t descriptor[] = {
        5,1,9,2,0xa1,1,0x85,1,5,9,0x19,1,0x29,8,0x15,0,0x25,1,0x75,1,0x95,8,0x81,2,
        5,1,9,0x30,9,0x31,0x15,0x81,0x25,127,0x75,8,0x95,2,0x81,6,0xc0,
        5,13,9,2,0xa1,1,0x85,2,5,1,9,0x30,9,0x31,0x15,0,0x81,2,
        0x85,3,5,13,9,0x42,0x25,1,0x75,1,0x95,1,0x81,2,0xc0,
        5,13,9,4,0xa1,1,0x85,255,5,1,9,0x30,9,0x31,0x25,127,0x75,8,0x95,2,0x81,2,
        0x85,4,5,13,9,0x42,0x25,1,0x75,1,0x95,1,0x81,2,0xc0
    };
    struct hid_pointer_packet packet;
    struct hid_digitizer_state pen = {0};
    uint8_t mouse[] = {1,1,3,255}, xy[] = {2,42,60}, touch[] = {255,10,7};
    uint8_t tip[] = {3,1}, finger[] = {4,1};
    memset(scratch, 0, sizeof scratch);
    assert(hid_pointer_parse(descriptor, sizeof descriptor, scratch, 4) == 1);
    assert(hid_pointer_decode(mouse, 4, scratch, &packet, &pen) == 2);
    assert(packet.x == 3 && packet.y == -1 && packet.buttons == 1);
    assert(hid_pointer_decode(xy, 3, scratch, &packet, &pen) == 1);
    assert(packet.buttons == 1);
    assert(hid_pointer_decode(touch, 3, scratch, &packet, &pen));
    assert(hid_pointer_decode(tip, 2, scratch, &packet, &pen));
    assert(packet.x == 42 && packet.y == 60 && packet.buttons == 1);
    mouse[1] = 0;
    assert(hid_pointer_decode(mouse, 4, scratch, &packet, &pen) == 2 && packet.buttons == 1);
    assert(hid_pointer_decode(finger, 2, scratch, &packet, &pen));
    assert(packet.x == 10 && packet.y == 7 && (pen.sample & SAMPLE_TOUCH));
    tip[1] = 0;
    assert(hid_pointer_decode(tip, 2, scratch, &packet, &pen) && packet.buttons == 1);
    finger[1] = 0;
    assert(!hid_pointer_decode(finger, 1, scratch, &packet, &pen));
    assert(hid_pointer_decode(mouse, 4, scratch, &packet, &pen) && packet.buttons == 1);
    assert(hid_pointer_decode(finger, 2, scratch, &packet, &pen) && !packet.buttons);
    mouse[1] = 1;
    assert(hid_pointer_decode(mouse, 4, scratch, &packet, &pen) && packet.buttons == 1);
    hid_release_reports(scratch);
    tip[1] = 1;
    assert(hid_pointer_decode(tip, 2, scratch, &packet, &pen));
    assert(!packet.buttons && !packet.span_x && !packet.span_y);
    memset(scratch, 0, sizeof scratch);
}

static void test_shared_pointer_id(void) {
    /* Two 12-bit relative mice after a five-byte keyboard report. */
    static const uint8_t mouse[] = {
        5,1,9,2,0xa1,1,5,9,9,4,9,5,0x15,0,0x25,1,0x75,1,0x95,2,0x81,2,
        5,1,9,0x30,9,0x31,0x15,0xf0,0x25,15,0x75,5,0x95,2,0x81,6,0xc0
    };
    static const uint8_t keyboard[] = {
        5,1,9,6,0xa1,1,5,7,0x19,0xe0,0x29,0xe7,0x15,0,0x25,1,
        0x75,1,0x95,8,0x81,2,0x81,3,
        0x19,0,0x29,101,0x25,101,0x75,8,0x95,3,0x81,0,0xc0
    };
    uint8_t desc[sizeof keyboard + 2*sizeof mouse];
    memcpy(desc,keyboard,sizeof keyboard);
    memcpy(desc+sizeof keyboard,mouse,sizeof mouse);
    memcpy(desc+sizeof keyboard+sizeof mouse,mouse,sizeof mouse);
    memset(scratch,0,sizeof scratch);
    assert(!hid_pointer_parse(desc,sizeof desc,scratch,7));
    memset(scratch,0,sizeof scratch);
    assert(hid_pointer_parse(desc,sizeof desc,scratch,8)==5);
    struct hid_pointer_packet p;
    struct hid_digitizer_state pen = {0};
    uint32_t down[4];
    uint8_t a[] = {0,0,4,0,0,5,0xa0,0};
    assert(hid_keyboard_decode(a,8,scratch,down) && down[0]==16);
    assert(hid_pointer_decode(a,8,scratch,&p,&pen)==2);
    assert(p.buttons==24 && p.button_fields==24 && p.x==3 && !p.y);
    set_bits(a,40,12,0);
    set_bits(a,52,12,1 | (29<<2) | (16<<7));
    assert(!hid_pointer_decode(a,7,scratch,&p,&pen));
    assert(scratch[0].pointer_down==8 && scratch[HID_REPORTS].pointer_down==16);
    assert(hid_pointer_decode(a,8,scratch,&p,&pen)==2);
    assert(p.buttons==8 && p.x==-3 && p.y==-16);
    set_bits(a,40,12,1);
    set_bits(a,52,12,0);
    assert(hid_pointer_decode(a,8,scratch,&p,&pen)==2 && p.buttons==8);
    set_bits(a,40,12,0);
    assert(hid_pointer_decode(a,8,scratch,&p,&pen)==2 && !p.buttons);

    /* Keep the wire namespace intact even at ID 255. The first source
     * has no usable axes and must not hide the two following sources. */
    static const uint8_t shared[] = {
        5,1,9,2,0xa1,1,0x85,255,9,0x30,0x75,8,0x95,1,0x81,6,0xc0,
        5,1,9,2,0xa1,1,9,0x30,9,0x31,9,0x38,0x16,0,0x80,0x26,255,127,
        0x75,16,0x95,3,0x81,6,0xc0,
        5,1,9,2,0xa1,1,9,0x30,9,0x31,9,0x38,0x81,6,0xc0
    };
    memset(scratch,0,sizeof scratch);
    assert(hid_pointer_parse(shared,sizeof shared,scratch,14)==1);
    uint8_t b[] = {255,88,1,0,2,0,200,0,3,0,4,0,0x40,255};
    assert(!hid_pointer_decode(b,13,scratch,&p,&pen));
    assert(hid_pointer_decode(b,14,scratch,&p,&pen)==2);
    assert(p.x==4 && p.y==6 && p.wheel==-8);
    b[13]=0;
    assert(hid_pointer_decode(b,14,scratch,&p,&pen)==2 && p.wheel==-127);

    /* Two touch applications share coordinate and switch IDs. Never
     * mix the X of the first contact with the Y of the other. */
    static const uint8_t touch[] = {
        5,13,9,4,0xa1,1,0x85,1,5,1,9,0x30,9,0x31,0x15,0,0x25,127,0x75,8,0x95,2,0x81,2,
        0x85,2,5,13,9,0x42,0x25,1,0x75,1,0x95,1,0x81,2,0xc0,
        5,13,9,4,0xa1,1,0x85,1,5,1,9,0x30,9,0x31,0x25,127,0x75,8,0x95,2,0x81,2,
        0x85,2,5,13,9,0x42,0x25,1,0x75,1,0x95,1,0x81,2,0xc0
    };
    memset(scratch,0,sizeof scratch);
    assert(hid_pointer_parse(touch,sizeof touch,scratch,5)==1);
    uint8_t xy[] = {1,12,45,99,72}, tip[] = {2,2};
    assert(hid_pointer_decode(xy,5,scratch,&p,&pen)==1 && !p.buttons);
    assert(hid_pointer_decode(tip,2,scratch,&p,&pen)==1 && p.buttons==1);
    assert(p.x==99 && p.y==72 && (pen.sample & SAMPLE_CONTACT));
    assert(hid_pointer_decode(xy,5,scratch,&p,&pen)==1);
    tip[1]=1;
    assert(hid_pointer_decode(tip,2,scratch,&p,&pen)==1 && p.buttons==1);
    assert(p.x==12 && p.y==45 && (pen.sample & SAMPLE_CONTACT));
    assert(hid_pointer_decode(xy,5,scratch,&p,&pen)==1);
    tip[1]=3;
    assert(hid_pointer_decode(tip,2,scratch,&p,&pen)==1 && p.x==12 && p.y==45);
    tip[1]=2;
    assert(hid_pointer_decode(tip,2,scratch,&p,&pen)==1 && p.x==99 && p.y==72);
    hid_release_reports(scratch);
    tip[1]=2;
    assert(hid_pointer_decode(tip,2,scratch,&p,&pen)==1 && !p.buttons && !p.span_x);

    /* An idle absolute pointer must not pin a relative mouse. */
    static const uint8_t mixed[] = {
        5,1,9,2,0xa1,1,9,0x30,9,0x31,0x15,0,0x25,127,0x75,8,0x95,2,0x81,2,
        5,9,9,1,0x25,1,0x95,1,0x81,2,0xc0,
        5,1,9,2,0xa1,1,9,0x30,9,0x31,0x15,0x81,0x25,127,0x95,2,0x81,6,0xc0
    };
    memset(scratch,0,sizeof scratch);
    assert(hid_pointer_parse(mixed,sizeof mixed,scratch,5)==1);
    uint8_t both[] = {10,20,0,3,255};
    assert(hid_pointer_decode(both,5,scratch,&p,&pen)==2);
    assert(p.x==3 && p.y==-1 && !p.span_x && !p.span_y);
    both[2]=1;
    assert(hid_pointer_decode(both,5,scratch,&p,&pen)==2);
    assert(p.x==10 && p.y==20 && p.span_x==127 && p.span_y==127 && p.buttons==1);

    /* A descriptor cannot walk past the reserved overflow bank. */
    enum { sources = HID_LAYOUTS-HID_REPORTS+2 };
    uint8_t many[sources*sizeof mouse];
    for (unsigned i=0;i<sources;++i) memcpy(many+i*sizeof mouse,mouse,sizeof mouse);
    memset(scratch,0,sizeof scratch);
    assert(hid_pointer_parse(many,sizeof many-sizeof mouse,scratch,64)==1);
    memset(scratch,0,sizeof scratch);
    assert(!hid_pointer_parse(many,sizeof many,scratch,64));
    memset(scratch,0,sizeof scratch);
}

static void test_selector_buttons(void) {
    /* The first three bits are padding. Two five-bit selectors span bytes.
       The second report also carries button 4, plus signed selectors. */
    static const uint8_t desc[] = {
        5,1,9,2,0xa1,1,0x85,1, 9,0x30,9,0x31,0x15,0x81,0x25,127,0x75,8,0x95,2,0x81,6,
        5,9,0x75,3,0x95,1,0x81,3, 0x19,3,0x29,4,9,1,0x19,31,0x29,32,
        0x15,6,0x25,10,0x75,5,0x95,2,0x81,0x40,
        0x85,2,9,4,9,8,0x15,0xff,0x25,0,0x75,4,0x95,2,0x81,0x40,0xc0
    };
    struct hid_pointer_packet p;
    struct hid_digitizer_state pen = {0};
    uint8_t a[] = {1,0xff,3,0,0}, b[] = {2,0xff};
    set_bits(a+1,19,5,7);
    set_bits(a+1,24,5,10);
    memset(scratch,0,sizeof scratch);
    assert(hid_pointer_parse(desc,sizeof desc,scratch,5)==1);
    assert(hid_pointer_decode(a,5,scratch,&p,&pen)==2);
    assert(p.x==-1 && p.y==3 && p.button_fields==0xc000000d && p.buttons==0x80000008);
    assert(hid_pointer_decode(b,2,scratch,&p,&pen) && p.buttons==8);
    assert(!hid_pointer_decode(a,4,scratch,&p,&pen));
    a[3]=a[4]=0;
    assert(hid_pointer_decode(a,5,scratch,&p,&pen) && p.buttons==8);
    b[1]=0x10;
    assert(hid_pointer_decode(b,2,scratch,&p,&pen) && p.buttons==128);
    a[4]=8;
    assert(hid_pointer_decode(a,5,scratch,&p,&pen) && p.buttons==1);
    hid_release_reports(scratch);
    assert(!scratch[1].pointer_down && !scratch[2].pointer_down);

    static const uint8_t bad[] = {5,1,9,2,0xa1,1,5,9,0x19,8,0x29,2,0x81,0,0xc0};
    memset(scratch,0,sizeof scratch);
    assert(!hid_pointer_parse(bad,sizeof bad,scratch,5));
}

static void test_usage_order(void) {
    static const uint8_t desc[] = {
        5,1,9,6,0xa1,1,5,7, 0x19,4,0x29,5,9,9,0x19,0xe0,0x29,0xe2,
        0x15,0,0x25,1,0x75,1,0x95,6,0x81,2,
        5,12,0x19,0xe9,0x29,0xea,9,0xe2,0x95,3,0x81,2,
        5,8,0x19,2,0x29,3,9,1,0x91,2,0xc0
    };
    memset(scratch,0,sizeof scratch);
    assert(hid_pointer_parse(desc,sizeof desc,scratch,2)==6);
    uint32_t held[4];
    uint8_t data[]={0x56,1}, leds[16];
    assert(hid_keyboard_decode(data,2,scratch,held));
    assert(held[0]==((1u<<5)|(1u<<9)) && held[3]==(2u<<24));
    assert(hid_consumer_decode(data,2,scratch)==(16|32));
    assert(hid_keyboard_leds(scratch,3,leds, 0)==1 && leds[0]==5);
    memset(scratch,0,sizeof scratch);
}

static void test_aux_controls(void) {
    /* Two applications share a wire ID, with no X/Y on this interface.
     * Keep signed pan separate from a packed volume key and button 32. */
    static const uint8_t aux[] = {
        5,12,9,1,0xa1,1,0x85,9,9,0xe9,0x15,0,0x25,1,0x75,1,0x95,1,0x81,2,
        0x0a,0x38,2,0x15,0x81,0x25,127,0x75,8,0x81,6,0xc0,
        5,1,9,2,0xa1,1,9,0x38,0x81,6,5,9,9,32,0x15,0,0x25,1,0x75,1,0x81,2,0xc0
    };
    uint8_t data[] = {9,1,0,2};
    struct hid_pointer_packet p;
    struct hid_digitizer_state d = {0};
    set_bits(data+1,1,8,253);
    set_bits(data+1,9,8,2);
    memset(scratch,0,sizeof scratch);
    assert(hid_pointer_parse(aux,sizeof aux,scratch,4)==(8|2|1));
    assert(hid_consumer_decode(data,4,scratch)==32);
    assert(hid_pointer_decode(data,4,scratch,&p,&d)==2);
    assert(p.hwheel==-3 && p.wheel==-2 && !p.x && !p.y && !p.span_x && !p.span_y);
    assert(p.buttons==0x80000000u && p.button_fields==p.buttons);
    memset(data+1,0,3);
    assert(!hid_pointer_decode(data,3,scratch,&p,&d));
    assert(scratch[scratch[9].sibling].pointer_down==0x80000000u);
    assert(hid_pointer_decode(data,4,scratch,&p,&d) && !p.buttons && !p.hwheel && !p.wheel);
    memset(scratch,0,sizeof scratch);
    assert(!hid_pointer_parse(aux,sizeof aux,scratch,3));
    /* Absolute Pan and relative volume are not pointer axes. */
    static const uint8_t other[] = {
        5,12,9,1,0xa1,1,0x0a,0x38,2,0x15,0,0x25,127,0x75,8,0x95,1,0x81,2,
        9,0xe9,0x81,6,0xc0
    };
    memset(scratch,0,sizeof scratch);
    assert(hid_pointer_parse(other,sizeof other,scratch,2)==2);
    assert(!hid_pointer_decode(data,2,scratch,&p,&d));
    memset(scratch,0,sizeof scratch);
}

static void test_mixed_axes(void) {
    /* No report offers a conventional axis pair. Signed motion must
     * survive alongside an absolute target, in either order. */
    static const uint8_t desc[] = {
        5,1,9,2,0xa1,1,0x95,1,
        0x85,1,9,0x30,0x15,10,0x25,110,0x75,8,0x81,2,
        9,0x31,0x15,0x81,0x25,127,0x81,6,0xc0,
        5,1,9,2,0xa1,1,0x85,2,9,0x30,0x75,32,0x81,6,
        9,0x31,0x15,0,0x26,255,0,0x75,8,0x81,2,0xc0
    };
    struct hid_pointer_packet p;
    struct hid_digitizer_state d = {0};
    uint8_t a[] = {1,62,0xfe}, b[] = {2,0,0,0,0x80,254};
    memset(scratch,0,sizeof scratch);
    assert(hid_pointer_parse(desc,sizeof desc,scratch,6)==1);
    assert(hid_pointer_decode(a,sizeof a,scratch,&p,&d)==2);
    assert(p.x==52 && p.span_x==100 && p.y==-2 && !p.span_y);
    assert(!hid_pointer_decode(b,sizeof b-1,scratch,&p,&d));
    assert(hid_pointer_decode(b,sizeof b,scratch,&p,&d)==2);
    assert(p.x==INT32_MIN && !p.span_x && p.y==254 && p.span_y==255);
    memset(scratch,0,sizeof scratch);
    static const uint8_t split[] = {
        5,1,9,2,0xa1,1,0x95,1,0x75,8,
        0x85,1,9,0x30,0x15,10,0x25,110,0x81,2,
        0x85,2,9,0x31,0x15,0x81,0x25,127,0x81,6,0xc0
    };
    assert(hid_pointer_parse(split,sizeof split,scratch,2)==1);
    assert(hid_pointer_decode(a,2,scratch,&p,&d)==2);
    assert(p.x==52 && p.span_x==100 && !p.y && !p.span_y);
    a[0]=2; a[1]=0xfd;
    assert(hid_pointer_decode(a,2,scratch,&p,&d)==2);
    assert(!p.x && !p.span_x && p.y==-3 && !p.span_y);
    memset(scratch,0,sizeof scratch);
}

int main(void) {
    test_mixed_axes();
    test_aux_controls();
    test_selector_buttons();
    test_usage_order();
    test_pointer_collections();
    test_shared_pointer_id();
    test_keyboard_consumer();
    test_split_leds();
    test_keyboard();
    test_bitmap_errors();
    test_consumer();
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
    data[0] = 7; data[1] = 1;
    assert(hid_pointer_decode(data, 2, scratch, &packet, &digitizer));
    assert(packet.buttons == 4 && packet.button_fields == 4 && !packet.span_x && !packet.span_y);
    assert(scratch[5].pointer_down == 2);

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
        0x85,4, 0x05,0x0d, 0x09,0x42, 0x09,0x44, 0x09,0x32, 0x25,1, 0x75,1, 0x95,3, 0x81,2,
        0x85,5, 0x75,3, 0x95,1, 0x81,3, 0x09,0x30,
        0x15,10, 0x26,10,4, 0x75,12, 0x81,2, 0xc0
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
    const unsigned pen_hover = SAMPLE_PRESENT | SAMPLE_PRESSURE | SAMPLE_ACTIVE;
    assert(digitizer.sample == pen_hover);
    data[0] = 5; data[1] = data[2] = 0;
    set_bits(data + 1, 3, 12, 522); /* Pressure can precede the separate tip report. */
    assert(!hid_pointer_decode(data, 2, scratch, &packet, &digitizer));
    assert(hid_pointer_decode(data, 3, scratch, &packet, &digitizer));
    assert(digitizer.sample == pen_hover);
    data[0] = 4; data[1] = 7;
    assert(hid_pointer_decode(data, 2, scratch, &packet, &digitizer));
    assert(packet.x == 70 && packet.y == 80 && packet.buttons == 3);
    assert(digitizer.sample == (pen_hover | SAMPLE_CONTACT | 32768));
    data[0] = 5; data[1] = data[2] = 0xff;
    assert(hid_pointer_decode(data, 3, scratch, &packet, &digitizer));
    assert(digitizer.sample == (pen_hover | SAMPLE_CONTACT | UINT16_MAX));
    data[1] = data[2] = 0;
    assert(hid_pointer_decode(data, 3, scratch, &packet, &digitizer));
    assert(digitizer.sample == (pen_hover | SAMPLE_CONTACT));
    data[0] = 4; data[1] = 4;
    assert(hid_pointer_decode(data, 2, scratch, &packet, &digitizer));
    assert(digitizer.sample == pen_hover && !digitizer.pressure);
    data[1] = 7;
    assert(hid_pointer_decode(data, 2, scratch, &packet, &digitizer));
    data[1] = 3; /* Signal out of range while both old switch bits are still set. */
    assert(hid_pointer_decode(data, 2, scratch, &packet, &digitizer));
    assert(!packet.buttons && !packet.span_x && !packet.span_y && packet.button_fields == 7);
    assert(digitizer.sample == (SAMPLE_PRESENT | SAMPLE_PRESSURE));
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
    assert(digitizer.sample == (SAMPLE_PRESENT | SAMPLE_TOUCH | SAMPLE_CONTACT | SAMPLE_ACTIVE));
    data[1] = 2;
    assert(hid_pointer_decode(data, 2, scratch, &packet, &digitizer));
    assert(!packet.buttons && !packet.x && !packet.y);
    assert(digitizer.sample == (SAMPLE_PRESENT | SAMPLE_TOUCH));
    return 0;
}
