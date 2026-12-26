#!/usr/bin/env python3
"""Play Laser Tank level one, crossing the bridge made by firing at the crate."""
import argparse
from pathlib import Path
import runpy

HERE = Path(__file__).resolve().parent
helpers = runpy.run_path(str(HERE/'demo-session.py'))
run_command = runpy.run_path(str(HERE/'check-ac97snd.py'))['run_command']
X, Y = 10, 64

# Opaque RGB spans from the original DATA01.PAK, independent of guest decoding.
# Tile spans start at (5, 12) and exclude the shoreline overlay on water.
WALL = bytes.fromhex('4e3723513a26523a25553c295d402d5c402c583e2958402a543c265b402a56402a553e2958402a573e29')
GROUND = bytes.fromhex('7b4e2c8a5a348b59358c5b368656327e512d835430865633774b2b784b2b8f5c377e502e58351e835530')
WATER = bytes.fromhex('1e5b791b5a791a5a781c5b7a1d5c7b1d5b7a1a57731b56741e5a77205a761d56721c546f1d556f1c5670')
BRIDGE = bytes.fromhex('6784915d7985546e791d3c4a1e3d4b5e7a866986926a8693607983213b461f37425669705f747b576f76')
FINISH = bytes.fromhex('1800004e13034f231a4f221d4e231d4914044c1c124f1b0e4813015512015d14014e231d51211d50231e')
CRATE = bytes.fromhex('c8c0bbb7a99fa49184221914221914b7a99fd6cfcbd6cfcbb7a99f221914221914a49184b7a99fa89b91')
UP = bytes.fromhex('b82724b827244c100e210615b8421a5e140b5e140b54110f68405a5c304c2106154c100eb82724b82724')
DOWN = bytes.fromhex('b82724b8272460130c320c1368405a4f678e60130c6d180e6d180eb8421aff311960130cb82724b82724')
RIGHT = bytes.fromhex('4c100e7e1e2c4c100e400e102106155a110f54110f60130cc02520b22420cb2819f1301fe1261df03e22')


def span(frame, x, y, length=12):
    start = 3*((Y+y)*1024 + X+x)
    return frame[start:start+3*length]


def board(*tiles):
    return lambda f: all(span(f, 24*x+5, 24*y+12, 14) == rgb for x, y, rgb in tiles)


def menu(f):
    return (span(f, 240, 287) == bytes.fromhex('dc9450fcb064dc9450fcb064dc9450fcb064dc9450fcb064dc94503725143f2c19fcb064')
            and span(f, 244, 340) == bytes.fromhex('dc9450dc9450dc94503725143725143725143725143f2c193725143f2c19dc9450dc9450'))


def levels(index):
    # The 6 x 5 selector tints the active border red. The previous-page
    # button at (9, 318) exists only after leaving the first thirty levels.
    slot = index % 30
    prev = ('3f2c192a1c0f3725143725143725143725143725142d1e103121123a28163a28163b2816'
            if index >= 30 else '3f3c243f3c243f3c243f3c24514e30575434514e30575434514e305754343f3c243f3c24')
    return lambda f: (span(f, 16+62*(slot % 6), 11+61*(slot//6)) == b'\xaa\0\0'*12
                      and span(f, 21, 336) == bytes.fromhex(prev))


def paused(f):
    return (span(f, 180, 218) == bytes.fromhex('fcb0643f2c193725143f2c19dc9450fcb064fcb064fcb064fcb0643725143f2c193f2c19')
            and span(f, 180, 281) == bytes.fromhex('fcb064fcb064dc9450fcb0643725143f2c19fcb064fcb064fcb064dc9450fcb0643f2c19'))


def check(art):
    ui = helpers['Desktop'](art)
    runtime = helpers['runtime']
    asset = (helpers['ROOT']/'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    frame = runtime['wait_classic_desktop'](art, 'laser-boot.ppm', asset)
    desktop = span(runtime['parse_ppm'](frame)[2], 0, 190, 384)
    run_command(ui, 'lasertank')
    ui.wait('Game and Exit', menu)

    def click(x, y):
        ui.click(X+x, Y+y)
        ui.move(470, 470)

    def key(code, label, condition):
        ui.key(code)
        ui.wait(label, condition)

    click(246, 284)
    ui.wait('level 1 selected', levels(0))
    key('right', 'next column', levels(1))
    key('s', 'next row', levels(7))
    click(96, 342)
    ui.wait('level 38 on second page', levels(37))
    key('pgup', 'return to level 8', levels(7))
    click(32, 30)
    first = board((5, 4, WALL), (6, 5, UP), (7, 7, CRATE), (8, 7, WATER), (9, 5, FINISH))
    ui.wait('level 1 initial arrangement', first)
    key('down', 'rotate in place', board((6, 5, DOWN)))
    key('s', 'move south', board((6, 5, GROUND), (6, 6, DOWN)))
    key('down', 'align with crate', board((6, 7, DOWN)))
    key('right', 'face crate', board((6, 7, RIGHT), (7, 7, CRATE)))
    key('spc', 'laser pushes crate into water', board((6, 7, RIGHT), (7, 7, GROUND), (8, 7, BRIDGE)))
    key('esc', 'pause', paused)
    key('ret', 'resume with bridge intact', board((6, 7, RIGHT), (8, 7, BRIDGE)))
    for x in (7, 8, 9):
        key('d', f'cross bridge to column {x}', board((x, 7, RIGHT)))
    key('up', 'turn north', board((9, 7, UP)))
    key('w', 'approach finish', board((9, 6, UP)))
    key('up', 'victory menu', paused)
    second = board((4, 6, UP), (5, 6, CRATE), (12, 8, FINISH))
    key('ret', 'victory advances to level 2', second)
    key('esc', 'pause level 2', paused)
    click(168, 340)
    ui.wait('level selector retains level 2', levels(1))
    key('esc', 'main menu', menu)
    click(243, 342)
    ui.wait('desktop after Exit', lambda f: span(f, 0, 190, 384) == desktop)
    print('PASS Laser Tank menu, paging, movement, laser, bridge, pause, victory and level advance')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    check(parser.parse_args().art.resolve())
