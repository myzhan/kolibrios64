#include <assert.h>
#include <stdio.h>

#include "../../user/midamp/midi.c"

int main(void) {
    Byte file[] = {
        'M', 'T', 'h', 'd', 0, 0, 0, 6, 0, 0, 0, 1, 0, 0,
        'M', 'T', 'r', 'k', 0, 0, 0, 18,
        0, 0xff, 0x51, 3, 0, 0x27, 0x10,     /* 10000 microseconds per quarter */
        0, 0x90, 69, 100,
        0x81, 0x92, 0xbe, 0, 0xff, 0x2f, 0   /* end after 2400000 ticks */
    };
    static const struct { unsigned division, centiseconds; } timing[] = {
        {96, 25000}, {0xe850, 125000}, {0xe750, 120000},
        {0xe350, 100100}, {0xe250, 100000}
    };
    Song song;
    Plan plan;
    for (unsigned i = 0; i < sizeof(timing)/sizeof(*timing); ++i) {
        file[12] = timing[i].division >> 8;
        file[13] = timing[i].division & 255;
        assert(parse_song(&song, file, sizeof(file)));
        assert(plan_song(&plan, &song, 0, 0));
        assert(plan.count == 1 && plan.spans[0].note == 69);
        assert(plan.length == timing[i].centiseconds && plan.spans[0].end == plan.length);
    }
    file[12] = 0xe6;                    /* 26 fps is not an SMF timebase */
    assert(!parse_song(&song, file, sizeof(file)));
    file[12] = 0xe2;
    file[13] = 0;
    assert(!parse_song(&song, file, sizeof(file)));
    puts("PASS: MidAMP metrical timing, all SMPTE rates, and invalid divisions");
}
