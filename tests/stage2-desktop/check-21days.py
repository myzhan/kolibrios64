#!/usr/bin/env python3
"""Walk through the original Russian 21 Days introduction and play a new game."""
import argparse
from functools import lru_cache
from pathlib import Path
import re
import runpy
import subprocess

HERE = Path(__file__).resolve().parent
helpers = runpy.run_path(str(HERE/'demo-session.py'))
run_command = runpy.run_path(str(HERE/'check-ac97snd.py'))['run_command']
FONT = (helpers['ROOT']/'user/charsets/fonts/cp866-8x16.raw').read_bytes()
INK, PAPER = bytes.fromhex('c0c0c0'), bytes(3)
X, Y, STRIDE = 112, 144, 1024*3


@lru_cache(None)
def lettering(text):
    rows = [b''.join(INK if FONT[c*16+y] & (128 >> x) else PAPER
                     for c in text.encode('cp866') for x in range(8)) for y in range(16)]
    # Locate candidates using the scanline with the most ink, then verify all 16.
    return rows, max(range(16), key=lambda i: rows[i].count(INK))


def visible(frame, text):
    rows, sample = lettering(text)
    for line in range(30):
        left = (Y+16*line+sample)*STRIDE+X*3
        right = left+800*3
        pos = frame.find(rows[sample], left, right)
        while pos != -1:
            origin = pos-sample*STRIDE
            if (pos-left) % 24 == 0 and all(frame.startswith(row, origin+i*STRIDE)
                                            for i, row in enumerate(rows)):
                return True
            pos = frame.find(rows[sample], pos+1, right)
    return False


DIGITS = {tuple(lettering(c)[0]): c for c in '-0123456789'}


def status(frame):
    # The second console row shows day, cash, karma and unread count.
    start = (Y+16)*STRIDE+X*3
    cells = (tuple(frame[i+j*STRIDE:i+j*STRIDE+24] for j in range(16))
             for i in range(start, start+800*3, 24))
    fields = re.findall(r'-?\d+', ''.join(DIGITS.get(cell, ' ') for cell in cells))
    return tuple(map(int, fields)) if len(fields) == 4 else None


def check(art):
    exe = art/'days-strings'
    subprocess.run(['c++', '-std=c++17', '-O2', HERE/'days-strings.cpp', '-o', exe], check=True)
    subprocess.run([exe], check=True, timeout=20)
    ui = helpers['Desktop'](art)

    def expect(*labels):
        ui.wait('21 Days ' + ', '.join(labels), lambda f: all(visible(f, s) for s in labels))

    def advance(key, *labels):
        ui.key(key)
        expect(*labels)

    def background(frame):
        # A strip of the wallpaper that the game covers, away from the cursor.
        start = STRIDE*310+400*3
        return frame[start:start+200*3]

    wallpaper = ui.wait('desktop before launch', background)
    run_command(ui, '21days')
    ui.move(960, 710)
    expect('21 days', '1.Новая игра', '2.Выход')
    advance('1', 'Вступление', '1. Случай')
    # At 100 columns the three chapters occupy 2, 3, and 2 pages.
    for marker in ('Всё кончено!', '2. Цель', 'О чём я думал?', 'Нет пути назад.',
                   '3. Находка', 'Вызов принят!', 'Открыть все 9 достижений',
                   'Это - ваш рабочий стол', '1.Текущий день.', 'А снизу - клавиши'):
        advance('ret', marker)
    advance('1', 'Ознакомление с интерфейсом завершено')
    desktop = 'Ваш статус: эникейщик'
    advance('ret', desktop, 'Скорость[S]')
    advance('s', 'Скорость игры', 'Игровых дней в секунду: 0.5')
    advance('minus', 'Игровых дней в секунду: 0.4')
    for _ in range(4):
        ui.key('minus')
    expect('Игровых дней в секунду: 0.1 min')
    for _ in range(19):
        ui.key('shift-equal')
    expect('Игровых дней в секунду: 10 max')
    advance('y', desktop)
    advance('a', 'Достижения', 'Концовок открыто: 0/5', 'Курсов пройдено:')
    advance('ret', desktop)
    # At maximum speed the first ten-day tick generates four requests.
    # Living expenses put the balance below the $100 time travel threshold.
    ui.wait('incoming messages', lambda f: visible(f, desktop)
            and (values := status(f)) and values[0] >= 10 and values[3] >= 2)
    advance('u', 'Прыжки во времени дороги')
    advance('ret', desktop)
    advance('m', 'Непрочитанное сообщение', 'Ваш ответ:')
    before = ui.wait('first task', status)
    ui.key('1')
    after = ui.wait('next task', lambda f: visible(f, 'Ваш ответ:')
                    and (v := status(f)) and v[3] == before[3]-1 and v)
    # Original level-one reward is $2 plus a random amount from $0 to $19.
    assert 2 <= after[1]-before[1] <= 21 and after[2] >= before[2], (before, after)
    advance('esc', desktop)
    question = 'Вы действительно хотите выйти?'
    advance('esc', question)
    advance('n', desktop)
    advance('esc', question)
    ui.key('y')
    ui.wait('21 Days closes', lambda f: background(f) == wallpaper and not visible(f, question))
    print('PASS 21 Days menu, 7 intro pages, tutorial, speed limits, achievements, jump cost, paid task and exit')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    check(parser.parse_args().art.resolve())
