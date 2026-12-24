#!/usr/bin/env python3
"""Convert the stock System Panel configuration and icons for the native app."""

import argparse
import configparser
from pathlib import Path

from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
NATIVE = {
    '/kg/nsider': 'NSIDER',
    '/k/3d/cubeline': 'CUBELINE',
    '/k/utils/thashview': 'THASHVIEW',
    '/k/utils/notes': 'NOTES',
    '/k/media/beat/beat': 'BEAT',
    'easyshot': 'EASYSHOT',
    'asciivju': 'ASCIIVJU',
    'network/ftpc': 'FTPC',
    'network/webview': 'WEBVIEW',
    'file managers/eolite': 'FILES',
    'calendar': 'CALENDAR',
    '/k/utils/vmode': 'VMODE',
    'develop/cedit': 'CEDIT',
    'media/palitra': 'PALITRA',
    'mousecfg': 'MOUSECFG',
    'barscfg': 'BARSCFG',
    'haconfig': 'HACONFIG',
    'tmpdisk': 'TMPDISK',
    '@volume': 'VOLUME',
    'network/netcfg': 'NETCFG',
    'cpu': 'CPU',
    'sysmon': 'SYSMON',
    'develop/board': 'BOARD',
    'develop/dbgboard': 'DBGBOARD',
    'network/netstat': 'NETSTAT',
    'pcidev': 'PCIDEV',
    'cpuid': 'CPUID',
    'disptest': 'DISPTEST',
    'hdd_info': 'HDDINFO',
    'games/15': '15',
    'games/flood-it': 'FLOOD-IT',
    'games/mine': 'MINE',
    'games/pong': 'PONG',
    'games/pong3': 'PONG3',
    'games/gomoku': 'GOMOKU',
    'games/clicks': 'CLICKS',
    'games/sudoku': 'SUDOKU',
    'games/freecell': 'FREECELL',
    'games/lines': 'LINES',
    'games/lights': 'SQ_GAME',
    'games/mblocks': 'MBLOCKS',
    '/kg/2048': '2048',
    'games/rsquare': 'RSQUARE',
    'games/pipes': 'PIPES',
    'games/snake': 'SNAKE',
    'games/tetris': 'TETRIS',
    'games/flpybird': 'FLPYBIRD',
    'games/sw': 'SW',
    'games/dino': 'DINO',
    '/kg/pig/pigex': 'PIGEX',
    '/kg/21days': '21DAYS',
    '/kg/checkers': 'CHECKERS',
    '/kg/klavisha/klavisha': 'KLAVISHA',
    '/kg/ataka': 'ATAKA',
    '/kg/donkey': 'DONKEY',
    'games/reversi': 'REVERSI',
    'games/c4': 'C4',
    'games/xonix': 'XONIX',
    'games/kosilka': 'KOSILKA',
    'games/msquare': 'MSQUARE',
    '/k/3d/textures1': 'TEXTURES1',
    '/k/3d/md2view/md2view': 'MD2VIEW',
    '/k/3d/3dsheart': '3DSHEART',
    'setup': 'SETUP',
    'skincfg': 'SKINCFG',
    '/kg/arcanii': 'ARCANII',
    '/kg/almaz': 'ALMAZ',
    '/kg/dungeons/dungeons': 'DUNGEONS',
    'games/tanks': 'TANKS',
    '/kg/fara/fara': 'FARA',
    'games/rforces': 'RFORCES',
    '/kg/lasertank/lasertank': 'LASERTANK',
    '/kg/bomber/bomber': 'BOMBER',
    '/kg/invaders': 'INVADERS',
    '/kg/arkanoid': 'ARKANOID',
    '/kg/heliothryx': 'HELIOTHRYX',
    '/kg/marblematch3': 'MARBLE',
    '/kg/jumpbump/jumpbump.kex': 'JUMPBUMP',
    '/kg/knight': 'KNIGHT',
    '/kg/koschess/koschess': 'CHESS',
    '/kg/lrl/lrl': 'LRL',
    'games/numbers': 'NUMBERS',
    'games/foxhunt': 'FOXHUNT',
    '/kg/the_bus/the_bus': 'THE_BUS',
    '/kg/sstartrek/sstartrek': 'SSTARTREK',
    '/kg/whowtbam/whowtbam': 'WHOWTBAM',
}
PANEL_TARGETS = {
    **NATIVE,
    '/k/utils/appearance': 'APPEAR',
    'gmon': 'GMON',
    'bbench': 'BBENCH',
    'apm': 'APM',
    'kbd': 'KBD',
    '/k/drivers/drvinst.kex': 'DRVINST',
    '/k/utils/amdtemp': 'AMDTEMP',
    'network/dl': 'DL',
}
COLUMNS = 8
CELL = 84
TOP = 32
BACKGROUND = (240, 240, 240, 255)


def split_label(label):
    if len(label) <= 14:
        return label, ''
    words = label.split()
    for count in range(len(words) - 1, 0, -1):
        first = ' '.join(words[:count])
        second = ' '.join(words[count:])
        if max(len(first), len(second)) <= 14:
            return first, second
    return label[:14], label[14:28]


def asm_string(label, value):
    encoded = ','.join(str(byte) for byte in value.encode('ascii') + b'\0')
    return f'{label} db {encoded}'


def build(source, out, games=False):
    common = source / 'data/common'
    panel = configparser.ConfigParser()
    panel.optionxform = str
    config = 'games.ini' if games else 'syspanel.ini'
    columns = 8 if games else COLUMNS
    with (common / 'settings' / config).open() as settings:
        panel.read_file(settings)

    atlas = Image.open(common / 'icons32.png').convert('RGBA')
    tiles = {}
    entries = []
    sections = []
    y = TOP
    for name in panel.sections():
        if name == 'Config':
            continue
        tools = []
        for label, value in panel[name].items():
            target, sep, icon = value.rpartition(',')
            if not sep:
                target, icon = value, panel['Config']['default_icon']
            argument = ''
            if not games:
                target, _, argument = target.partition('|')
                if argument.lower().startswith('/sys/settings/'):
                    argument = argument[4:]
            binary = (NATIVE if games else PANEL_TARGETS).get(target.lower())
            if not games and target.lower().startswith(('/kolibrios/', '/k/', '/kg/')) and not binary:
                continue
            index = int(icon)
            if index not in tiles:
                if not 0 <= index < atlas.height // 32:
                    raise ValueError(f'icon {index} is outside the atlas')
                tiles[index] = len(tiles)
            tools.append((label, tiles[index], f'/PROGRAMS/{binary}.BIN' if binary else None,
                          argument if binary else ''))
        if not tools:
            continue
        sections.append((y, name))
        y += 29
        for index, (label, tile, path, argument) in enumerate(tools):
            x = 6 + (index % columns) * CELL
            entries.append((x, y + (index // columns) * CELL, tile, split_label(label), path, argument))
        y += (len(tools) + columns - 1) // columns * CELL

    if games:
        for index in range(atlas.height // 32):
            if index not in tiles:
                tiles[index] = len(tiles)
    lines = [
        f'; Generated by tools/gen-system-panel.py from the stock {config}.',
        f'CATALOG_COUNT = {len(entries)}', f'SECTION_COUNT = {len(sections)}',
        f'CONTENT_BOTTOM = {y}', f'TILE_BYTES = {len(tiles) * 32 * 32 * 4}',
        'align 8', 'sections:',
    ]
    for index, (top, name) in enumerate(sections):
        lines.extend((f'        dd {top}, {len(name)}', f'        dq section_{index}'))
    lines.append('catalog:')
    for index, (x, top, tile, _label, path, argument) in enumerate(entries):
        path_label = f'path_{index}' if path else '0'
        arg_offset = f'argument_{index} - catalog' if argument else '0'
        lines.extend((f'        dd {x}, {top}, {tile} * 4096, {arg_offset}',
                      f'        dq item_{index}_first, item_{index}_second, {path_label}'))
    lines.append(asm_string('heading', panel['Config']['title']))
    for index, (_top, name) in enumerate(sections):
        lines.append(asm_string(f'section_{index}', name))
    for index, (_x, _top, _tile, (first, second), path, argument) in enumerate(entries):
        lines.append(asm_string(f'item_{index}_first', first))
        lines.append(asm_string(f'item_{index}_second', second))
        if path:
            lines.append(asm_string(f'path_{index}', path))
        if argument:
            if not games and argument.lower() == '/settings/autorun.dat':
                lines.append('autorun_argument:')
            lines.append(asm_string(f'argument_{index}', argument))

    if games:
        lines.extend(('align 4', 'icon_offsets:'))
        for index in range(atlas.height // 32):
            lines.append(f'        dd {tiles[index]} * 4096')
        lines.append(f'ICON_COUNT = {len(tiles)}')
        lines.extend(('align 8', 'native_targets:'))
        aliases = list(NATIVE.items())
        for idx, _ in enumerate(aliases):
            lines.append(f'        dq game_source_{idx}, game_binary_{idx}')
        lines.append('        dq 0')
        for idx, (src, binary) in enumerate(aliases):
            lines.append(asm_string(f'game_source_{idx}', src))
            lines.append(asm_string(f'game_binary_{idx}', f'/PROGRAMS/{binary}.BIN'))

    out.mkdir(parents=True, exist_ok=True)
    (out / ('games.inc' if games else 'catalog.inc')).write_text('\n'.join(lines) + '\n')
    with (out / ('gameicons.bgrx' if games else 'panelicons.bgrx')).open('wb') as output:
        for icon in tiles:
            tile = Image.new('RGBA', (32, 32), BACKGROUND)
            tile.alpha_composite(atlas.crop((0, icon * 32, 32, (icon + 1) * 32)))
            output.write(tile.convert('RGB').tobytes('raw', 'BGRX'))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source', type=Path, default=ROOT.parent / 'kolibrios')
    parser.add_argument('--out', type=Path, default=ROOT / 'user/syspanel')
    options = parser.parse_args()
    build(options.source, options.out)
    build(options.source, options.out, games=True)
