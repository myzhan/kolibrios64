"""Compare Pic4 with the original periodic squared-distance image."""
from pathlib import Path
import runpy
import sys

h = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
d = h['Desktop'](Path(sys.argv[1]))
h['open_additional_panel'](d)
h['launch_additional_app'](d, 'Pic4')
d.move(970, 675)


def check(label, x, y, rgb):
    d.wait(label, lambda f: h['pixels'](f, [(x, y)]) == (rgb,))


def click(x, y):
    d.click(220+x, 74+y)
    d.move(970, 675)


check('initial preview', 234+105, 114+205, (0, 0, 0))
click(225, 325)
# Pattern eight has centers at (127,127), (127,255) and (255,127).
check('pattern eight', 234+151, 114+127, (0, 0, 24))
click(223, 24)
check('blue tile', 768+151, 256+127, (0, 0, 24))
click(241, 24)
check('shifted red', 768+150, 256+127, (24, 0, 0))
click(261, 24)
check('shifted green', 768+150, 256+127, (0, 24, 0))
click(223, 24)
click(185, 25)
check('stretched', 4*201, 3*127, (0, 0, 54**2//24))
def pattern_at(index):
    x, y = index % 256, index // 256
    def delta(a, b):
        return min(abs(a-b), 256-abs(a-b))
    d = min(delta(x, a)**2 + delta(y, b)**2 for a, b in [(127,127), (127,255), (255,127)])
    return (0, d//24//256, d//24%256)


for i, width in enumerate((512, 1024, 2048, 4096)):
    click(20+19*i, 25)
    check(f'{width} stretched', 806, 384, pattern_at(8*width + 806*width//1024))
click(113, 25)
check('4096 tiled', 806, 391, pattern_at(7*4096 + 806))
click(20, 362)
check('solid fill', 810, 500, (119, 0, 0))
d.key('esc')
run = runpy.run_path(str(Path(__file__).with_name('check-ac97snd.py')))['run_command']
run(d, 'pic4 boot')
check('boot texture', 4*211, 3*75, (0, 0, 0))
check('boot texture offset', 4*223, 3*75, (0, 0, 6))
# Reopen without applying a new image. Switching modes must retain the BOOT raster.
run(d, 'pic4')
check('reopened preview', 234+105, 114+205, (0, 0, 0))
click(113, 25)
check('recovered original tile', 768+223, 256+75, (0, 0, 6))
d.key('esc')
