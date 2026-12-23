#!/usr/bin/env python3
"""Build the original DGen/SDL 1.33 machine cores for the K64 x86-64 ABI."""
import argparse
import concurrent.futures
from pathlib import Path
import struct
import re
import json
import shutil
import subprocess
import tempfile
import sys

ROOT = Path(__file__).resolve().parents[1]
APP = ROOT/'user/dgen'
SOURCES = ['md.cpp','mdfr.cpp','mem.cpp','myfm.cpp','ras.cpp','vdp.cpp',
           'save.cpp','graph.cpp','sn76496.c','fm.c','cz80/cz80.c','musa/m68kcpu.c','musa/m68kops.c']


def bindings(source):
    """Translate SDL's key identifiers into set-1 codes, preserving the E0 bit."""
    codes={
        'ESCAPE':1,'BACKSPACE':14,'TAB':15,'RETURN':28,'LCTRL':29,'LSHIFT':42,
        'RSHIFT':54,'KP_MULTIPLY':55,'LALT':56,'SPACE':57,'CAPSLOCK':58,
        'NUMLOCK':69,'SCROLLOCK':70,'KP_MINUS':74,'KP_PLUS':78,'KP_PERIOD':83,
        'KP_ENTER':284,'RCTRL':285,'KP_DIVIDE':309,'RALT':312,'HOME':327,'UP':328,
        'PAGEUP':329,'LEFT':331,'RIGHT':333,'END':335,'DOWN':336,'PAGEDOWN':337,
        'INSERT':338,'DELETE':339,'LMETA':347,'RMETA':348}
    for n,code in enumerate((82,79,80,81,75,76,77,71,72,73)):
        codes['KP'+str(n)]=code
    for n,code in enumerate((*range(59,69),87,88),1):
        codes['F'+str(n)]=code
    symbols=[]
    rc=(source/'rc.cpp').read_text()
    for name,key in re.findall(r'\{ "([A-Z_0-9]+)", PDK_([A-Z_0-9]+) \}',rc):
        if key in codes:
            symbols.append((name.lower(),codes[key]))
    chars={}
    for start,line in [(2,'1234567890-='),(16,'qwertyuiop[]'),(30,"asdfghjkl;'\x60"),
                       (43,'\\zxcvbnm,./')]:
        chars.update((c,i) for i,c in enumerate(line,start))
    symbols.extend(chars.items())
    lines=['static const KeyName names[] = {']
    for name,code in symbols:
        lines.append('    {%s, %d},'%(json.dumps(name),code))
    lines.append('};')
    lines.append('static const Binding defaults[] = {')
    for key,value in re.findall(r'^RCCTL\((pad[12]_\w+), ([^,]+),', (source/'rc-vars.h').read_text(),re.M):
        code=codes[value[4:]] if value.startswith('PDK_') else chars[value[1]]
        lines.append(f'    {{"key_{key}", {code}}},')
    lines.append('};')
    lines.append('static_assert(sizeof defaults / sizeof *defaults == 24);')
    return '\n'.join(lines)+'\n'


def prepare(directory, source):
    shutil.copytree(source, directory)
    config = directory/'config.h'
    lines = config.read_text().splitlines()
    config.write_text('\n'.join(s for s in lines if not s.startswith(('#define WITH_', '#define HAVE_MEMCPY_H'))
                               or s.split()[1] in ('WITH_MUSA','WITH_CZ80'))+'\n')
    (directory/'rc-vars.h').write_text("""
#pragma once
static const int dgen_soundrate=48000, dgen_mjazz=0, dgen_region='U';
static const int dgen_emu_m68k=2, dgen_emu_z80=2;
static const int dgen_vdp_hide_plane_a=0, dgen_vdp_hide_plane_b=0,
    dgen_vdp_hide_plane_w=0, dgen_vdp_hide_sprites=0, dgen_vdp_sprites_boxing=0,
    dgen_vdp_sprites_boxing_bg=0x00ff00,dgen_vdp_sprites_boxing_fg=0xffff00;
static const struct { const char *val; } dgen_region_order={"JUEX"};
extern intptr_t dgen_volume;
""")
    for name in ('stdio stdlib string unistd errno math assert ctype setjmp').split():
        (directory/(name+'.h')).write_text('#include "runtime.h"\n')
    # The upstream GST swap loop unconditionally copies byte n for even sizes.
    save = directory/'save.cpp'
    save.write_text(save.read_text().replace('((uint8_t *)dest)[i] = ((uint8_t *)src)[i];',
                                             'if (i < n) ((uint8_t *)dest)[i] = ((uint8_t *)src)[i];'))
    loader = (source/'romload.c').read_text()
    smd = loader[loader.index('if (memcmp(&rom[0x100]'):loader.index('load_finish(&context);\n\tfclose(file);')]
    (directory/'smd.inc').write_text(smd.replace('unload(rom);','free(rom);').replace('goto retry;', 'return NULL;'))
    (directory/'bindings.h').write_text(bindings(source))
    for name in ('runtime.h','platform.cpp','controls.h'):
        shutil.copyfile(APP/name,directory/name)


def build(work, opts, host=False):
    prepare(work, opts.source)
    target=[] if host else ['--target=x86_64-none-elf','-mno-red-zone']
    def compile(name):
        out = name+'.o'
        flags = ['-std=c++17','-fno-rtti','-fno-exceptions','-fno-threadsafe-statics','-fno-use-cxa-atexit'] if name.endswith('cpp') else []
        subprocess.run([opts.clang,*target,'-c','-I.','-ffreestanding',
                        '-fpie','-fno-stack-protector','-fno-asynchronous-unwind-tables',
                        '-Wno-nontrivial-memcall','-fno-strict-aliasing','-fwrapv','-ffunction-sections','-fdata-sections',
                        '-fvisibility=hidden','-O2',*flags,name,'-o',out],cwd=work,check=True)
        return out
    with concurrent.futures.ThreadPoolExecutor(max_workers=4) as pool:
        objects = list(pool.map(compile, SOURCES+['platform.cpp']))
    if host:
        gc='-Wl,-dead_strip' if sys.platform=='darwin' else '-Wl,--gc-sections'
        subprocess.run([opts.clang,gc,*objects,APP/'probe.cpp','-lm','-o','probe'],cwd=work,check=True)
        rom=cartridge()
        # Both raw BIN and an interleaved SMD containing the same cartridge.
        smd=bytearray(512)
        smd[0],smd[8],smd[9]=1,0xaa,0xbb
        for data in (rom,smd+rom[1::2]+rom[::2]):
            subprocess.run([work/'probe'],input=data,check=True)
        return
    subprocess.run([opts.ld,'-T',APP/'core.ld','--gc-sections','--no-pie',
                    '-o','core.dat',*objects],cwd=work,check=True)
    elf=(work/'core.dat').read_bytes()
    offset,=struct.unpack_from('<Q',elf,40)
    stride,count,names=struct.unpack_from('<HHH',elf,58)
    sections=[struct.unpack_from('<IIQQQQ',elf,offset+i*stride) for i in range(count)]
    strings=sections[names][4]
    parts={}
    for name,kind,flags,address,at,size in sections:
        if not flags&2 or not size or kind==8:
            continue
        tag=elf[strings+name:].split(b'\0',1)[0].decode()
        if tag not in ('.text','.data'):
            raise ValueError('Unexpected allocated section '+tag)
        parts[tag]=elf[at:at+size]
    text,data=parts['.text'],parts['.data']
    entry,init,size=struct.unpack_from('<QQQ',text)
    assert 0x100401000<=entry<0x100401000+len(text) and size==len(data)
    assert init==0x100401000+len(text)
    return text+data


def cartridge():
    """Assemble an original 68000/Z80 test cartridge. No game ROM is required."""
    rom=bytearray(16384)
    struct.pack_into('>II',rom,0,0xffff00,0x200)
    rom[0x100:0x110]=b'SEGA MEGA DRIVE '
    rom[0x120:0x150]=rom[0x150:0x180]=b'K64 DGEN COLOR TEST'.ljust(48)
    struct.pack_into('>4I',rom,0x1a0,0,len(rom)-1,0xff0000,0xffffff)
    rom[0x1f0:0x200]=b'U'.ljust(16)
    code=bytearray()
    def emit(*words):
        code.extend(struct.pack('>'+str(len(words))+'H',*words))
    def write(addr,value,byte=False):
        emit(0x13fc if byte else 0x33fc,value,addr>>16,addr&65535)
    def control(value):
        write(0xc00004,value)
    def data(value):
        write(0xc00000,value)
    def vram(addr):
        control(0x4000|(addr&0x3fff))
        control(addr>>14)
    def palette(color,index=0):
        control(0xc000+2*index)
        control(0)
        data(color)

    # Hold BUSREQ, copy the sound driver, release reset, then wait for
    # the Z80's success byte. A broken CPU or bus leaves the display off.
    write(0xa11100,0x100)
    write(0xa11200,0)
    z80=bytearray()
    for n in (0x8e,0x0f,0x99):  # PSG channel 0, period 254 and volume 9
        z80.extend([0x3e,n,0x32,0x11,0x7f])
    z80.extend([0x3e,0x42,0x32,0x00,0x01,0x76])
    for i,n in enumerate(z80):
        write(0xa00000+i,n,True)
    write(0xa11200,0x100)
    write(0xa11100,0)
    emit(0x303c,0x0400,0x51c8,0xfffe)    # MOVE.W and DBRA
    write(0xa11100,0x100)
    emit(0x0c39,0x42,0x00a0,0x0100,0x66fe)
    write(0xa11100,0)
    for reg in (0x8004,0x8104,0x8230,0x8334,0x8407,0x8578,0x8700,0x8c81,0x8d3c,0x8f02,0x9001):
        control(reg)
    palette(0x0820)
    data(0x0eee)
    data(0x0ec4)
    # Compose the text in ordinary VDP pattern memory and plane A.
    font=(ROOT/'user/charsets/fonts/cp866-6x9.raw').read_bytes()
    tile=0
    for row,text in [(8,'DGEN  1.33'),(11,'68000   Z80   VDP   PSG'),
                     (15,'P1  ARROWS    P2  KEYPAD'),(18,'TAB RESET   ESC EXIT'),
                     (21,'F4  CONTROLS')]:
        vram((tile+1)*32)
        for c in text:
            for bits in font[ord(c)*9:ord(c)*9+8]:
                pixels=sum((1 if row!=8 else 2)<<(24-x*4) for x in range(6) if bits&(1<<x))
                data(pixels>>16)
                data(pixels&65535)
        vram(0xc000+row*128+40-len(text))
        for _ in text:
            tile+=1
            data(tile)
    control(0x8144)
    write(0xa10009,0x40,True)
    write(0xa1000b,0x40,True)
    loop=len(code)
    # GST resets controller state. Assert TH on every poll.
    write(0xa10003,0x40,True)
    emit(0x1039,0x00a1,3)      # MOVE.B pad,D0
    emit(0x0800,6,0x67ec)      # wait for high TH if a state restored mid-poll
    for bit,color in ((2,0x0820),(3,0x026e)):
        emit(0x0800,bit,0x6618) # BTST and BNE to skip palette writes
        palette(color)
    # Independently change the title color from the second controller.
    write(0xa10005,0x40,True)
    emit(0x1039,0x00a1,5)
    emit(0x0800,6,0x67ec)
    for bit,color in ((2,0x0ec4),(3,0x006e)):
        emit(0x0800,bit,0x6618)
        palette(color,2)
    emit(0x6000, (loop-len(code)-2)&65535)
    assert len(code)+0x200<=len(rom)
    rom[0x200:0x200+len(code)]=code
    checksum=sum(struct.unpack('>H',rom[i:i+2])[0] for i in range(0x200,len(rom),2))
    struct.pack_into('>H',rom,0x18e,checksum&65535)
    return rom


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source',type=Path,default=ROOT.parent/'kolibrios/programs/emulator/dgen-sdl-1.33')
    parser.add_argument('--clang',default='clang')
    parser.add_argument('--ld',default=shutil.which('ld.lld') or '/opt/homebrew/opt/llvm@18/bin/ld.lld')
    parser.add_argument('--check',action='store_true')
    parser.add_argument('--probe',action='store_true',help='run BIN and SMD cartridges on the host')
    opts=parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        core=build(Path(tmp)/'src',opts)
        if opts.probe:
            build(Path(tmp)/'host',opts,host=True)
    credit=(opts.source/'COPYING').read_text()
    credit+='\n'+(opts.source/'musa/readme.txt').read_text().split('AVAILABILITY:')[0]
    credit+='\n'+(opts.source/'cz80/readme.txt').read_text('latin1').split('You should find')[0]
    credit+='\n'+(opts.source/'fm.c').read_text('latin1').split('*/')[0]+'*/\n'
    credit='\n'.join(line.rstrip() for line in credit.splitlines()).strip()+'\n'
    for name,blob in [('core.dat',core),('test.gen',cartridge()),('COPYING.txt',credit.encode())]:
        target=APP/name
        if opts.check:
            if target.read_bytes()!=blob:
                raise SystemExit('stale DGen '+name)
        else:
            target.write_bytes(blob)


if __name__=='__main__':
    main()
