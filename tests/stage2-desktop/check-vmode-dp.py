#!/usr/bin/env python3
"""Run VMODE's real event loop against a host DisplayPort and PCM fixture."""
import os
from pathlib import Path
import subprocess
import tempfile

APP = Path(__file__).resolve().parents[2] / 'user/vmode'
CASES = '''F8_PLAY CLICK_PLAY SYNC_THEN_PLAY TIMEOUT NO_DEVICE OTHER_OWNER QUEUED
           MUTED ZERO_VOLUME F7_OFF F8_CANCEL WINDOW_CLOSE LINK_LOSS WRITE_FAIL DMA_FAIL PENDING_FAIL
           KEY_RELEASE PLAIN_GOP OUTSIDE HPD_LOW POWER_LOST NO_CAD LEGACY_WAIT'''.split()
HOST = r'''
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include "vmode.c"

unsigned pixels[WIDTH*HEIGHT];
enum scenario { /*CASES*/ };
static enum scenario scenario;
static long now, volume = 8;
static int route = 3, enabled, disabled, writes, stops, pending, elapsed_frames;
static int waits, interrupted, volume_queries;
static int drew_failure, drew_button, drew_left, drew_right, drew_done, drew_reason;
static unsigned event = 0x4200;

long query_display(struct Display *p)
{
    p->flags = GOP | (scenario == PLAIN_GOP || scenario == POWER_LOST ? 0 : INTEL_DP);
    return 3840 | 2160<<16;
}

long query_dp_link(struct DpLink *p)
{
    assert(scenario != PLAIN_GOP);
    p->path = 1 | 4<<8 | 8<<16;
    p->clock_khz = 540000;
    p->status = 7;
    return 60000;
}

unsigned key_event(void) { return event; }
unsigned click_event(void) { return (scenario == OUTSIDE ? 15 : 16) | 289<<16; }
void present(unsigned w, unsigned h) { assert(w == WIDTH && h == HEIGHT); }

void draw_text(unsigned x, unsigned y, unsigned color, const char *s)
{
    (void)color;
    assert(x < WIDTH && y < HEIGHT);
    if (!strncmp(s, "F7 DP audio: ", 13)) {
        assert(x == 16 && y == 268 && strlen(s) <= 40);
        if (scenario == HPD_LOW) assert(!strcmp(s+13, "HPD low"));
        if (scenario == POWER_LOST) assert(!strcmp(s+13, "power well off"));
        if (scenario == NO_CAD) assert(!strcmp(s+13, "no display codec"));
        if (scenario == LEGACY_WAIT) assert(!strcmp(s+13, "waiting for link"));
        drew_reason = 1;
    }
    if (strncmp(s, "F8", 2)) return;
    assert(strlen(s) <= 38);
    if (!strcmp(s, "F8  PCM #3 -1") && scenario == WRITE_FAIL) drew_failure = 1;
    if (!strcmp(s, "F8  BDL error #1 -9 0010") && scenario == DMA_FAIL) drew_failure = 1;
    if (!strcmp(s, "F8  FIFO error #4 -9 0208") && scenario == PENDING_FAIL) drew_failure = 1;
    drew_button = 1;
    if (strstr(s, "Left")) drew_left = 1;
    if (strstr(s, "Right")) {
        assert(writes - pending >= 24);
        drew_right = 1;
    }
    if (strstr(s, "Repeat")) {
        assert(writes == 48 && pending == 0);
        drew_done = 1;
    }
}

static void check_pcm(const int16_t *data, long bytes, long channels)
{
    assert(data && bytes == 4096 && channels == 2 && writes < 48);
    assert(route == 3 && volume == 8 && pending < 4 && !interrupted);
    int side = writes / 24, sound = writes % 24 < 20;
    int previous = 0, crossings = 0, peak = 0;
    for (int i = 0; i < 1024; ++i) {
        int value = data[2*i + side];
        assert(data[2*i + 1-side] == 0);
        if (!sound) assert(value == 0);
        if (previous <= 0 && value > 0) ++crossings;
        if (abs(value) > peak) peak = abs(value);
        previous = value;
    }
    /* The 48 kHz interface carries sixteen 750 Hz cycles per block. */
    if (sound) {
        assert(crossings * 48000 == 750 * 1024);
        assert(peak == 4096);
    }
}

static long poll_panel(long mask, long ticks)
{
    assert(mask == (KEY | CLICK | CLOSE) && ++waits < 700);
    if (waits == 1)
        return scenario == CLICK_PLAY || scenario == OUTSIDE ? CLICK : KEY;
    if (ticks > 1) return CLOSE;  /* VMODE returned to its idle wait. */
    assert(ticks == 1);
    now += 10000000;
    if (scenario == SYNC_THEN_PLAY && waits == 6) route = 3;
    if (!interrupted && writes >= 8) {
        switch (scenario) {
        case F7_OFF: case F8_CANCEL:
            interrupted = writes;
            event = scenario == F7_OFF ? 0x4100 : 0x4200;
            return KEY;
        case WINDOW_CLOSE:
            interrupted = writes;
            return CLOSE;
        case LINK_LOSS:
            interrupted = writes;
            route = 2;
            break;
        default: break;
        }
    }
    /* Drain 480 frames every 10 ms. Leave a full queue between polls. */
    if (pending && (elapsed_frames += 480) >= 1024) {
        elapsed_frames -= 1024;
        --pending;
    }
    return 0;
}

long native_call(long service, long op, long a, long b, long c)
{
    if (service == SYS_WAIT) return poll_panel(op, a);
    assert(service == SYS_SYSTEM);
    switch (op) {
    case PLACE: case TITLE: case CLOSE_EVENTS: return 0;
    case SCREEN_INFO: return 1024 | 768<<16;
    case DISPLAY_MODE: assert(a == LIMIT_GET); return 3840 | 2160<<16;
    case 164: return now;
    case 220:  /* SYSTEM_HDA_DP */
        if (a == 5) {
            assert(!stops);
            if (scenario == DMA_FAIL) return 0x001006;
            if (scenario == PENDING_FAIL) return 0x020805;
            assert(scenario == WRITE_FAIL);
            return -7;
        }
        if (a == 4) {
            if (scenario == PLAIN_GOP) return 0;
            if (scenario == POWER_LOST) return 0x51601;
            if (scenario == HPD_LOW) return 0x52e01;
            if (scenario == NO_CAD) return 0x16e05;
            if (scenario == LEGACY_WAIT) return -7;
            return route;
        }
        assert(scenario != PLAIN_GOP);
        if (a == 1) {
            ++enabled;
            if (scenario == NO_DEVICE) return -1;
            if (!route) route = 2;
        } else if (a == 2) {
            assert(!pending);
            ++disabled;
            route = 0;
        } else assert(!a);
        return route;
    case 80:  /* SYSTEM_PCM_VOLUME. Never change the user's volume. */
        assert(a == 0);
        ++volume_queries;
        return volume;
    case 62:  /* SYSTEM_PCM_PENDING */
        assert(route == 3);
        if (scenario == PENDING_FAIL && writes) return -9;
        if (scenario == OTHER_OWNER) return -12;
        if (scenario == QUEUED) return 1;
        return pending;
    case 61:  /* SYSTEM_PCM_WRITE */
        check_pcm((const int16_t *)a, b, c);
        if (scenario == DMA_FAIL) return -9;
        if (scenario == WRITE_FAIL && writes == 2) return -1;
        ++writes;
        ++pending;
        return b;
    case 81:  /* SYSTEM_PCM_STOP */
        assert(writes > 0);
        ++stops;
        pending = 0;
        return 0;
    default: abort();
    }
}

int main(int argc, char **argv)
{
    assert(argc == 2);
    scenario = atoi(argv[1]);
    if (scenario == SYNC_THEN_PLAY || scenario == NO_DEVICE) route = 0;
    if (scenario == TIMEOUT) route = 1;
    if (scenario == MUTED) volume |= 1L<<32;
    if (scenario == ZERO_VOLUME) volume = 0;
    if (scenario == KEY_RELEASE) event = 0xc200;
    if (scenario >= HPD_LOW) event = 0xc200;
    if (scenario == LEGACY_WAIT) route = 1;
    assert(vmode_main() == 0);
    assert(!pending && drew_button == (scenario != PLAIN_GOP && scenario != POWER_LOST));
    assert(drew_reason == (scenario != PLAIN_GOP));
    assert(disabled == (scenario == F7_OFF));
    assert((volume_queries != 0) == (scenario < KEY_RELEASE));
    if (scenario <= SYNC_THEN_PLAY) {
        assert(writes == 48 && !stops && drew_left && drew_right && drew_done);
        assert(enabled == (scenario == SYNC_THEN_PLAY));
    } else if (scenario >= F7_OFF && scenario <= LINK_LOSS) {
        assert(interrupted && writes == interrupted && stops == 1 && !drew_done);
    } else if (scenario == DMA_FAIL) {
        assert(!writes && !stops && !drew_done && drew_failure);
    } else if (scenario == PENDING_FAIL) {
        assert(writes == 4 && stops == 1 && !drew_done && drew_failure);
    } else if (scenario == WRITE_FAIL) {
        assert(drew_failure);
        assert(writes == 2 && stops == 1 && !drew_done);
    } else {
        assert(!writes && !stops && !drew_left && !drew_right && !drew_done);
        if (scenario == TIMEOUT) assert(now >= 6000000000L);
        if (scenario == NO_DEVICE) assert(enabled == 1);
        if (scenario == MUTED || scenario == ZERO_VOLUME) assert(!enabled);
    }
}
'''


def main():
    with tempfile.TemporaryDirectory(prefix='k64-vmode-dp.') as tmp:
        binary = Path(tmp)/'vmode-dp'
        subprocess.run([os.environ.get('CLANG', 'clang'), '-std=c11', '-O2', '-Wall',
                        '-I', APP, '-x', 'c', '-', '-o', binary],
                       input=HOST.replace('/*CASES*/', ','.join(CASES)), text=True, check=True)
        for i, name in enumerate(CASES):
            try:
                subprocess.run([binary, str(i)], check=True, timeout=5)
            except (subprocess.SubprocessError, OSError) as exc:
                raise RuntimeError('VMODE DP scenario '+name) from exc
        print('PASS VMODE DP', len(CASES), 'host cases, F8/click, stereo PCM and cancellation')


if __name__ == '__main__':
    main()
