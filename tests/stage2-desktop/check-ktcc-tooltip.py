#!/usr/bin/env python3
"""Exercise the KTCC BoxLib tooltip list on an actual client window."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
runtime = setup['RUNTIME']
TCC = '/KOLIBRIOS/DEVELOP/TCC/'
LEFT, TOP = 215, 100 + 24

CLIENT = r'''
#include <sys/ksys.h>
#include <clayer/tooltip.h>
#include <assert.h>

static tooltip blue = {"Blue", NULL, 236, 76, 20, 48, 0x110000ff, 0xfff473, 35};
static tooltip red = {"Red widget\r\rline 3\rfinal", &blue, 40, 80, 20, 48,
                      0x10000000, 0xfff473, 100};

int main(void)
{
    tooltip second = {0};
    tooltip first = {"Test", &second, 1, 2, 3, 4, 0, 0, 1};
    assert(!tooltip_init(&first) && !first.video && !second.video);
    second.txt = "a\xc3\x9f";
    second.col_txt = 0x30000000;
    assert(tooltip_init(&first));
    assert(first.video_w == 24 && first.video_h == 9);
    assert(second.video_w == 16 && second.video_h == 16);
    tooltip_delete(&first);
    assert(tooltip_init(&red));
    assert(red.video_w == 80 && red.video_h == 64 && red.video && blue.video);
    assert(blue.video_w == 64 && blue.video_h == 32);
    _ksys_set_event_mask(KSYS_EVM_REDRAW | KSYS_EVM_BUTTON | KSYS_EVM_KEY |
                         KSYS_EVM_MOUSE | KSYS_EVM_MOUSE_FILTER);
    for (;;) {
        switch (_ksys_wait_event_timeout(4)) {
        case KSYS_EVENT_REDRAW:
            _ksys_start_draw();
            _ksys_create_window(215, 100, 320, 152, "Tooltips", 0x336644, 0x34);
            _ksys_draw_bar(40, 20, 80, 48, 0xff0000);
            _ksys_draw_bar(236, 20, 76, 48, 0x0000ff);
            _ksys_draw_bar(0, 83, 320, 18, 0x553377);
            _ksys_end_draw();
            break;
        case KSYS_EVENT_MOUSE:
            tooltip_mouse(&red);
            break;
        case KSYS_EVENT_NONE:
            tooltip_test_show(&red);
            if (red.video_y) {
                assert(_ksys_get_tick_count() - red.tm_strt >= red.tm_wait);
                assert(!blue.video_y);
            }
            break;
        case KSYS_EVENT_KEY:
            if (_ksys_get_key().code == 'd') {
                tooltip_delete(&red);
                assert(!red.video && !blue.video && !red.video_y && !blue.video_y);
                _ksys_draw_bar(4, 4, 8, 8, 0x00ff00);
            }
            break;
        case KSYS_EVENT_BUTTON:
            if (_ksys_get_button() == 1) {
                tooltip_delete(&red);
                return 0;
            }
        }
    }
}
'''


def area(frame, x, y, w, h):
    start = 3 * (1024 * (TOP + y) + LEFT + x)
    return b''.join(frame[pos:pos + w * 3] for pos in range(start, start + 3072 * h, 3072))


def clipped_double_text(text, width, ink, paper):
    # At 2x, the 32-bit gui/font.inc drawChar adds one corner pixel
    # on a diagonal edge, or both rows for a tall diagonal. Keep the
    # edge decisions within each glyph and clip only after scaling.
    glyphs = runtime['glyph_line'](text, b'1', b'0')

    def pixel(px, py):
        start = px // 16 * 8
        x, y = px % 16 // 2, py // 2

        def filled(i, j):
            return (0 <= i < 8 and 0 <= j < 16 and
                    glyphs[j * len(text) * 8 + start + i] == ord('1'))

        if filled(x, y):
            return ink
        dx = 1 if px % 2 else -1
        if not filled(x + dx, y):
            return paper
        for dy in (-1, 1):
            if not filled(x, y + dy):
                continue
            if filled(x + dx, y + dy) and (filled(x - dx, y + dy) or filled(x + dx, y - dy)):
                continue
            if (dy == 1) == bool(py % 2):
                return ink
            if (filled(x + dx, y - dy) and not filled(x + dx, y + dy) and
                    not filled(x, y - dy) and not filled(x + dx, y - 2 * dy) and
                    not filled(x - dx, y - 2 * dy)):
                return ink
        return paper

    return b''.join(pixel(x, y) for y in range(32) for x in range(width))


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    archive = TCC + 'LIB/LIBBOX_LIB.A'
    paths = {'/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN', archive}
    manifest = {p: f for p, f in files.items() if p in paths or p.startswith(TCC + 'INCLUDE/')}
    (work / 'tip.c').write_text(CLIENT)
    manifest['/TIP.C'] = work / 'tip.c'
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work / 'vm'
    yellow, black, blue = bytes.fromhex('fff473'), bytes(3), bytes.fromhex('0000ff')
    red_rect, blue_rect = (54, 54, 80, 64), (280, 54, 40, 32)
    red_text = b''.join(runtime['glyph_line'](s.ljust(10), black, yellow)
                        for s in ('Red widget', '', 'line 3', 'final'))
    # The second tooltip is drawn at 2x scale, clipped by the client edge.
    blue_text = clipped_double_text('Blue', blue_rect[2], blue, yellow)
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)
        run('tcc -Werror -MD /tip.c -lbox_lib -o /tip.bin')
        line('TCC: /tip.bin')
        line('[Program exited] Status 0')
        ui.key('esc')
        volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
        assert archive.encode() in volume.read('/TIP.D').upper().split()
        run('/tip.bin')

        def visible(f):
            return runtime['caption_at'](f, 'Tooltips', LEFT + 8, TOP - 20)

        initial = ui.wait('tooltip demo', lambda f: f if visible(f)
                          and area(f, 285, 65, 1, 1) == blue
                          and area(f, 60, 88, 1, 1) == bytes.fromhex('553377') else None)
        red_background = area(initial, *red_rect)
        blue_background = area(initial, *blue_rect)
        ui.move(LEFT + 54, TOP + 34)
        ui.wait('delayed background', lambda f: area(f, *red_rect) == red_background)
        ui.wait('multiline tooltip', lambda f: area(f, *red_rect) == red_text)
        ui.move(LEFT + 160, TOP + 30)
        ui.wait('restore after exiting red', lambda f: area(f, *red_rect) == red_background)
        print('PASS tooltip delay, blank line, multiline text and restoration over three colors')

        ui.move(LEFT + 280, TOP + 34)
        ui.wait('clipped, enlarged tooltip', lambda f: area(f, *blue_rect) == blue_text)
        runtime['monitor'](art, 'mouse_button 1')
        try:
            ui.wait('button hides tooltip', lambda f: area(f, *blue_rect) == blue_background)
        finally:
            runtime['monitor'](art, 'mouse_button 0')
        ui.move(LEFT + 160, TOP + 30)
        ui.move(LEFT + 280, TOP + 34)
        ui.wait('second hover', lambda f: area(f, *blue_rect) == blue_text)
        ui.key('d')
        ui.wait('delete while visible', lambda f: area(f, *blue_rect) == blue_background and
                area(f, 5, 5, 1, 1) == bytes.fromhex('00ff00'))
        ui.click(LEFT + 308, TOP - 12)
        ui.wait('closed', lambda f: not visible(f))
        print('PASS second tooltip, scaled clipping, click dismissal and visible deletion')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-tip.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
