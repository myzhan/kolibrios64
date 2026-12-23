#!/usr/bin/env python3
"""Exercise Dicty and standalone Speech, then compare the actual AC97 recording."""
import array
import io
import math
from pathlib import Path
import runpy
import struct
import sys
import tempfile
import time
import wave

from fixture_manifest import fixture_manifest

here=Path(__file__).resolve().parent
h=runpy.run_path(str(here/'demo-session.py'))
root=h['ROOT']
font=(root/'user/charsets/fonts/cp866-8x16.raw').read_bytes()


def prepare(disk):
    b=runpy.run_path(str(root/'tools/build-fat32-image.py'))
    manifest=fixture_manifest(b,root/'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as folder:
        path=Path(folder)/'voice.txt'
        path.write_bytes('привет'.encode('cp866'))
        manifest['/VOICE.TXT']=path
        disk.write_bytes(b['build_image'](manifest=manifest)[0])


def check(art):
    d=h['Desktop'](art)
    run=runpy.run_path(str(here/'check-ac97snd.py'))['run_command']
    h['open_additional_panel'](d)
    h['launch_additional_app'](d,'Dicty')
    d.move(935,680)

    def result(value,x=215,y=144):
        mask=[b''.join(bytes(3) if font[c*16+j]&(128>>i) else b'\xff'*3
                       for c in value.encode('cp866') for i in range(8)) for j in range(16)]
        at=3*(1024*(y+77)+x+10)
        d.wait(value,lambda f:all(f[at+3072*j:at+3072*j+len(row)]==row
                                  for j,row in enumerate(mask)))

    result('Dictionary loaded')
    # Both builds' original labels are available without replacing Dicty.
    d.key('f6')
    result('Словарь загружен')
    for ch in 'helloz':
        d.key(ch)
    result('Слово не найдено в словаре')
    d.key('f6')
    result("Word isn't found in the dictionary")
    d.key('ctrl-a')
    for ch in 'hello':
        d.key(ch)
    result('Алло, привет')
    d.click(688,447)
    d.move(935,680)
    time.sleep(2.8)
    d.key('z')
    result("Word isn't found in the dictionary")
    d.key('backspace')
    result('Алло, привет')
    # Drag backwards across "lo". Moving away after release must preserve
    # the two-character selection. Typing "d" should look up "held".
    d.drag((271,166),(255,166))
    d.move(935,680)
    d.key('d')
    result('Удерживаемый')
    d.key('left')
    d.key('insert')
    d.key('p')
    result('Вспомоществование, выручка')
    d.key('insert')
    d.key('shift-left')
    d.key('l')
    d.key('o')
    result('Алло, привет')
    # Forward drag from the beginning and replace the whole word.
    d.drag((231,166),(271,166))
    d.move(935,680)
    for ch in 'world':
        d.key(ch)
    result('Вселенная, вселенной')
    d.key('ctrl-a')
    for ch in 'hello':
        d.key(ch)
    result('Алло, привет')

    def grip(width,height):
        d.move(935,680)
        point=(215+width-3,144+height-3)
        d.wait(f'Dicty {width}x{height}',lambda f:h['pixels'](f,[point])==((120,134,144),))
    d.drag((710,465),(870,565))
    grip(660,426)
    result('Алло, привет')
    # The new client must fill the desktop without scaling its font.
    d.click(839,132)
    result('Алло, привет',0,24)
    d.click(988,12)
    grip(660,426)
    d.drag((870,565),(486,210))
    grip(400,116)
    result('Алло, привет')
    d.drag((610,255),(710,465))
    grip(500,326)
    d.click(645,166)
    d.move(935,680)
    for ch in 'rjn':
        d.key(ch)
    result('Cat, he-cat, tomcat, tom-cat')
    # The edit buffer uses CP866, while the published text is UTF-8.
    d.key('ctrl-a')
    d.key('ctrl-x')
    result('Dictionary loaded')
    d.key('ctrl-v')
    result('Cat, he-cat, tomcat, tom-cat')
    d.key('ctrl-a')
    d.key('ctrl-v')
    result('Cat, he-cat, tomcat, tom-cat')
    d.key('tab')
    for ch in 'from':
        d.key(ch)
    d.wait('long translation scrollbar',lambda f:h['pixels'](f,[(709,222)])==((100,135,161),))
    d.key('pgdn')
    d.wait('scrolled',lambda f:h['pixels'](f,[(709,222)])==((238,238,238),))
    d.key('esc')
    run(d,'dicty world')
    result('Вселенная, вселенной')
    d.key('esc')
    # Loading the voice bank via the guest filesystem can take longer
    # than the utterance itself. Wait for a new AC97 capture, so slow TCG
    # runners do not terminate Speech before it produces its first sample.
    capture=art/'notes.wav'
    before=capture.stat().st_size
    run(d,'speech /voice.txt')
    deadline=time.monotonic()+30
    while capture.stat().st_size < before + 48000*4//2:
        if time.monotonic() >= deadline:
            raise AssertionError(f'Speech capture stalled at {capture.stat().st_size} bytes, started at {before}')
        time.sleep(.1)
    print('PASS Dicty Russian UI, Cyrillic clipboard round trip, drag selection, overwrite, Shift selection, minimum size, maximize, restore, APP+, lookup, Russian layout, scrolling and command-line argument')


def audio(path):
    helpers=runpy.run_path(str(here/'check-playnote.py'))
    rate,data=helpers['read_audio'](path)
    assert rate==48000
    bank=(root/'user/speech/marat.smp').read_bytes()

    def pairs(pos):
        while True:
            key,offset=struct.unpack_from('<II',bank,pos)
            if not key:
                return
            yield key,offset
            pos+=8

    def reference(syllable):
        key=syllable.encode('cp866')
        table=next(v for k,v in pairs(0) if bank[k]==key[0])
        offset=next(v for k,v in pairs(table) if bank[k:bank.index(0,k)]==key)
        with wave.open(io.BytesIO(bank[offset:])) as wav:
            return helpers['resample'](array.array('h',wav.readframes(wav.getnframes())),
                                       wav.getframerate(),rate)

    # Dicty pronounces "Алло, привет". Speech reads the independent fixture.
    def locate(syllable,start):
        ref=reference(syllable)
        peak=max(range(len(ref)),key=lambda i:abs(ref[i]))
        begin=max(0,peak-128)
        x=ref[begin:begin+256]
        norm=sum(a*a for a in x)
        for i in range(start+peak-begin,len(data)-256):
            if abs(data[i])<100 or abs(data[i-1])>abs(data[i]) or abs(data[i+1])>abs(data[i]):
                continue
            off=i-peak+begin
            y=data[off:off+len(x)]
            energy=math.sqrt(norm*sum(b*b for b in y))
            if energy and sum(a*b for a,b in zip(x,y))/energy>.985:
                return off+len(x)
        raise AssertionError(f'missing {syllable} after {start} in {len(data)} samples')

    index=0
    for syllable in ['ал','ло','п','ри','п','ри']:
        index=locate(syllable,index)
    print('PASS original Marat syllables in Dicty and standalone Speech AC97 playback')


if sys.argv[1]=='--audio':
    audio(Path(sys.argv[2]))
elif '--prepare' in sys.argv:
    prepare(Path(sys.argv[1]))
else:
    check(Path(sys.argv[1]))
