#!/usr/bin/env python3
"""Generate runtime assets from the original KolibriOS desktop sources."""

import argparse
import configparser
from pathlib import Path
import re
import struct

from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
WIDTH, HEIGHT, BAR_Y = 1024, 768, 740
CELL = 68
ACTIONS = {
    '/sys/file managers/kfm2': 107, '/sys/file managers/eolite': 108,
    '/sys/file managers/kfar': 105, 'file managers/eolite': 108,
    'file managers/kfm2': 107, 'file managers/kfar': 105,
    'calendar': 3, 'cpu': 4, 'run': 5, 'tinypad': 6,
    'terminal': 7, 'shell': 7,
    'timer': 8, 'develop/h2d2b': 9,
    'aclock': 10, 'demos/bcdclk': 11, 'develop/scancode': 12,
    '/kolibrios/develop/koldbg': 110,
    'develop/mtdbg': 106, 'network/synergyc': 109,
    'develop/clipview': 13, 'magnify': 14,
    'scrshoot': 15, 'easyshot': 16, 'zkey': 17, 'calcplus': 18, 'calc': 19,
    'develop/heed': 20, '/sys/develop/heed': 20,
    'develop/diff': 21, '/sys/develop/diff': 21,
    'search': 22, 'network/ping': 23, 'network/netstat': 24,
    'network/nslookup': 25, 'network/tftpc': 26,
    'network/netcfg': 27, 'develop/charsets': 28, 'syspanel': 29,
    'develop/pipet': 30,
    'media/palitra': 31,
    'media/kiv': 32, 'unz': 33, 'mykey': 34,
    'demos/plasma': 36, 'demos/unvwater': 37,
    'demos/movback': 38, 'demos/tube': 39,
    'demos/tinyfrac': 40,
    'demos/firework': 41,
    'demos/trantest': 42,
    'demos/web': 43,
    '3d/3dcube2': 44,
    'demos/eyes': 45,
    'demos/spiral': 46,
    'demos/budhbrot': 47,
    '3d/3dwav': 48,
    '/sys/example.asm': 49,
    '3d/crownscr': 50,
    '3d/ray': 51,
    '3d/free3d04': 52,
    'media/piano': 53,
    '/sys/games/15': 54,
    'allgames': 55,
    '/sys/games/flood-it': 56,
    '3d/gears': 57,
    '3d/view3ds': 58,
    '/sys/games/mine': 59,
    '/sys/games/pong3': 60,
    '/sys/games/gomoku': 61,
    '/sys/games/clicks': 62,
    '/sys/games/sudoku': 63,
    'end': 64, 'rdsave': 65, 'rtfread': 66, '/sys/games/pipes': 67, 'fb2read': 68, 'graph': 69, 'network/httpget': 70,
    'develop/cedit': 71, '/sys/develop/cedit': 71, 'docpack': 72, 'network/dl': 73,
    'network/webview': 74, '/sys/network/webview': 74, '/sys/welcome.htm': 75, '/sys/games/snake': 76, '/sys/games/tetris': 77,
    '/sys/games/flpybird': 78, '/sys/games/sw': 79, '/sys/games/dino': 80,
    'network/netsurf': 111,
    'network/telnet': 81,
    'network/ftpc': 82,
    '/sys/games/xonix': 83,
    '/sys/games/kosilka': 84,
    'kpack': 85,
    'app_plus': 88, '/sys/app_plus': 88,
    'develop/fasm': 87, '/sys/develop/fasm': 87,
    'media/animage': 86, '/sys/media/animage': 86,
    'develop/board': 35,
    'develop/dbgboard': 102, '/sys/develop/dbgboard': 102,
    'table': 89,
    'tmpdisk': 90, 'network/ftpd': 91,
    'media/iconedit': 92,
    '/kolibrios/media/imgf/imgf': 93,
    'network/ircc': 94,
    'media/midamp': 95,
    '/kolibrios/media/zsea/zsea': 96,
    '/sys/@reshare': 97,
    '/kolibrios/utils/kfm/kfm': 98,
    'network/vncc': 99,
    '/kolibrios/emul/e80/e80': 100,
    'media/pixie': 101,
    '/kolibrios/media/fplay': 103,
    '/kolibrios/utils/fnav/fnav': 104,
}
NAVIGATION = 256


def draw_text(frame, x, y, value, font):
    points = [(6 * col + dx, dy) for col, glyph in enumerate(value.encode('ascii'))
              for dy, row in enumerate(font[glyph * 9:glyph * 9 + 9])
              for dx in range(5) if row & (1 << dx)]
    for dx, dy in points:
        frame.putpixel((x + dx + 1, y + dy + 1), (0, 0, 0, 255))
    for dx, dy in points:
        frame.putpixel((x + dx, y + dy), (255, 255, 255, 255))


def emit_string(lines, label, value):
    raw = ','.join(str(byte) for byte in value.encode('ascii', errors='replace'))
    lines.append(f'{label} db {raw + "," if raw else ""}0')


def stock_runs(wallpaper, frame):
    """Store exact composited shortcut pixels, omitting unchanged wallpaper."""
    if len(frame) != WIDTH*HEIGHT*4 or len(wallpaper) != len(frame):
        raise ValueError('invalid stock frame dimensions')
    base, result = memoryview(wallpaper).cast('I'), memoryview(frame).cast('I')
    runs = bytearray()
    for y in range(BAR_Y):
        x = 0
        while x < WIDTH:
            i = y*WIDTH+x
            if base[i] == result[i]:
                x += 1
                continue
            start = x
            while x < WIDTH and base[y*WIDTH+x] != result[y*WIDTH+x]:
                x += 1
            runs.extend(struct.pack('<HHI', x-start, y, start*4))
            runs.extend(frame[i*4:(y*WIDTH+x)*4])
    return runs + bytes(4)


def overlay_runs(image):
    pixels = image.tobytes('raw', 'BGRA')
    stream = bytearray()
    for y in range(image.height):
        x = 0
        while x < WIDTH:
            start = y * WIDTH + x
            if pixels[start * 4 + 3] == 0:
                x += 1
                continue
            first = x
            while x < WIDTH and pixels[(y * WIDTH + x) * 4 + 3]:
                x += 1
            stream.extend(struct.pack('<II', start, x - first))
            stream.extend(pixels[start * 4:(y * WIDTH + x) * 4])
    stream.extend(struct.pack('<I', 0xffffffff))
    return stream


def action_for(target):
    # icon.ini uses absolute /SYS paths for some MENU.DAT relative targets.
    return ACTIONS.get(target, ACTIONS.get(target.removeprefix('/sys/'), 0))


def native_targets():
    # ACTIONS uses the same one-based indices as the kernel launch catalog.
    app = (ROOT / 'kernel/app/app.inc').read_text()
    paths = dict(re.findall(r"^(\w+)\s+db\s+'(/PROGRAMS/[^']+)'", app, re.M))
    slots = re.findall(r'^ +menu_app (\w+),', app, re.M)
    return {index: paths[key] for index, key in enumerate(slots, 1) if key in paths}


def build(source, out):
    common = source / 'data/common'
    settings = source / 'data/en_US/settings'
    font = (source / 'kernel/trunk/gui/char.mt').read_bytes()
    frame = Image.open(common / 'wallpapers/T_Home.png').convert('RGBA').crop((0, 0, WIDTH, HEIGHT))
    wallpaper = frame.convert('RGB').tobytes('raw', 'BGRX')
    overlays = [Image.new('RGBA', (WIDTH, HEIGHT)) for _ in range(2)]
    icons = Image.open(common / 'icons32.png').convert('RGBA')
    icon_ini = configparser.ConfigParser()
    icon_ini.read(settings / 'icon.ini', encoding='utf-8-sig')
    programs = native_targets()
    entries = []
    sources = []
    for section in icon_ini.sections():
        if not re.fullmatch('[0-9A-F]{2}', section):
            continue
        entry = icon_ini[section]
        target = entry['path'].lower()
        sources.append(target)
        x, y = entry.getint('x'), entry.getint('y')
        bottom = int(y < 0)
        overlay = overlays[bottom]
        x = x if x >= 0 else WIDTH + x - 1
        y = y if y >= 0 else BAR_Y + y - 1
        icon = entry.getint('ico')
        if not 0 <= icon < icons.height // 32:
            icon = 0
        tile = icons.crop((0, icon * 32, 32, (icon + 1) * 32))
        frame.alpha_composite(tile, (x + 18, y + 10))
        overlay.alpha_composite(tile, (x + 18, y + 10))
        label = entry['name']
        draw_text(frame, x + (CELL - 6 * len(label)) // 2, y + 53, label, font)
        draw_text(overlay, x + (CELL - 6 * len(label)) // 2, y + 53, label, font)
        action = action_for(target)
        path = programs[action] if action else f'/PROGRAMS/{label}.BIN'
        if not 1 <= len(label) <= 11 or entry.get('param') or "'" in label:
            raise ValueError(f'unhandled shortcut fields for {label}')
        col = x - WIDTH if entry.getint('x') < 0 else x
        row = y - BAR_Y if bottom else y
        if col % CELL or row % CELL:
            raise ValueError(f'off-grid shortcut {label}')
        entries.append((action, col // CELL, row // CELL, icon, label, path))

    # Stock Shkvorka taskbar base color with four-row soft edges.
    for y in range(HEIGHT - BAR_Y):
        shade = 8 * (min(y, HEIGHT - BAR_Y - 1 - y, 3) - 1)
        frame.paste((88 + shade, 103 + shade, 134 + shade, 255),
                    (0, BAR_Y + y, WIDTH, BAR_Y + y + 1))
    for box, color in [
        ((13, 743, 54, 765), (0, 100, 0)),
        ((60, 743, 75, 765), (0, 128, 255)),
        ((953, 743, 971, 765), (0, 128, 255)),
        ((973, 743, 980, 765), (176, 35, 38)),
        ((983, 743, 1021, 765), (0, 128, 255)),
        ((3, 752, 7, 757), (190, 198, 213)),
    ]:
        frame.paste((*color, 255), box)
    draw_text(frame, 18, 750, 'Menu', font)
    draw_text(frame, 955, 750, 'En', font)
    draw_text(frame, 64, 750, '^', font)

    groups = {}
    for line in (settings / 'menu.dat').read_text(encoding='utf-8-sig').splitlines():
        if match := re.match(r'#(\d+)\b', line):
            group = groups[int(match[1])] = []
        elif re.match(r'^\d\d ', line) and '|' in line:
            index, label = line.split('|')[0].split(maxsplit=1)
            target = line.split('|', 1)[1].strip().lower()
            label = label.strip().rstrip('> ').rstrip('* ').strip()
            action = NAVIGATION + int(target[1:]) if target.startswith('@') else action_for(target)
            group.append((label, action, int(index)))
    groups[8].append(('Files', 2, 50))
    groups[14].append(('CHIP-8', 1, 16))

    lines = ['; Generated from the English KolibriOS icon/menu configuration.',
             f'CLASSIC_SHORTCUT_COUNT = {len(entries)}',
             f'CLASSIC_PAGE_COUNT = {len(groups)}',
             f'CLASSIC_MAX_ROWS = {max(len(group) for group in groups.values())}',
             'classic_shortcuts:',
             '        dw ' + ', '.join(str(e[0]) for e in entries),
             'desktop_icons_defaults:',
             '        dd ICONS_MAGIC,CLASSIC_SHORTCUT_COUNT']
    for _, col, row, tile, label, path in entries:
        lines.append(f"        desktop_pin {col},{row},{tile},'{label}','{path}'")
    lines.extend(('assert $-desktop_icons_defaults = ICONS_ITEMS+CLASSIC_SHORTCUT_COUNT*ICON_BYTES',
                  '        db (ICONS_BYTES-($-desktop_icons_defaults)) dup 0',
                  'purge desktop_pin'))
    lines.append('desktop_icon_sources:')
    for target in sources:
        lines.append("        db '" + target.replace("'", "''") + "',0")
    lines.extend(('align 8', 'classic_pages:'))
    for n in range(len(groups)):
        lines.append(f'        dq classic_page_{n}, {len(groups[n])}')
    for n, group in sorted(groups.items()):
        lines.extend(('align 8', f'classic_page_{n}:'))
        for i, (_label, action, icon) in enumerate(group):
            lines.append(f'        dq classic_item_{n}_{i}, {action}, {icon}')
        for i, (label, _action, _icon) in enumerate(group):
            emit_string(lines, f'classic_item_{n}_{i}', label)
    out.mkdir(parents=True, exist_ok=True)
    stock = frame.convert('RGB').tobytes('raw', 'BGRX')
    (out / 'classic-base.bgrx').write_bytes(stock)
    (out / 'classic-stock.runs').write_bytes(stock_runs(wallpaper, stock))
    (out / 'classic-overlay.runs').write_bytes(overlay_runs(overlays[0]))
    (out / 'classic-overlay-bottom.runs').write_bytes(overlay_runs(overlays[1]))
    (out / 'classic-font.raw').write_bytes(font)
    small = Image.open(common / 'icons18.png').convert('RGBA')
    (out / 'classic-menu.bgrx').write_bytes(
        bytes(ch for r, g, b, a in small.get_flattened_data() for ch in (b, g, r, 0 if a >= 128 else 255)))
    with Image.open(common / 'icons32.png') as dock_icons:
        (out / 'dock-icons.bgra').write_bytes(dock_icons.convert('RGBA').tobytes('raw', 'BGRA'))
    keymaps = (source / 'programs/system/taskbar/KEYMAP.KEY').read_bytes()
    if len(keymaps) != 9 * 3 * 128:
        raise ValueError('unexpected geometry of the original taskbar keyboard maps')
    (out / 'classic-keymaps.raw').write_bytes(keymaps)
    (out.parent / 'classic-catalog.inc').write_text('\n'.join(lines) + '\n')


if __name__ == '__main__':
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--source', type=Path, default=ROOT.parent / 'kolibrios')
    ap.add_argument('--out', type=Path, default=ROOT / 'kernel/desktop/assets')
    opts = ap.parse_args()
    build(opts.source, opts.out)
