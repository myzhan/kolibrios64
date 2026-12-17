"""Exercise LogEl editing, the original AND example and live pulse propagation."""
from pathlib import Path
import runpy
import sys

here = Path(__file__).resolve().parent
h = runpy.run_path(str(here/'demo-session.py'))
d = h['Desktop'](Path(sys.argv[1]))
disk = Path(sys.argv[2])
fat = runpy.run_path(str(h['ROOT']/'tests/stage2-fs/fat32_model.py'))['Fat32']
run = runpy.run_path(str(here/'check-ac97snd.py'))['run_command']
low, high = (0, 128, 255), (255, 0, 0)


def check(msg, x, y, rgb):
    d.move(970, 675)
    d.wait(msg, lambda f: h['pixels'](f, [(x, y)]) == (rgb,))


def click(x, y):
    d.click(20+x, 44+y)


h['open_additional_panel'](d)
h['launch_additional_app'](d, 'LogEl')
check('empty LogEl', 350, 205, (255, 255, 255))
font = (h['ROOT']/'user/charsets/fonts/cp866-6x9.raw').read_bytes()
def zoom_digit(n):
    mask = font[ord(str(n))*9:ord(str(n))*9+9]
    points = [(456+x, 48+y) for y in range(9) for x in range(6)]
    expected = tuple((0,)*3 if bits & (1<<x) else (200,)*3 for bits in mask for x in range(6))
    d.wait('zoom digit '+str(n), lambda f: h['pixels'](f, points) == expected)


zoom_digit(3)
click(115, 15)
zoom_digit(4)
click(140, 15)
zoom_digit(3)
click(45, 70)
d.drag((260, 230), (410, 230))
check('draw wire', 350, 230, low)
click(70, 70)
d.click(350, 230)
check('insulated point', 350, 230, (0, 0, 192))
click(95, 70)
d.click(350, 290)
check('OR gate', 354, 294, (192, 0, 0))
click(65, 15)
d.wait('Save file', lambda f: any(h['runtime']['caption_at'](f, 'Save file', x, y)
                                  for x, y in ((200, 204), (328, 324), (328, 320))))
d.key('f4')
for ch in 'wire.txt':
    d.key('dot' if ch == '.' else ch)
d.key('ret')
d.wait('saved circuit', lambda f: any(e.name.lower() == 'wire.txt' for e in fat(disk.read_bytes()).root()))
data = fat(disk.read_bytes()).read('/WIRE.TXT')
assert b'elements 1\r\n' in data and b'or[2]' in data and b'subpoints 1\r\n' in data
d.key('esc')
run(d, 'log_el /kolibrios/media/log_el/and_2.txt')
# 395 x 340 canvas at (190,79), centered 80 x 60 grid, zoom 3.
check('AND body', 345, 233, (192, 0, 192))
check('output initially low', 434, 236, low)
click(90, 15)
click(90, 222)
click(40, 45)
check('input one high', 315, 233, high)
check('one high input', 434, 236, low)
click(90, 238)
click(40, 45)
check('both high', 434, 236, high)
click(15, 45)
check('second input low', 434, 236, low)
click(90, 15)
check('stopped', 315, 233, low)
print('PASS LogEl editing, text save, original AND circuit, input transitions and stop')
