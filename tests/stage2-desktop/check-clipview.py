#!/usr/bin/env python3
"""Check ClipView pagination, resize and per-slot TEXT and HEX actions."""
import argparse
from functools import lru_cache
from pathlib import Path
import runpy


desktop = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
glyph_line = desktop['runtime']['glyph_line']
FONT = (desktop['ROOT'] / 'user/charsets/fonts/Unicode-8x16.raw').read_bytes()
TITLE = 'ade8f4'
INK = 'e9edf2'
MUTED = 'acbccd'


@lru_cache(None)
def glyphs(value, ink, paper):
    return glyph_line(value, bytes.fromhex(ink), bytes.fromhex(paper))


def text(frame, x, y, value, ink=INK, paper='182532'):
    expected = glyphs(value, ink, paper)
    stride = len(value) * 24
    pos = 3 * (1024*y + x)
    return all(frame[pos+r*3072:pos+r*3072+stride] == expected[r*stride:(r+1)*stride]
               for r in range(16))


def check(art):
    ui = desktop['Desktop'](art)

    def viewer():
        ui.click(32, 754)
        ui.click(100, 492)
        ui.click(300, 544)
        ui.move(970, 670)
        ui.wait('ClipView', lambda f: text(f, 216, 238, 'Clipboard Viewer', TITLE))

    viewer()
    ui.wait('empty clipboard', lambda f: text(f, 452, 368, 'No data to show', MUTED))
    ui.key('esc')
    ui.click(32, 754)
    ui.click(100, 466)
    ui.click(300, 674)
    ui.wait('Base Converter', lambda f: text(f, 216, 242, 'Base Converter', TITLE))
    for value in [str(i) for i in range(10)] + ['423']:
        ui.key('ctrl-a')
        for ch in value:
            ui.key(ch)
        ui.key('ctrl-a')
        ui.key('ctrl-c')
    ui.key('esc')
    viewer()
    ui.wait('two pages', lambda f: text(f, 724, 238, '1', TITLE)
            and text(f, 772, 238, '2', TITLE))
    ui.click(670, 505)
    ui.move(970, 670)
    ui.wait('slot 10 actions', lambda f: text(f, 216, 278, '10')
            and text(f, 424, 278, '423') and text(f, 724, 238, '2', TITLE)
            and text(f, 704, 278, 'TEXT', TITLE) and text(f, 760, 278, 'HEX', TITLE))

    # With four slots per page, slot 10 moves to the third row on page 3.
    # Clicking the preview must still open that slot rather than slot 2.
    ui.drag((827,539),(700,360))
    ui.move(970,670)
    ui.wait('minimum size, page 3 of 3', lambda f: text(f,654,238,'3',TITLE)
            and text(f,702,238,'3',TITLE) and text(f,216,318,'10')
            and text(f,424,318,'423') and text(f,634,318,'TEXT',TITLE)
            and text(f,690,318,'HEX',TITLE))
    ui.click(435,322)
    ui.move(970,670)
    ui.wait('resized text preview',lambda f:text(f,216,291,'423'))
    ui.key('tab')
    ui.wait('resized hex preview',lambda f:text(f,216,291,'34 32 33'))
    ui.click(726,212)
    ui.wait('maximized hex preview',lambda f:text(f,24,91,'34 32 33'))
    ui.key('esc')
    ui.wait('all slots in the maximized client',lambda f:
            text(f,24,78,'0') and text(f,24,278,'10') and text(f,232,278,'423')
            and text(f,896,278,'TEXT',TITLE) and text(f,952,278,'HEX',TITLE))
    ui.click(988,12)
    ui.wait('restore returns to page 3',lambda f:text(f,424,318,'423'))
    ui.drag((757,419),(827,539))
    ui.move(970,670)
    ui.wait('slot 10 follows the original page size',lambda f:
            text(f,424,278,'423') and text(f,724,238,'2',TITLE))

    # Heed receives the complete C-- slot. Check 0x0f bytes, text type,
    # UTF-8 encoding and the three payload bytes. Avoid the caret at x+104.
    def hex_record(frame):
        for x, y in ((192, 224), (320, 344)):
            if (text(frame, x+18, y+279, 'Opened.', TITLE)
                    and text(frame, x+18, y+35, '/tmp0/1/CV', MUTED)
                    and text(frame, x+112, y+79, 'F')
                    and text(frame, x+497, y+79, '............423')
                    and all(text(frame, x+104+24*i, y+79, '00') for i in range(1, 12))):
                # Include the PID and serial suffix of the working file.
                pos = 3 * ((y+35)*1024 + x+18)
                return b''.join(frame[pos+3072*r:pos+3072*r+384*3] for r in range(16))

    paths = []
    for label in ('fresh temporary disk without /1', 'reuse of existing /tmp0/1'):
        ui.click(770, 285)
        ui.move(970, 670)
        paths.append(ui.wait('Heed opened a complete slot on ' + label, hex_record))
        ui.key('esc')
        ui.wait('return to second page', lambda f: text(f, 424, 278, '423'))
    assert paths[0] != paths[1], 'HEX reused the first working file'
    ui.click(714, 285)
    ui.move(970, 670)
    ui.wait('CEdit clipboard document', lambda f: text(f, 158, 150, '*Untitled', '000000', 'ffffff'))
    ui.key('end')
    ui.wait('CEdit opened only the selected text', lambda f: all(
        desktop['pixels'](f, [(199+8*i+c, 171+r)])[0] == tuple(bytes.fromhex(
            'cfd0d1' if FONT[ord(ch)*16+r] & (1 << c) else '25282d'))
        for i, ch in enumerate('423') for r in range(16) for c in range(8)))
    print('PASS ClipView empty state, resize, retained page, TEXT in CEdit and HEX container in Heed')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    check(parser.parse_args().art_dir)
