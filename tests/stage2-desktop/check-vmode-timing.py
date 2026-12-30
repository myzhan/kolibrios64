#!/usr/bin/env python3
"""Check VMODE's ring wrap, percentiles, per-path confirmation, keyboard and click handling."""
from pathlib import Path
import os
import subprocess
import tempfile


HOST = r"""
#include <assert.h>
#include <string.h>
#include "vmode.c"

unsigned pixels[WIDTH*HEIGHT];
static unsigned checked, scenario, toggle, reads;
long native_call(long service, long op, long cmd, long dest, long bytes)
{
    assert(service == SYS_SYSTEM && op == DISPLAY_MODE);
    if (cmd == 13) { assert(dest == (toggle == 0)); ++toggle; return 0; }
    assert(dest == (long)&stats);
    if (cmd==16) {
        assert(bytes==6736);
        if (scenario) return -7;
        /* Reuse the wrapped frame data below with a vector bitset. */
        cmd=14;
        bytes=3136;
    }
    if (cmd==15) {
        assert(bytes==6728);
        if (scenario<4) return -7;
        ++reads;
        stats = (struct Samples){ .count=68, .period=100000, .hz=6000000 };
        if (scenario==5) return 0;
        stats.uploads=67;
        for (unsigned i=0; i<64; ++i) {
            struct Upload *u=&stats.upload[(3+i)&63];
            u->input=2048;
            u->written=i ? 1024 : 0;
            u->dense_kib=i==63;
            u->helpers=i==63 ? 3 : i==31;
            u->validate=(i>=32 ? 9 : 1)*6000;
            u->copy=(i>=32 ? 1 : 9)*6000;
            u->damage=3000;
            u->end=100000;
            u->next_frame=64;
        }
        stats.ring[0].end=130000;
        stats.upload[63].next_frame=68; /* still pending */
        stats.upload[0].next_frame=3;   /* overwritten */
        stats.ring[3].end=9999999;
        stats.upload[1].next_frame=65;  /* backward timestamp */
        stats.ring[1].end=90000;
        stats.upload[2].next_frame=4;   /* oldest surviving submission */
        stats.ring[4].end=250000;
        return 0;
    }
    if (cmd==14) {
        assert(bytes==3136);
        if (scenario==1 || scenario==2) return -7;
    } else {
        assert(cmd==11 && bytes==3104 && (scenario==1 || scenario==2));
        assert(!stats.drag.paints && !stats.drag.candidates);
    }
    ++reads;
    if (scenario == 1) return -7;
    if (scenario == 3) {
        stats = (struct Samples){ .count=8, .period=100000, .hz=6000000 };
        stats.drag=(struct Drag){UINT32_MAX,UINT32_MAX,UINT64_MAX,UINT64_MAX};
        const unsigned delay[] = {10,5,0,20,25,19,30,0};
        const unsigned drag[] = {18,30,2,5,0,3,1,2};
        const unsigned flags[] = {8,24,24,8,24,24,8,0};
        for (unsigned i=0; i<8; ++i) {
            stats.ring[i].end=(i+1)*40*6000;
            stats.ring[i].motion=drag[i]*6000;
            stats.ring[i].flags=flags[i] | ((uint64_t)delay[i]*6000<<16);
        }
        return 0;
    }
    stats = (struct Samples){ .count=71, .period=100000, .hz=6000000 };
    if (!scenario) stats.avx2_frames=0x8000000000000081ULL;
    if (!scenario) stats.drag=(struct Drag){5,3,50000000000ULL,29550000000ULL};
    for (unsigned i=0; i<64; i++) {
        unsigned slot=(i+7)%64;
        struct Sample *s=&stats.ring[slot];
        s->end=100000*(i+1+(i>=40));
        s->compared=i*1024+1;
        s->compose=(64-i)*6000;
        s->submit=6000;
        s->motion=(scenario == 2 || i == 15) ? 0 : 12000;
        s->flags=5 | ((i==57 ? 3 : 0)<<8);
        if (!scenario) s->flags |= 128 | ((i==61 ? 2u : 0u)<<5);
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
    if (paths==2) {
        if (x==16 && y==46) {
            assert(!strcmp(s,scenario==4 ? "Calls 64    No writes 1    Parallel 2    Peak helpers 3" :
                                          "Calls 0    No writes 0    Parallel 0    Peak helpers 0"));
            checked|=1;
        }
        if (x==262 && y==108) {assert(!strcmp(s,scenario==4 ? "1.0 ms" : "No samples")); checked|=2;}
        if (x==412 && y==134) {assert(!strcmp(s,"9.0 ms")); checked|=4;}
        if (x==412 && y==160) {assert(!strcmp(s,"0.5 ms")); checked|=8;}
        if (x==412 && y==186) {assert(!strcmp(s,"10.5 ms") && c==ACCENT); checked|=16;}
        if (x==412 && y==212) {assert(!strcmp(s,"5.0 ms")); checked|=32;}
        if (x==16 && y==242) {
            assert(!strcmp(s,scenario==4 ? "Input 128 KiB   Wrote 63 KiB   Bulk 1 KiB" :
                                           "Input 0 KiB   Wrote 0 KiB   Bulk 0 KiB"));
            checked|=64;
        }
        if (x==16 && y==266) {
            assert(!strcmp(s,scenario==4 ? "Next submit pairs 60/63" : "Next submit pairs 0/0"));
            checked|=128;
        }
        return;
    }
    if (scenario>=4) return;
    if (paths) {
        if (x==16 && y==266) {
            const char *expected = scenario==2 ? "Last drag   No tiled client data" :
                scenario==3 ? "Last drag   Reuse 4294967295/4294967295   Skipped 100.0% of bytes" :
                              "Last drag   Reuse 3/5   Skipped 59.1% of bytes";
            assert(!strcmp(s,expected) && c==(scenario==2 ? INK : ACCENT));
            checked |= 2048;
        }
        if (scenario == 3) {
            if (x==16 && y==46) {
                assert(!strcmp(s,"Confirmed / submitted    CPU 3/3    GPU 3/4"));
                checked |= 1;
            }
            if (x==262 && y==160) { assert(!strcmp(s,"28.0 ms")); checked |= 2; }
            if (x==412 && y==160) { assert(!strcmp(s,"31.0 ms") && c==ACCENT); checked |= 4; }
            if (x==412 && y==186) { assert(!strcmp(s,"35.0 ms") && c==RED); checked |= 8; }
            if (x==262 && y==212) { assert(!strcmp(s,"35.0 ms")); checked |= 16; }
            if (x==412 && y==212) { assert(!strcmp(s,"51.0 ms") && c==RED); checked |= 32; }
            if (x==16 && y==242) {
                assert(!strcmp(s,"Confirmed drags    CPU 3    GPU 2    Intervals 2"));
                checked |= 64;
            }
        } else if (x==262 && y==160) {
            assert(!strcmp(s,scenario==2 ? "No samples" : "36.0 ms"));
            checked |= 128;
        }
        return;
    }
    if (x==456 && y==46) {
        assert(!scenario && c==ACCENT && !strcmp(s,"AVX2 3/64"));
        checked |= 4096;
    }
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
    if (x==16 && y==258) {
        assert(!strcmp(s, scenario==2 ? "Deferred 0    Peak helpers   Compose --   Output 3" :
                                       "Deferred 0    Peak helpers   Compose 2   Output 3"));
        checked |= 128;
    }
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
        assert(key(0x3920, GOP));
        checked=0;
        draw();
        assert(checked==(scenario==1 ? 64 : scenario==2 ? 1471 : 1983+4096));
        unsigned before=reads;
        checked=0;
        assert(key(0x0f09, GOP) && paths);
        draw();
        assert(checked==(scenario==1 ? 0 : 2176) && reads==before);
        click(206 | 16<<16);
        if (!scenario) {
            assert(paths==2 && have_vectors && have_uploads);
            click(206 | 16<<16);
        }
        assert(!paths);
    }
    checked=0;
    click(206 | 16<<16);
    assert(paths && key(0x3920, GOP));
    draw();
    assert(checked==2175 && reads==4);
    assert(key(0x0100, GOP) && !timing);
    scenario=4;
    assert(key(0x5700,GOP) && timing);
    draw();
    assert(have_uploads && reads==5);
    click(206 | 16<<16);
    assert(paths==1);
    checked=0;
    assert(key(0x0f09,GOP) && paths==2);
    draw();
    assert(checked==255 && reads==5);
    scenario=5;
    checked=0;
    assert(key(0x3920,GOP));
    draw();
    assert(checked==195 && reads==6);
    click(206 | 16<<16);
    assert(!paths && key(0x0100, GOP) && !timing);
    click(192 | 18<<16);
    assert(timing);
    click(406 | 18<<16);
    assert(!timing);
    scanout=3840 | 2160<<16;
    display_info.flags=GOP | INTEL_DP | VIEWPORT | FLIP_WANTED;
    display_info.flags |= CPU_FLIP_ONLY;
    key(0x3000,GOP);
    click(410 | 214<<16);
    assert(!toggle);
    display_info.flags &= ~CPU_FLIP_ONLY;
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
        print('PASS VMODE timing, AVX2 frame count, independent composition and output peaks, wrapped ring, median, p95, paired CPU/GPU flip latency, upload stages and sequence pairing, missing confirmations, idle and old kernels')
