#!/usr/bin/env python3
"""Play a two-beat meter, verify the stock tempo controls and record its accents."""
import argparse
from pathlib import Path
import runpy
import struct
import time
import wave

here=Path(__file__).resolve().parent
h=runpy.run_path(str(here/'demo-session.py'))


def check(art):
    d=h['Desktop'](art)
    d.click(237,94);d.click(237,94);d.key('tab');d.key('ret')
    d.wait('software panel',lambda f:h['pixels'](f,[(145,285)])==((240,240,240),))
    d.click(617,297);d.move(740,520)
    font=(h['ROOT']/'user/charsets/fonts/cp866-8x16.raw').read_bytes()
    def word(frame,s,x,y,ink,bg):
        for j in range(16):
            start=3*((34+y+j)*1024+10+x)
            expected=b''.join((ink if font[ord(c)*16+j]&(128>>i) else bg).to_bytes(3,'big')
                              for c in s for i in range(8))
            if frame[start:start+len(expected)]!=expected:return False
        return True
    def tempo(s):d.wait(s,lambda f:word(f,s,155+38-4*len(s),98,0x222222,0xf4f4f4))
    tempo('100')
    d.key('right');tempo('101')
    d.key('ctrl-right');tempo('115')
    d.key('comma');d.key('comma');d.key('1')
    d.wait('accent and regular beat buttons',lambda f:h['pixels'](f,[(30,108),(206,108)])==
           ((34,34,34),(204,204,204)))
    d.key('spc')
    time.sleep(2.7)
    d.key('spc')
    d.key('slash')
    d.wait('inverted counter',lambda f:h['pixels'](f,[(35,50)])==((34,34,34),))
    d.key('esc')
    print('PASS: Beat via APP+, tempo adjustment and preset, meter, accent, start/stop and counter inversion')


def audio(path):
    import array,io
    data=bytearray(path.read_bytes())
    if data[:8]==b'RIFF\0\0\0\0' and data[36:44]==b'data\0\0\0\0':
        struct.pack_into('<I',data,4,len(data)-8);struct.pack_into('<I',data,40,len(data)-44)
    with wave.open(io.BytesIO(data),'rb') as w:
        sr=w.getframerate()
        values=array.array('h',w.readframes(w.getnframes()))[::w.getnchannels()]
    # QEMU can omit silent time when a virtual voice is closed. Count independent
    # sample attacks in its capture, using the relative peaks of the stock samples.
    threshold = 150                  # default PCM level 5 attenuates both samples
    peaks=[]
    for i in range(0,len(values),sr//1000):
        peak=max(map(abs,values[i:i+sr//1000]),default=0)
        if peak>threshold and (not peaks or i-peaks[-1][1]>sr*.025):peaks.append([peak,i])
        elif peak>threshold:
            peaks[-1][0]=max(peaks[-1][0],peak);peaks[-1][1]=i
    assert len(peaks)>=4,peaks
    loud=max(p[0] for p in peaks)
    accents=[p[0]>loud*.65 for p in peaks]
    assert all(x!=y for x,y in zip(accents,accents[1:])),peaks
    print('PASS: AC97 recording contains alternating accented and regular samples')


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('path',type=Path)
    p.add_argument('--audio',action='store_true');args=p.parse_args()
    (audio if args.audio else check)(args.path)
