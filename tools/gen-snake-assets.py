#!/usr/bin/env python3
"""Extract Snake's 37 original boards, spawn coordinates and bitmaps."""
import argparse
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]


def extract(source, out):
    original=(source/'programs/games/snake/snake.asm').read_text(encoding='utf8')
    original=re.sub(r'\\\s*\n\s*','',original)
    def values(record):
        return [int(v[:-1],2) if v.endswith('b') else int(v,0) for v in record.strip().split(',')]
    lines=['; Generated from programs/games/snake/snake.asm.','stage_data:']
    for i in range(37):
        block=original.split(f'stage_{i:02}:',1)[1]
        field=values(re.search(r'\.field\s+db\s+([^\n]+)',block)[1])
        snake=values(re.search(r'\.snake_dots\s+db\s+([^\n]+)',block)[1])
        direction=re.search(r'\.snake_direction\s+dd\s+(\w+)',block)[1]
        if len(field)!=56 or len(snake)!=6:
            raise ValueError(f'invalid level {i}')
        lines.extend(['        db '+','.join(map(str,field)), '        db '+','.join(map(str,snake)),
                      '        db '+str(['LEFT','DOWN','UP','RIGHT'].index(direction))+',0',
                      f'        dd level_name_{i}-stage_data'])
        if i==0:
            lines.append('STAGE_BYTES = $-stage_data')
    for i in range(37):
        name=re.search(rf"stage_{i:02}_name\s+db\s+'([^']*)'",original)[1]
        lines.append(f'level_name_{i} db '+','.join(map(str,name.encode('ascii')+b'\0')))
    for item in ('picture_first_menu_snake','picture_first_menu_version','picture_pause','picture_game_over','picture_you_win','picture_level','digits_font'):
        data=values(re.search(rf'^{item}\s+db\s+([^\n]+)',original,re.M)[1])
        lines.append(item+' db '+','.join(map(str,data)))
    out.mkdir(parents=True,exist_ok=True)
    (out/'levels.inc').write_text('\n'.join(lines)+'\n')
    (out/'snake.ini').write_bytes((source/'programs/games/snake/snake.ini').read_bytes())


if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--source',type=Path,default=ROOT.parent/'kolibrios')
    ap.add_argument('--out',type=Path,default=ROOT/'user/snake')
    options=ap.parse_args()
    extract(options.source,options.out)
