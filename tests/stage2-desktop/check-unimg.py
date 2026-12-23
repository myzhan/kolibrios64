"""UnImg direct launch, automatic close, bad FAT chains and shell extraction."""
from pathlib import Path
import runpy
import struct
import sys
import tempfile
from fixture_manifest import fixture_manifest

here = Path(__file__).resolve().parent
h = runpy.run_path(str(here/'demo-session.py'))
root = h['ROOT']
payload = bytes(range(256))*4+b'fragment'
long_name = 'Long example file.txt'


def fixture(bad=''):
    # Two reserved sectors, two FATs and a non-sector-aligned root table.
    raw = bytearray(64*512)
    raw[3:11] = b'KOLIBRI '
    struct.pack_into('<HBHBHHBH', raw, 11, 512, 1, 2, 2, 17, 64, 0xf0, 1)
    raw[510:512] = b'\x55\xaa'
    for sector in (2, 3):
        for c, nxt in [(0,0xff0),(1,4095),(2,7),(7,4095),(3,6),
                       (6,3 if bad=='loop' else 5),(5,4095),(9,4095)]:
            off = sector*512+c*3//2
            word = struct.unpack_from('<H',raw,off)[0]
            shift = 4*(c&1)
            struct.pack_into('<H',raw,off,(word & ~(4095<<shift)) | (nxt<<shift))

    def entry(off, alias, attr, head=0, size=0):
        struct.pack_into('<11sB14xHI',raw,off,alias.ljust(11),attr,head,size)

    entry(2048,b'EMPTY   BIN',32)
    entry(2080,b'DIR',16,2)
    entry(2112,b'BLANK',16,9)
    entry(2144,'ТЕСТ    TXT'.encode('cp866'),32)
    if bad=='shared':
        entry(2112,b'SHARED  BIN',32,5,1)
    sub = 6*512
    entry(sub,b'.',16,2)
    entry(sub+32,b'..',16)
    for j in range(2,15):
        raw[sub+j*32] = 229
    alias = b'LONGEX~1TXT'
    checksum = 0
    for c in alias:
        checksum = (((checksum&1)<<7)+(checksum>>1)+c)&255
    name = '../escape attempt.txt' if bad=='escape' else long_name
    text = (name+'\0').encode('utf-16le').ljust(52,b'\xff')
    for off, seq in [(sub+480,0x42),(11*512,1)]:
        part = text[((seq&63)-1)*26:][:26]
        struct.pack_into('<B10sBBB12sH4s',raw,off,seq,part[:10],15,0,checksum,part[10:22],0,part[22:])
    entry(11*512+32,alias,32,3,len(payload))
    for i,c in enumerate((3,6,5)):
        part = payload[512*i:512*i+512]
        off = (4+c)*512
        raw[off:off+len(part)] = part
    if bad in ('legacy','alias','padding'):
        # DOS-only tools rename just the 8.3 entry. Neither VFAT slot
        # was modified, so their mutual consistency remains intact.
        raw[11*512+32:11*512+43] = b'RENAMED BIN'
        # Some writers use FFFF immediately after the last character.
        legacy = 'Old file.txt'.encode('utf-16le').ljust(26,b'\xff')
        short = b'OLDFIL~1TXT'
        value = 0
        for b in short:
            value = (((value&1)<<7)+(value>>1)+b)&255
        struct.pack_into('<B10sBBB12sH4s',raw,2176,0x41,legacy[:10],15,0,value,legacy[10:22],0,legacy[22:])
        entry(2208,short,32)
        if bad=='alias':
            raw[11*512+32] = ord('/')
        if bad=='padding':
            # FFFF embedded in a name must not silently truncate it.
            struct.pack_into('<H',raw,2176+3,0xffff)
    if bad=='geometry':
        struct.pack_into('<H',raw,19,65535)
    if bad=='checksum':
        raw[sub+480+13] ^= 1
    return raw


if sys.argv[2] == '--prepare':
    build = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files = fixture_manifest(build, root/'user/desktop-manifest.json')
    script = b"""#SHS
run -c /programs/unimg.bin /ok.img
cp "/tmp0/1/ok.img/dir/Long example file.txt" /proof.dat
run -c /programs/unimg.bin /shared.img /shared
run -c /programs/unimg.bin /escape.img /unsafe
run -c /programs/unimg.bin /broken.img /broken
run -c /programs/unimg.bin /sum.img /checksum
run -c /programs/unimg.bin /alias.img /alias
run -c /programs/unimg.bin /pad.img /padding
run -c /programs/unimg.bin "/long name.img" "/output dir/sub"
"""
    with tempfile.TemporaryDirectory() as tmp:
        for name, raw in [('SETTINGS/.shell',script),('Long Name.img',fixture()),
                          ('OK.IMG',fixture()),('BAD.IMG',fixture('loop')),('OLD.IMG',fixture('legacy')),
                          ('ALIAS.IMG',fixture('alias')),('PAD.IMG',fixture('padding')),
                          ('BROKEN.IMG',fixture('geometry')),('SUM.IMG',fixture('checksum')),
                          ('SHARED.IMG',fixture('shared')),('ESCAPE.IMG',fixture('escape'))]:
            file = Path(tmp)/Path(name).name
            file.write_bytes(raw)
            files['/'+name] = file
        Path(sys.argv[1]).write_bytes(build['build_image'](manifest=files)[0])
    sys.exit()

ui = h['Desktop'](Path(sys.argv[1]))
disk = Path(sys.argv[2])
fat = runpy.run_path(str(root/'tests/stage2-fs/fat32_model.py'))['Fat32']
helpers = runpy.run_path(str(here/'check-ac97snd.py'))
match = helpers['mp3info']['matches']


def report(s):
    return lambda f: any(match(f,x,y+16*i,s,bytes.fromhex('e9edf2'),bytes.fromhex('10171f'))
                         for x,y in ((204,234),(332,354),(332,350)) for i in range(17))


def check(fs, prefix):
    assert fs.read(prefix+'/DIR/'+long_name) == payload
    assert fs.read(prefix+'/EMPTY.BIN') == b''
    assert fs.resolve(prefix+'/BLANK').is_dir
    assert fs.read(prefix+'/ТЕСТ.TXT') == b''


helpers['run_command'](ui,'unimg /old.img /old')
ui.wait('legacy alias fallback', report('Used short names: 1'))
ui.wait('destination', report('Unpacked to /old'))
legacy = fat(disk.read_bytes(),long_names=True)
assert legacy.read('/OLD/DIR/RENAMED.BIN') == payload
assert legacy.read('/OLD/Old file.txt') == b''
assert long_name not in {e.name for e in legacy.readdir('/OLD/DIR')}
ui.wait('legacy exit', report('[Program exited] Status 0'))
ui.key('esc')
helpers['run_command'](ui,'unimg /bad.img /failed -e')
ui.wait('bad chain', report('Error in Fat12: Invalid or shared cluster'))
ui.wait('cluster size', report('Bytes per cluster: 512'))
ui.wait('failed -e retains terminal', report('[Program exited] Status 1'))
ui.key('esc')
points = [(x,400) for x in range(360,750,17)]
ui.move(970,675)
bg = ui.wait('desktop', lambda f: h['pixels'](f,points))
helpers['run_command'](ui,'unimg /ok.img /out -e')
ui.move(970,675)
ui.wait('successful -e closes terminal',lambda f: h['pixels'](f,points)==bg and
        any(e.name.upper()=='OUT' for e in fat(disk.read_bytes()).root()))
check(fat(disk.read_bytes(),long_names=True),'/OUT')
ui.click(854,160)
ui.click(854,160)
ui.wait('batch complete', report('0:/> '), timeout=55)
fs = fat(disk.read_bytes(),long_names=True)
assert fs.read('/PROOF.DAT') == payload
check(fs,'/output dir/sub')
assert not {'UNSAFE','SHARED','FAILED','BROKEN','CHECKSUM','ALIAS','PADDING'} & {e.name.upper() for e in fs.root()}
print('PASS UnImg fragmented files, LFN across clusters, DOS rename, FFFF padding, invalid chains, traversal and -e')
