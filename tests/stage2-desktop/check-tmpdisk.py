#!/usr/bin/env python3
"""Create, browse and remove temporary FAT32 volumes from the desktop."""
import argparse
from pathlib import Path
import runpy


desktop = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
glyph_line = desktop['runtime']['glyph_line']


def check(art):
    ui = desktop['Desktop'](art)

    def text(label, x, y, content, fg='e9edf2', bg='182532'):
        expected = glyph_line(content, bytes.fromhex(fg), bytes.fromhex(bg))
        width = len(content) * 24
        start = (1024*y + x) * 3
        ui.wait(label, lambda rgb: all(rgb[start+i*3072:start+i*3072+width] ==
                                       expected[i*width:(i+1)*width] for i in range(16)))

    def keys(*values):
        for key in values:
            ui.key(key)

    ui.click(32,754)
    ui.click(100,493)
    ui.click(300,728)
    ui.move(920,550)
    text('Virtual disks menu launch',216,236,'Temporary FAT32 volumes','ade8f4')
    keys('f2','3','3','ret')
    text('First disk exists',368,264,'33',bg='365672')
    keys('down','f2','ret')
    text('Second disk uses default size',368,283,'64',bg='365672')
    # Like t_gui.c, clicking an already selected disk opens it.
    ui.click(276,271)
    ui.click(276,271)
    ui.move(920,550)
    text('Files opens first volume',332,352,'/tmp0/','ade8f4')
    keys('f4',*'test','dot',*'txt','ret',*'abc','ret')
    text('Files lists temporary file',396,385,'TEST.TXT',bg='304b65')
    keys('f6')
    text('Files cycles to next temporary volume',332,352,'/tmp1/','ade8f4')
    keys('esc','delete')
    text('Unmodified Delete protects tmp0',222,517,'System disk /tmp0/ protected.', 'ade8f4')
    text('Protected disk still present',368,264,'33',bg='365672')
    keys('shift-delete')
    text('Shift allows confirmation',222,472,'Remove volume and all its files?')
    ui.click(734,480)
    ui.move(920,550)
    text('Cancel keeps the disk',368,264,'33',bg='365672')
    keys('shift-delete','ret')
    text('Remove first volume',368,264,'Available slot',bg='365672')
    text('Second volume remains at its original ID',368,283,'64')
    text('Free memory readout',632,236,'Free RAM','acbccd')
    # Leave the selection on occupied tmp1. Insert must fill the tmp0 hole.
    keys('down','tab','3','2','tab')
    text('Reject undersized FAT32',222,517,'Enter a size between 33 and 1024 MiB.', 'ade8f4')
    keys('backspace','5','tab')
    text('Tab keeps the size without creating',368,264,'Available slot')
    keys('insert')
    text('Insert reuses the first hole',368,264,'35',bg='365672')
    text('Another volume was not overwritten',368,283,'64')
    keys('shift-delete','ret')
    text('Reused slot removed',368,264,'Available slot',bg='365672')

    def command(args):
        ui.click(32,754)
        ui.click(100,699)
        keys(*'tmpdisk','spc',*args,'ret')
        ui.move(920,550)
        keys('f5')
    command('a0s34')
    text('Console creates a 34 MiB disk',368,264,'34',bg='365672')
    command('d0x')
    text('Reject malformed delete',368,264,'34',bg='365672')
    command('d0')
    text('Console deletes selected ID',368,264,'Available slot',bg='365672')
    text('Other disk survives console operations',368,283,'64')
    print('PASS TmpDisk slot reuse, size editing, protected removal, Files, F6 and console commands')


if __name__ == '__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art',type=Path)
    check(parser.parse_args().art)
