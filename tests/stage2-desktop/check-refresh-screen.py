#!/usr/bin/env python3
"""Verify Refresh Screen repairs GOP output damage outside the canvas."""
import argparse
from pathlib import Path
import re
import runpy
import tempfile


here = Path(__file__).resolve().parent
hardware = runpy.run_path(str(here / 'check-hardware-boot.py'))
desktop = runpy.run_path(str(here / 'demo-session.py'))
root = desktop['ROOT']
x, y = 700, 180


def maximized_fixture():
    """Cross-check packed and scaled blits against nearest-neighbor sampling."""
    cases = []
    for w, h in [(19, 11), (5, 3), (33, 20), (1, 1), (19, 1)]:
        fw = max(1, min(19, w*11//h))
        fh = max(1, min(11, h*19//w))
        left, top = 4+(19-fw)//2, 27+(11-fh)//2
        rows = 0 if (fw, fh) == (w, h) else min(h, fh)
        for mode in ('WINDOW_COMPOSITE_OPAQUE', 'WINDOW_COMPOSITE_OR'):
            cases.append(f'        dd {w},{h},{mode},{rows}')
            pixels = [0xaa004000] * (32*40)
            for y in range(fh):
                for x in range(fw):
                    index = (y*h//fh)*w + x*w//fw + 1
                    base = 0xaa004000 if mode == 'WINDOW_COMPOSITE_OR' else 0x55000000
                    pixels[(top+y)*32+left+x] = base | index
            for i in range(0, len(pixels), 32):
                cases.append('        dd ' + ','.join(map(hex, pixels[i:i+32])))
    return (here/'maximized-client-fixture.inc').read_text().replace(
        '; GENERATED_CASES', '\n'.join(cases))


def scale_fixture():
    """Test the inverse projection against forward sampling, including discarded pixels."""
    cases = []
    for w, h, x1, y1, x2, y2 in [
        (5, 3, 1, 1, 4, 3), (5, 3, 4, 0, 5, 1), (1, 1, 0, 0, 1, 1),
        (33, 20, 1, 1, 5, 8), (33, 20, 2, 2, 3, 3), (33, 20, 32, 19, 33, 20),
        (1, 19, 0, 5, 1, 16), (18, 1, 0, 0, 18, 1), (18, 10, 2, 1, 7, 3),
    ]:
        fw = max(1, min(19, w*11//h))
        fh = max(1, min(11, h*19//w))
        left, top = 4+(19-fw)//2, 27+(11-fh)//2
        pixels = [0xaa004000] * (32*40)
        copied = 0
        for y in range(fh):
            for x in range(fw):
                sx, sy = x*w//fw, y*h//fh
                if x1 <= sx < x2 and y1 <= sy < y2:
                    pixels[(top+y)*32+left+x] = 0x55000001+sy*w+sx
                    copied += 4
        cases.append(f'        dd {w},{h},{x1},{y1},{x2},{y2},{copied}')
        cases.extend('        dd ' + ','.join(map(hex, pixels[i:i+32]))
                     for i in range(0, len(pixels), 32))
    return (here/'scale-damage-fixture.inc').read_text().replace(
        '; GENERATED_SCALE', '\n'.join(cases))


def damage_fixture():
    """Reference the union of dirty client bounds minus opaque windows."""
    pixels = [0xaa004000] * (32*40)
    for y in range(25, 38):
        for x in range(3, 28):
            if not ((3 <= x < 8 and 25 <= y < 28) or (22 <= x < 28 and 33 <= y < 38)
                    or (8 <= x < 26 and 28 <= y < 30) or (15 <= x < 17 and 25 <= y < 38)):
                continue
            if ((18 <= x < 24 and y < 30) or (6 <= x < 12 and y < 29)
                    or (9 <= x < 15 and y < 34)):
                continue
            pixels[y*32+x] = 0x55000000 + (y-24)*28 + x
    rows = ['        dd ' + ','.join(map(hex, pixels[i:i+32]))
            for i in range(0, len(pixels), 32)]
    return (here/'client-damage-fixture.inc').read_text().replace(
        '; GENERATED_DAMAGE', '\n'.join(rows))


def clock_fixture():
    """Use real runtime clock code with deterministic register inputs."""
    timer = (root/'kernel/drivers/platform/lapic-frame-clock.inc').read_text()
    timer = timer[timer.index('desktop_frame_interrupt:'):]
    clock = (root/'kernel/video/frame-clock.inc').read_text().split('video_frame_record:')[0]
    source = re.sub(r'\b(?:desktop|video|cfl|irq)_\w+', r'fc_\g<0>', timer+clock)
    source, writes = re.subn('lapic_write rsi,IRQ_LAPIC_INIT_COUNT,eax',
                             'mov     [fc_lapic],eax', source)
    source, reads = re.subn(r'lfence\s+rdtsc\s+shl +rdx,32\s+or +rax,rdx',
                            'mov     rax,[fc_now]', source)
    assert (writes, reads) == (2, 3)
    return (here/'frame-clock-fixture.inc').read_text() + source


def check(art, bin_dir, disk):
    fixture = hardware['fixture_kernel'](art, bin_dir, [
        ('app/data.inc', 'app_window_row:', '''fixture_client rb window_height-window_mode+4
align 4
fixture_resampled dd 0
fixture_client_target rd 32*40
fixture_drag_target rd 64*80
fixture_tile_copied dd 0
fixture_overlay_paints dd 0
fixture_title_hits dd 0
fixture_title_draws dd 0
fixture_title_pixels rd 200*24
fixture_tile_pixels rd 3835*19
fixture_tile_canvas rd 3840*24
FIXTURE_BYTES = window_behind-task_status+8
fixture_layers rb 4*FIXTURE_BYTES
REPLAY_BYTES = task_keys-task_status
fixture_replay_windows rb 2*REPLAY_BYTES
app_window_row:'''),
        ('app/window.inc', 'app_window_draw_client:', maximized_fixture() + scale_fixture() + damage_fixture() + clock_fixture()
         + (here/'cursor-edge-fixture.inc').read_text()
         + (here/'sparse-damage-fixture.inc').read_text()
         + (here/'client-tiles-fixture.inc').read_text()
         + (here/'window-replay-fixture.inc').read_text()
         + (here/'drag-cache-fixture.inc').read_text() + 'app_window_draw_client:'),
        ('app/window.inc', '        mov     r11d,eax\n        imul    eax, [rbp + window_width]',
         '        inc     dword [fixture_resampled]\n        mov     r11d,eax\n        imul    eax, [rbp + window_width]'),
        ('app/skin.inc', 'app_skin_draw:', 'app_skin_draw:\n        inc     dword [fixture_title_draws]'),
        ('app/window-drag.inc', '        call    app_client_span',
         '        inc     dword [fixture_title_hits]\n        call    app_client_span'),
        ('app/window-overlay.inc', 'app_overlay_fill:',
         'app_overlay_fill:\n        inc     dword [fixture_overlay_paints]'),
        ('app/window-tiles.inc', '.copy:', '''.copy:
        lea     ecx,[r8*4]
        add     [fixture_tile_copied],ecx'''),
        ('desktop/desktop.inc', 'call    video_boot_desktop',
         'call    video_boot_desktop\n        call    fixture_cursor_edges\n        call    fixture_sparse\n        call    fixture_clock\n        call    fixture_client_tiles\n        call    fixture_drag_cache\n        call    fixture_maximized\n        call    fixture_scale_damage\n        call    fixture_replay'),
        ('video/data.inc', 'video_gop_seeded:       db 0',
         'test_gop_corrupted:      db 0\nvideo_gop_seeded:       db 0'),
        ('drivers/video/gop-framebuffer.inc',
         '        jmp     video_gop_present\n.out:',
         f'''        sub     rsp, 40
        call    video_gop_present
        add     rsp, 40
        cmp     byte [test_gop_corrupted], 0
        jne     .out
        mov     byte [test_gop_corrupted], 1
        mov     eax, [video_gop_fit_height]
        imul    eax, {y}
        xor     edx, edx
        mov     ecx, VIDEO_ST_HEIGHT
        div     ecx
        imul    eax, [video_gop_pitch]
        imul    edx, [video_gop_fit_width], {x}
        shr     edx, 10
        add     eax, edx
        mov     rdx, [video_gop_origin]
        mov     dword [rdx + rax*4], 0x00ff00ff
.out:'''),
    ])
    serial = art / 'serial.log'
    backing = (root / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    offset = (1024*y + x)*4
    original = backing[offset:offset + 3][::-1]

    def pixel(frame):
        return hardware['crop'](frame, x, y, 1, 1)

    with hardware['machine'](art, fixture, disk, memory=384, serial=f'file:{serial}'):
        hardware['wait_frame'](art, 'gop-damage',
                               lambda frame: pixel(frame) == b'\xff\x00\xff')
        assert b'CURSOR-EDGE-OK' in serial.read_bytes()
        print('PASS all 216 software cursor edge positions, reflections, damage and background restoration')
        assert b'MOTION-CACHE-OK' in serial.read_bytes()
        print('PASS 11 cached title moves, ink change, recapture and release')
        print('PASS grab translation reuse, live owner updates, background writes, slot wrap and dock crossings')
        assert b'OVERLAY-OK' in serial.read_bytes()
        print('PASS nested panels, popup, hidden client update, dock caption, notice expiry, stale cache and bar')
        assert b'STACK-REPLAY-OK' in serial.read_bytes()
        print('PASS stack replay, maximized margins, occluded updates to a moving grab and fallback')
        assert b'SCALE-DAMAGE-OK' in serial.read_bytes()
        print('PASS 9 projected source rectangles, repeated rows, discarded pixels, exact writes and padding')
        assert b'MAXIMIZED-CLIENT-OK' in serial.read_bytes()
        assert b'FRAME-CLOCK-OK' in serial.read_bytes()
        print('PASS 60 grants for 1000 requests, 100 OS ticks, 900 short wakes, idle, late frames and stalled clocks')
        assert b'SPARSE-DAMAGE-OK' in serial.read_bytes()
        print('PASS 4K sparse rows, closest-gap overflow and two-buffer history')
        assert b'CLIENT-TILES-OK' in serial.read_bytes()
        print('PASS 4K pitch, clipped tiles, equal repaint, 1644 sparse copy bytes, dense frame and padding')
        assert b'DRAG-CACHE-OK' in serial.read_bytes()
        print('PASS 64 coalesced pointer reversals, rolling background cache, overlap, wrap, disjoint moves and resize fallback')
        assert b'CLIENT-DAMAGE-OK' in serial.read_bytes()
        print('PASS disjoint and crossing damage, overlapping layers, shade and transparency fallback')
        print('PASS maximized opaque and OR clients, native copy, repeated rows, reduction and clipping')
        ui = desktop['Desktop'](art)
        ui.click(32, 754)
        ui.click(100, 699)
        # The deliberately damaged physical pixel violates the uniform
        # 2x2 scaling required by Desktop.open_run(). Read only the prompt.
        label = 'Open a program'
        prompt = hardware['glyph_line'](label, bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
        hardware['wait_frame'](art, 'refresh-run', lambda frame: any(
            hardware['crop'](frame, left, top, len(label)*8, 16) == prompt
            for left, top in ((214, 252), (342, 372), (342, 368))))
        for key in 'refrscrn':
            ui.key(key)
        hardware['wait_frame'](art, 'damage-survives-run',
                               lambda frame: pixel(frame) == b'\xff\x00\xff')
        ui.key('ret')
        hardware['wait_frame'](art, 'restored-gop-pixel',
                               lambda frame: pixel(frame) == original)
    print('PASS Refresh Screen forces a full GOP write with an unchanged canvas')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', required=True, type=Path)
    parser.add_argument('--disk', type=Path, default=root / 'build/fs-v1/disk-desktop.img')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-refresh-test-', dir='/tmp') as directory:
        check(Path(directory), args.bin_dir.resolve(), args.disk.resolve())
