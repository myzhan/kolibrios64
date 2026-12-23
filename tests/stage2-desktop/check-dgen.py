#!/usr/bin/env python3
"""Exercise a self-authored 68000/Z80 cartridge on the native DGen port."""
import argparse
from pathlib import Path
import runpy
import time

HERE = Path(__file__).resolve().parent
desktop = runpy.run_path(str(HERE/'demo-session.py'))
run_command = runpy.run_path(str(HERE/'check-ac97snd.py'))['run_command']
model = runpy.run_path(str(HERE.parent/'stage2-fs/fat32_model.py'))
CART = '/KOLIBRIOS/EMUL/DGEN/TEST ROM.GEN'


def region(frame, x, y, w, h):
    begin = (1024*(144+y)+192+x)*3
    return b''.join(frame[i:i+3*w] for i in range(begin, begin+h*3072, 3072))


def check(art, disk):
    ui = desktop['Desktop'](art)
    ui.move(920, 610)
    background = ui.wait('desktop',lambda frame: region(frame,0,0,200,120))
    blue,orange = bytes.fromhex('002080'),bytes.fromhex('e06020')

    def screen(color):
        # Test card writes patterns to VRAM and draws through plane A only
        # after the sound CPU confirms its PSG setup via Z80 address 0100.
        return lambda f: (region(f,0,32,80,16)==color*1280 and
                          region(f,0,160,640,160).count(bytes.fromhex('e0e0e0'))>=2500)

    def close():
        ui.key('esc')
        ui.wait('DGen exits',lambda f: region(f,0,0,200,120)==background)

    run_command(ui,'dgen_open '+CART.lower())
    ui.wait('DGEN_OPEN with spaces, sound CPU handshake and VDP pattern text',screen(blue))
    ui.key('right')
    ui.wait('68000 controller read and CRAM write',screen(orange))
    ui.key('f2')
    until=time.monotonic()+15
    while True:
        try:
            state=model['Fat32'](disk.read_bytes(),long_names=True).read(CART+'.gs0')
            break
        except model['Fat32Error']:
            if time.monotonic()>until:
                raise
            time.sleep(.2)
    assert len(state)==0x22478 and state.startswith(b'GST\x40\xe0')
    assert state[0x474+0x100]==0x42, 'Z80 driver did not initialize the PSG'
    assert any(state[0x12478:0x13478]), 'missing tile patterns'
    ui.key('left')
    ui.wait('controller restores initial color',screen(blue))
    ui.key('f3')
    ui.wait('GST restore replays palette state',screen(orange))
    ui.key('tab')
    ui.wait('hardware reset and sound CPU restart',screen(blue))
    close()
    run_command(ui,'dgen')
    ui.wait('direct launch',screen(blue))
    close()
    print('PASS DGen cartridge handoff, 68000, Z80, VDP, controls, GST and reset')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art',type=Path)
    parser.add_argument('disk',type=Path)
    args=parser.parse_args()
    check(args.art,args.disk)
