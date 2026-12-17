#!/usr/bin/env python3
"""Check the native TSC histogram, live sample counter, and exit."""
import argparse
from pathlib import Path
import runpy

image = runpy.run_path(str(Path(__file__).with_name('check-virtdisk.py')))
desktop = image['desktop']
runtime = desktop['runtime']


def check(art):
    ui = image['ImageDesktop'](art)
    title = 'Open a program'
    width = len(title) * 24
    glyphs = runtime['glyph_line'](title, bytes.fromhex('ade8f4'), bytes.fromhex('182532'))

    def dialog(frame):
        for x,y in ((214,252), (342,372)):
            i = 3*(1024*y+x)
            if all(frame[i+j*3072:i+j*3072+width] == glyphs[j*width:(j+1)*width] for j in range(16)):
                return x,y
        return None

    ui.key('meta_l-r')
    x,y = ui.wait('Run dialog', dialog)
    ui.type_line('latency')
    ui.text('Latency command', x+2, y+73, 'latency', 'e9edf2', '263b4c')
    ui.key('ret')
    ui.text('logarithmic axes', 22,24,'log10(cycles) / log2(count)','000000','baa6a0')
    ui.text('sample counter',8,560,'Samples:','000000','baa6a0')

    def graph(frame):
        pitch = 1024*3
        plot = b''.join(frame[y*pitch+17*3:y*pitch+320*3] for y in range(40,530))
        count = b''.join(frame[y*pitch+80*3:y*pitch+200*3] for y in range(560,576))
        if bytes.fromhex('703030') in plot and bytes(3) in count:
            return count
        return None

    initial = ui.wait('plotted TSC samples', graph)
    ui.wait('the sample counter advances', lambda frame: (count := graph(frame)) and count != initial)
    ui.key('esc')
    ui.wait('Latency test closed', lambda frame: desktop['pixels'](frame, [(200,180)])[0] != (186,166,160))
    print('PASS Latency histogram, advancing samples and Escape')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('path', type=Path)
    check(parser.parse_args().path.resolve())
