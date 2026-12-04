#!/usr/bin/env python3
"""Verify original 2048 save interchange, single merges, new tiles and restart."""
import argparse
from fixture_manifest import fixture_manifest
from pathlib import Path
import runpy
import struct
import tempfile

h = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
ROOT = h['ROOT']
fat = runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))['Fat32']
SAVE = '/SYS/GAMES/2048.DAT'
START = (2,2,2,2, 4,0,4,8, 8,0,0,0, 0,0,0,0)
COLORS = (0xcdc0b4,0xeee4da,0xede0c8,0xf2b179,0xf59563,0xf67c5f,0xf65e3b,
          0xedcf72,0xedcc61,0xedc850,0xedc53f,0xedc22e)


def prepare(disk):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    entries = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as tmp:
        source = Path(tmp)/'2048.dat'
        source.write_bytes(struct.pack('<18I',14,39,*START))
        entries[SAVE] = source
        image = bytearray(builder['build_image'](manifest=entries)[0])
        volume = fat(image)
        parent = volume.resolve('/SYS/GAMES').cluster
        off = volume.cluster_off(parent)
        for i in range(off,off+volume.cluster_bytes,32):
            if image[i:i+11] == b'2048    DAT':
                image[i+11] &= ~1
                break
        else:
            raise AssertionError('save entry absent')
        disk.write_bytes(image)


def transformed(board, direction):
    result = [0]*16
    points = 0
    for line in range(4):
        ids = [line*4+i if direction in ('left','right') else i*4+line for i in range(4)]
        if direction in ('right','down'):
            ids.reverse()
        old = [board[i] for i in ids if board[i]]
        merged = []
        while old:
            tile = old.pop(0)
            if old and tile == old[0]:
                tile += old.pop(0)
                points += tile
            merged.append(tile)
        for i,tile in zip(ids,merged):
            result[i] = tile
    return tuple(result),points


def check(art,disk):
    d=h['Desktop'](art)
    colors={tuple(v.to_bytes(3,'big')): (1<<i if i else 0) for i,v in enumerate(COLORS)}
    xy=[(312+52+76*x+4,184+24+40+76*y+4) for y in range(4) for x in range(4)]
    def read(f):
        return tuple(colors.get(c,-1) for c in h['pixels'](f,xy))
    def saved():
        return struct.unpack('<18I',fat(disk.read_bytes()).read(SAVE))
    d.click(32,754)
    d.click(100,596)
    d.key('home')
    d.key('ret')
    d.move(750,400)
    d.wait('first Casual game loads original 72-byte save',lambda f:read(f)==START)
    current=START
    score,high=14,39
    for direction in ('left','up','right','down'):
        expected,points=transformed(current,direction)
        if expected==current:
            continue
        score+=points
        high=max(score,high)
        d.key(direction)
        def completed(f):
            state=read(f)
            changed=[i for i in range(16) if state[i]!=expected[i]]
            if len(changed)!=1:
                return None
            i=changed[0]
            if expected[i] or state[i] not in (2,4):
                return None
            return state if saved()==(score,high,*state) else None
        current=d.wait('single merge per tile, score and spawn '+direction,completed)
    d.key('esc')
    d.key('ret')                    # Game Center retains its original selection
    d.wait('reopened saved board',lambda f:read(f)==current)
    d.click(312+90,208+15)
    d.move(750,400)
    d.wait('restart clears score and preserves record',lambda f:
           (b:=read(f)).count(0)==14 and all(v in (0,2,4) for v in b) and saved()==(0,high,*b))
    print('PASS: 2048 FAT32 interchange, original colors, four moves, merge score, reopen and reset')


if __name__ == '__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('path',type=Path)
    ap.add_argument('disk',nargs='?',type=Path)
    ap.add_argument('--prepare',action='store_true')
    args=ap.parse_args()
    prepare(args.path) if args.prepare else check(args.path,args.disk)
