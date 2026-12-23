"""Check the CP866 array example with the 32-bit drawChar diagonal rules."""
from pathlib import Path

FONT = (Path(__file__).resolve().parents[2]/'kernel/desktop/assets/classic-font.raw').read_bytes()


def ink_at(c, x, y):
    # At 2x, a short diagonal fills one corner of a blank 2x2 cell.
    # A tall stroke fills both pixels on the side bordering the stroke.
    col, row = x//2, c*9+y//2
    side = col + (1 if x%2 else -1)
    far = 2*col-side

    def ink(r, b):
        return 0 <= b < 8 and FONT[r] & (1 << b)

    if ink(row, col):
        return True
    if not ink(row, side):
        return False
    for dy in (-1, 1):
        adj, back, end = row+dy, row-dy, row-2*dy
        if not ink(adj, col):
            continue
        if ink(adj, side) and (ink(adj, far) or ink(back, side)):
            continue
        if dy == (1 if y%2 else -1):
            return True
        if ink(back, side) and not (ink(end, far) or ink(end, side)
                                    or ink(back, col) or ink(adj, side)):
            return True
    return False


def check_array_pixels(ui):
    red, white = bytes.fromhex('ff0000'), bytes.fromhex('ffffff')
    for n, (key, value) in enumerate([('9990','345'), ('120','222'), ('123','Okey')]):
        for left, field in ((215, key), (295, value)):
            rows = [b''.join(red if ink_at(c, x, y) else white
                             for c in field.encode() for x in range(12)) for y in range(18)]
            start = ((234+n*25)*1024+left)*3
            ui.wait('array lookup '+field, lambda frame: all(
                frame[pos:pos+len(row)] == row
                for pos, row in zip(range(start, start+3072*18, 3072), rows)))
