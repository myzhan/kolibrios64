"""Check palette, stroke interpolation and canvas retention."""
from pathlib import Path
import runpy
import sys

h = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
d = h['Desktop'](Path(sys.argv[1]))
h['open_additional_panel'](d)
h['launch_additional_app'](d, 'Paint')
d.move(970, 675)


def check(label, points, color):
    d.wait(label, lambda f: h['pixels'](f, points) == (color,)*len(points))


check('blank paper', [(110, 160), (460, 370)], (255, 255, 255))
d.drag((150, 200), (390, 200))
check('black stroke', [(x, y) for x in range(155, 388) for y in (199, 200, 201)], (0, 0, 0))
check('tip bounds', [(210, 198), (210, 202)], (255, 255, 255))
d.click(188, 137)
d.drag((210, 180), (210, 302))
check('red crossing', [(210, y) for y in range(185, 298)], (255, 0, 0))
d.drag((498, 397), (615, 485))
check('larger paper', [(569, 443)], (255, 255, 255))
check('retained red', [(210, 200)], (255, 0, 0))
d.click(117, 137)
d.click(210, 200)
d.move(970, 675)
check('white eraser', [(210, 200)], (255, 255, 255))
d.key('esc')
