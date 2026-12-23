#!/usr/bin/env python3
"""Run the native Lua 5.2 compiler, interpreter, console and Kolibri GUI."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
tools = runpy.run_path(str(HERE/'check-cmm-tools.py'))
setup = tools['setup']
ROOT = setup['ROOT']
fat = runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))
icons = runpy.run_path(str(HERE/'check-desktop-icons.py'))
script = r"""
assert(_VERSION=="Lua 5.2")
assert(arg[1]=="test")
local ok,err=pcall(function() error('trap') end)
assert(not ok and err:match('trap'))
local co=coroutine.create(function(v) coroutine.yield(v*2) end)
assert(select(2,coroutine.resume(co,6))==12)
assert(type(debug.traceback())=='string')
assert(require('sample').n==42)
local t={5,1,3}; table.sort(t); assert(table.concat(t,':')=='1:3:5')
assert(math.abs(math.sin(math.pi/2)-1)<1e-9 and math.sqrt(81)==9)
assert(bit32.bxor(0x5a,0xff)==165)
assert(os.date('!%Y-%m-%d',0)=='1970-01-01')
assert(os.time{year=2000,month=1,day=1,hour=0}==946684800)
assert(string.format('%04d-%s',23,'lua')=='0023-lua')
local ok,kind,code=os.execute('/PROGRAMS/LUA.BIN -e "os.exit(7)"')
assert(not ok and kind=='exit' and code==7)
collectgarbage('collect')
local f=assert(io.open('/result.txt','wb'))
assert(f:write('native',string.char(0),'lua'))
assert(f:close())
local f=assert(io.open('/result.txt','rb'))
assert(f:read('*a')=='native'..string.char(0)..'lua')
assert(f:close())
print('LUA OK')
"""


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN','/PROGRAMS/LUA.BIN','/PROGRAMS/LUAC.BIN')
    manifest = {p: files[p] for p in paths}
    for name in ('CONSOLE','CALC'):
        manifest['/'+name+'.LUA'] = files['/KOLIBRIOS/DEVELOP/LUA/'+name+'.LUA']
    for name,src in [('CHECK',script),('SAMPLE','return {n=42}')]:
        path = work/(name+'.LUA')
        path.write_text(src)
        manifest['/'+path.name] = path
    disk = work/'test.img'
    disk.write_bytes(builder['build_image'](40, manifest,include_roms=False)[0])
    with setup['machine'](work/'guest',bin_dir,disk) as ui:
        def launch(command):
            ui.key('meta_l-r')
            tools['label'](ui,'Open a program',214,252,'ade8f4','182532')
            for ch in command:
                ui.key({'/':'slash','.':'dot',' ':'spc','-':'minus'}.get(ch,ch))
            ui.key('ret')
            ui.move(905,650)

        def text(value,row=0):
            tools['label'](ui,value,192,174+16*row,'c0c0c0','000000')

        def close():
            ui.key('esc')
            ui.wait('closed',lambda f: setup['DESKTOP']['pixels'](f,[(790,560)])[0]!=(0,0,0))

        launch('lua /check.lua test')
        text('LUA OK')
        close()
        launch('luac -v -o /out.luac /check.lua')
        text('Lua 5.2.0')
        close()
        binary=fat['Fat32'](disk.read_bytes(),long_names=True).read('/OUT.LUAC')
        assert binary.startswith(b'\x1bLua\x52') and binary[8]==8
        launch('lua /out.luac test')
        text('LUA OK')
        close()
        launch('lua')
        text('Lua 5.2.0')
        for ch in ('equal','6','shift-8','7','ret'):
            ui.key(ch)
        text('42',2)
        close()
        launch('lua /console.lua')
        text('Who are you?',1)
        for ch in ('k','6','4','ret'):
            ui.key(ch)
        text('Hello, mr.k64!',3)
        close()
        launch('lua /calc.lua')
        def display(value):
            ui.wait('LuaCalc '+value,lambda f: icons['lettering'](f,16,64,value,bytes(3)))
        display('0')
        for x,y in ((46,130),(106,160),(16,70),(136,130)):
            ui.click(10+x,34+y)
        ui.move(900,640)
        display('9')
        ui.click(150,22)
    assert setup['FAT'](disk.read_bytes()).read('/RESULT.TXT')==b'native\0lua'
    print('PASS Lua 5.2 native VM, modules, binary I/O, luac, REPL, console.lua and calc.lua')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,required=True)
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-lua-',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
