"""Check C-- example output with the 32-bit drawChar diagonal rules."""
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


def pixel(frame, x, y):
    start = (1024*y+x)*3
    return frame[start:start+3]


def check_window(ui):
    def origin(f):
        for y in range(24,70):
            if (pixel(f,320,y+109)==bytes.fromhex('ffffff') and
                pixel(f,320,y+110)==bytes.fromhex('66af86')):
                return y
    top = ui.wait('directory and window callback',origin)
    def ink(f,x,y,text,color):
        return all(pixel(f,x+i*6+b,y+r)==color for i,c in enumerate(text)
                   for r in range(9) for b in range(6) if FONT[c*9+r]&(1<<b))
    ui.wait('small text',lambda f: ink(f,300,top+50,b'Textline small',bytes(3)))
    # Match at least one directory entry in the window's left column, away from its button.
    ui.wait('directory entries',lambda f:any(pixel(f,x,y)==bytes.fromhex('ff00ff')
            for y in range(top+3,top+105) for x in range(205,290)))
    ui.click(538,top-12)
    ui.wait('window closes',lambda f: not origin(f))



def check_rgb_info(ui, launch):
    launch('rgb')
    ui.wait('RGB image',lambda f:pixel(f,310,261)==bytes(3) and
            pixel(f,565,290)==bytes.fromhex('e0dfe3'))
    ui.click(620,286)
    ui.wait('blue ramp',lambda f:pixel(f,340,451)==bytes((0,0,200)))
    ui.click(620,326)
    ui.wait('red and green ramp',lambda f:pixel(f,340,451)==bytes((40,200,0)))
    ui.click(620,366)
    ui.wait('stretched desktop',lambda f:pixel(f,800,420)==bytes((200,140,0)) and
            pixel(f,912,630)==bytes((228,210,0)))
    ui.key('esc')
    ui.wait('RGB closes',lambda f:pixel(f,340,451)!=bytes((40,200,0)))

    launch('info')
    def info(frame):
        return (pixel(frame,859,645)==bytes.fromhex('5555ff') and
                pixel(frame,880,630)==bytes((220,210,0)) and
                all(pixel(frame,874+i*12+x,y+r)==(bytes.fromhex('ffff55')
                    if ink_at(c,x,r) else bytes.fromhex('414155'))
                    for y,text in ((665,b'K64APP01'),(690,b'v1.0'))
                    for i,c in enumerate(text) for x in range(12) for r in range(18)))
    ui.wait('borderless info and live ABI version',info)
    ui.key('esc')
    ui.wait('info closes',lambda f:not info(f))


def check_menu(ui,text):
    def menu_ready(f):
        i=3*(1024*150+237)
        return f[i:i+3]==bytes.fromhex('cccccc')
    ui.wait('C-- menu example',menu_ready)
    onion=text(248,170,'Onion',bg='ddd7cf')
    tomato=text(248,218,'Tomato',bg='ddd7cf')
    ui.click(320,149)
    ui.wait('vegetables default third item',lambda f:onion(f) and not tomato(f))
    ui.key('home')
    ui.key('ret')
    ui.wait('menu example selection',lambda f:not onion(f) and not tomato(f))
    ui.click(320,149)
    ui.wait('menu example remembers first item',lambda f:tomato(f) and not onion(f))
    ui.key('esc')
    ui.wait('menu example popup closed',lambda f:not tomato(f))
    ui.click(380,149)
    dog=text(392,194,'Dog',bg='ddd7cf')
    ui.wait('independent right-aligned menu',dog)
    ui.key('esc')
    ui.wait('animal popup closed',lambda f:not dog(f))
    ui.click(553,112)
    ui.wait('menu example closed',lambda f:not menu_ready(f))
