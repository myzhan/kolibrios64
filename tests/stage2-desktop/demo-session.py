"""QEMU menu and pixel helpers for the classic desktop demo checks."""
from configparser import ConfigParser
import gzip
import os
from pathlib import Path
import runpy
import time

ROOT = Path(__file__).resolve().parents[2]
runtime = runpy.run_path(str(Path(__file__).with_name('check-runtime.py')))


def pixels(rgb, xy):
    return tuple(tuple(rgb[i:i + 3]) for x, y in xy for i in [3 * (1024 * y + x)])


def kfm2_visible(rgb):
    # Default theme. The top interior row of each of the ten function
    # buttons has a blue number field immediately before its green label.
    if rgb.count(bytes.fromhex('01699c')) <= 3000:
        return False
    strip = bytes.fromhex('6060ff')*12 + bytes.fromhex('00aa00')*12
    start = rgb.find(strip)
    if start < 0:
        return False
    row = start//3072*3072
    return rgb[row:row+3072].count(strip)==10


def editor_title(rgb, name):
    glyphs = runtime['glyph_line'](name, bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
    row_bytes = len(name)*8*3
    for x, y in ((204, 234), (332, 354)):
        start = 3*(y*1024+x)
        if all(rgb[start+i*3072:start+i*3072+row_bytes] == glyphs[i*row_bytes:(i+1)*row_bytes]
               for i in range(16)):
            return True
    return False


def open_additional_panel(desktop):
    desktop.click(237, 94)
    desktop.click(237, 94)

    def state(frame):
        if pixels(frame, [(257, 344), (257, 381)]) == ((181, 215, 241), (216, 216, 216)):
            return 'prompt'
        if pixels(frame, [(145, 285)]) == ((240, 240, 240),):
            return 'panel'
        return None

    if desktop.wait('APP+ prompt or panel', state) == 'prompt':
        desktop.key('tab')
        desktop.key('ret')
        desktop.wait('additional software panel', lambda frame: state(frame) == 'panel')


def launch_additional_app(desktop, name):
    settings = ConfigParser(interpolation=None, delimiters=('=',))
    settings.read(ROOT / 'user/settings/app_plus.ini')
    programs = [item for section in settings.sections() if section != 'Config'
                for item in settings[section]]
    left = len(programs) - programs.index(name.lower()) - 1
    desktop.key('end')
    for _ in range(left):
        desktop.key('left')
    desktop.key('ret')


class Desktop:
    def __init__(self, art):
        self.art = art
        self.cursor = [517, 387]

    def move(self, x, y):
        while self.cursor != [x, y]:
            dx, dy = (max(-127, min(127, a - b)) for a, b in zip((x, y), self.cursor))
            runtime['monitor'](self.art, f'mouse_move {dx} {dy}')
            self.cursor[0] += dx
            self.cursor[1] += dy
            time.sleep(.05)

    def drag(self, start, end):
        self.move(*start)
        runtime['monitor'](self.art, 'mouse_button 1')
        try:
            time.sleep(.15)
            self.move(*end)
            time.sleep(.15)
        finally:
            runtime['monitor'](self.art, 'mouse_button 0')
        time.sleep(.15)

    def open_run(self):
        self.click(32, 754)
        self.click(100, 699)
        # Wait for the Run edit field to own the keyboard before typing.
        prompt = runtime['glyph_line'](
            'Open a program', bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
        width = 24 * len('Open a program')
        self.wait('Run prompt', lambda frame: any(
            all(frame[i:i+width] == prompt[row*width:(row+1)*width]
                for row in range(16) for i in [(1024*(y+row)+x)*3])
            for x, y in ((214, 252), (342, 372), (342, 368))))

    def launch_files(self):
        for x, y in runtime['FILES_CLICKS']:
            self.click(x, y)

    def click(self, x, y):
        self.move(x, y)
        for state in (1, 0):
            runtime['monitor'](self.art, f'mouse_button {state}')
            time.sleep(.15)

    def key(self, name):
        runtime['monitor'](self.art, f'sendkey {name} 35')
        time.sleep(.15)

    def wait(self, label, check_frame, timeout=30, interval=.1):
        until = time.monotonic() + timeout
        while time.monotonic() < until:
            try:
                frame = runtime['logical_capture'](self.art, 'demo.ppm')
                result = check_frame(runtime['parse_ppm'](frame)[2])
                if result:
                    return result
            except (OSError, ValueError):
                pass
            time.sleep(interval)
        failure_dir = os.environ.get('K64_TEST_FAILURE_DIR')
        screen = self.art / 'demo.ppm'
        if failure_dir and screen.is_file():
            evidence = Path(failure_dir)
            evidence.mkdir(parents=True, exist_ok=True)
            (evidence / 'screen.ppm.gz').write_bytes(gzip.compress(screen.read_bytes()))
        raise ValueError('timed out waiting for ' + label)

    def menu(self, page, row):
        self.click(32, 754)
        self.click(100, 362 + (page - 1) * 26)
        rows = {1: 11, 2: 7, 4: 4}[page]
        self.click(300, 740 - (rows - row) * 26 + 13)
