#!/usr/bin/env python3
"""Check VMODE's ring wrap, percentile math, keyboard and click handling."""
from pathlib import Path
import os
import subprocess
import tempfile


HOST = r"""
#include <assert.h>
#include <string.h>
#include "vmode.c"

unsigned pixels[WIDTH*HEIGHT];
static unsigned checked, scenario, toggle;
long native_call(long service, long op, long cmd, long dest, long bytes)
{
    assert(service == SYS_SYSTEM && op == DISPLAY_MODE);
    if (cmd == 13) { assert(dest == (toggle == 0)); ++toggle; return 0; }
    assert(cmd == 11);
    assert(dest == (long)&stats && bytes == sizeof(stats));
    if (scenario == 1) return -7;
    stats = (struct Samples){ .count=71, .period=100000, .hz=6000000 };
    for (unsigned i=0; i<64; i++) {
        unsigned slot=(i+7)%64;
        struct Sample *s=&stats.ring[slot];
        s->end=100000*(i+1+(i>=40));
        s->compared=i*1024+1;
        s->compose=(64-i)*6000;
        s->submit=6000;
        s->motion=(scenario == 2 || i == 15) ? 0 : 12000;
        s->flags=5 | ((i==57 ? 3 : 0)<<8);
        if (!scenario && i%3==0) s->flags |= 8 | ((uint64_t)(i+1)*6000<<16);
        if (!scenario && i%6==0) s->flags |= 16;
        if (i==13) s->flags |= 8; /* Still pending, no latency sample. */
    }
    return 0;
}
unsigned key_event(void) { return 0; }
unsigned click_event(void) { return 0; }
long query_display(struct Display *d) { (void)d; return 3840 | 2160<<16; }
long query_dp_link(struct DpLink *d) { (void)d; return -1; }
void present(unsigned w, unsigned h) { assert(w==WIDTH && h==HEIGHT); }
void draw_text(unsigned x, unsigned y, unsigned c, const char *s)
{
    assert(x+strlen(s)*8<=WIDTH && y+16<=HEIGHT);
    if (x==16 && y==46) {
        assert(!strcmp(s, scenario==2 ? "Budget 16.7 ms     Frames 64     Drag samples 0" :
                                        "Budget 16.7 ms     Frames 64     Drag samples 63"));
        checked |= 1;
    }
    if (x==262 && y==108) { assert(!strcmp(s,"32.0 ms")); checked |= 2; }
    if (x==412 && y==108) { assert(!strcmp(s,"61.0 ms") && c==RED); checked |= 4; }
    if (x==412 && y==134) { assert(!strcmp(s,"1.0 ms") && c==ACCENT); checked |= 8; }
    if (x==262 && y==160) { assert(!strcmp(s,scenario==2 ? "No samples" : "2.0 ms")); checked |= 16; }
    if (x==262 && y==186) { assert(!strcmp(s,scenario==2 ? "No samples" : "16.7 ms")); checked |= 32; }
    if (x==262 && y==212) { assert(!strcmp(s,scenario==2 ? "No samples" : "31.0 ms")); checked |= 256; }
    if (x==412 && y==212) { assert(!strcmp(s,"61.0 ms") && c==RED); checked |= 512; }
    if (x==16 && y==236)
        assert(strstr(s, scenario==2 ? "CPU copy 1   GPU 0" : "CPU copy 12   GPU 11"));
    if (x==16 && y==258) { assert(strstr(s,"Peak helpers 3")); checked |= 128; }
    if (x==16 && y==284) {
        assert(!strcmp(s, scenario==2 ? "Drag >1.5x 0/0   Max --   Work P95 --" :
                                        "Drag >1.5x 1/61   Max 33.3 ms   Work P95 61 KiB"));
        assert(c==(scenario==2 ? INK : RED));
        checked |= 1024;
    }
    if (x==16 && y==52) { assert(!strcmp(s,"No calibrated GOP samples available.")); checked |= 64; }
}
int main(void)
{
    display_info.flags=GOP;
    assert(key(0x5700, GOP) && timing);
    for(scenario=0; scenario<3; scenario++) {
        checked=0;
        draw();
        assert(checked==(scenario==1 ? 64 : scenario==2 ? 1471 : 1983));
    }
    assert(key(0x0100, GOP) && !timing);
    click(192 | 18<<16);
    assert(timing);
    click(406 | 18<<16);
    assert(!timing);
    scanout=3840 | 2160<<16;
    display_info.flags=GOP | INTEL_DP | VIEWPORT | FLIP_WANTED;
    assert(key(0x3000,GOP) && toggle==1);
    display_info.flags |= BLT_WANTED;
    click(410 | 214<<16);
    assert(toggle==2);
}
"""


if __name__ == '__main__':
    app = Path(__file__).resolve().parents[2] / 'user/vmode'
    with tempfile.TemporaryDirectory(prefix='k64-timing.') as tmp:
        out = Path(tmp) / 'vmode'
        subprocess.run([os.environ.get('CLANG', 'clang'), '-O2', '-std=c11',
                        '-Wall', '-I', app, '-x', 'c', '-', '-o', out],
                       input=HOST, text=True, check=True)
        subprocess.run([out], check=True)
        print('PASS VMODE timing, wrapped ring, median, p95, long intervals, work, idle and old kernels')
