#!/usr/bin/env python3
"""Build Lua 5.2 and luac with both guest compilers, then exchange bytecode."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
stock = runpy.run_path(str(HERE/'check-lua.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']
LUA = SDK+'LUA/'
BUILD = SDK+'BUILD/'


def calculator(work, bin_dir, program, files):
    disk = work/'calculator.img'
    app = work/'lua.bin'
    app.write_bytes(program)
    manifest = {'/PROGRAMS/RUN.BIN': files['/PROGRAMS/RUN.BIN'], '/L.BIN': app,
                '/C.LUA': files['/KOLIBRIOS/DEVELOP/LUA/CALC.LUA']}
    disk.write_bytes(suite['builder']['build_image'](manifest=manifest, include_roms=False)[0])
    with suite['setup']['machine'](work/'gui', bin_dir, disk) as ui:
        ui.key('meta_l-r')
        stock['tools']['label'](ui, 'Open a program', 214, 252, 'ade8f4', '182532')
        for ch in '/l.bin /c.lua':
            ui.key({'/':'slash', '.':'dot', ' ':'spc'}.get(ch, ch))
        ui.key('ret')
        ui.move(900,640)
        def display(value):
            ui.wait('LuaCalc '+value, lambda f: stock['icons']['lettering'](f,16,64,value,bytes(3)))
        display('0')
        for x,y in ((46,130),(106,160),(16,70),(136,130)):
            ui.click(10+x,34+y)
        ui.move(900,640)
        display('9')
        ui.click(150,22)
    print('PASS guest-built Lua runs the KolibriOS calculator and responds to mouse input')


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    paths = (BUILD+'LUA.RSP', BUILD+'LUAC.RSP', BUILD+'TINYCC.RSP', SDK+'LIB/LIBC.A',
             '/KOLIBRIOS/DEVELOP/LUA/CONSOLE.LUA')
    extra = {p: f for p, f in files.items() if p.startswith((LUA, SDK+'TINYCC/')) or p in paths}
    check = stock['script'].replace('/PROGRAMS/LUA.BIN', '/k.bin')
    for name, body in {
        'check.lua': check,
        'sample.lua': 'return {n=42}',
        'wrong.lua': 'return +',
        'first.lua': 'value = 7',
        'second.lua': 'print(value * 6)',
        'binding.lua': '''assert(os.setlocale("C") == "C")
assert(os.setlocale("other") == nil)
assert(math.huge > 1.7976931348623157e308 and math.huge == 1/0)
assert(not pcall(window, 1))
assert(not pcall(makebutton, 1))
assert(not pcall(textout, 1))
assert(not pcall(drawpixel, 1))
assert(not pcall(drawline, 1))
assert(type(sysdate()) == 'number' and type(systime()) == 'number')
print("bindings OK")''',
    }.items():
        path = work/name
        path.write_text(body)
        extra['/'+name] = path
    commands, expected, streams = [], [], []
    def add(command, marker=b'', status=0, stdin=b''):
        commands.append(command)
        expected.append((marker, status))
        streams.append(stdin)
    add('@'+BUILD.lower()+'tinycc.rsp -o /cc')
    for tool, prefix in [('k',''),('t','!/cc ')]:
        for app, suffix in [('lua',''),('luac','c')]:
            add(f'{prefix}@{BUILD.lower()}{app}.rsp -MD -o /{tool}{suffix}.bin')
        lua, luac = f'!/{tool}.bin ', f'!/{tool}c.bin '
        add(lua+'-v', b'Lua 5.2.0')
        add(lua+'-i', b'42', stdin=b'=6*7\nos.exit(0)\n')
        add(lua+'-e "print(6*7)"', b'42')
        add(lua+'/check.lua test', b'LUA OK')
        add(lua+'/binding.lua', b'bindings OK')
        add(lua+'/kolibrios/develop/lua/console.lua', b'Hello, mr.K64 user!', stdin=b'K64 user\n')
        add(luac+f'-v -o /{tool}.luac /check.lua', b'Lua 5.2.0')
        add(luac+f'-l -p /{tool}.luac', b'RETURN')
        add(luac+'-p /wrong.lua', b'wrong.lua:1:', 1)
        add(luac+f'-s -o /{tool}2.luac /first.lua /second.lua')
    for left, right in [('k','t'), ('t','k')]:
        add(f'!/{left}.bin /{right}.luac test', b'LUA OK')
        add(f'!/{left}.bin /{right}2.luac', b'42')
    results = suite['run_batch'](work, bin_dir, extra, commands, memory=384, stdin=streams)
    for cmd, (marker, status), (code, log) in zip(commands, expected, results, strict=True):
        assert code==status and marker in log, (cmd,code,log[-700:])
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    for name in ('K','KC','T','TC'):
        assert fs.read('/'+name+'.BIN').startswith(b'K64APP01')
        deps = fs.read('/'+name+'.D').upper()
        for src in ('LUA.C' if len(name)==1 else 'LUAC.C','LVM.C','LPARSER.C','LDUMP.C'):
            assert (LUA+src).encode() in deps, (name,src)
    for suffix in ('.LUAC','2.LUAC'):
        chunk = fs.read('/K'+suffix)
        assert chunk.startswith(b'\x1bLua\x52') and chunk[8]==8 and chunk==fs.read('/T'+suffix)
    assert fs.read('/RESULT.TXT')==b'native\0lua'
    print('PASS KTCC and self-built TinyCC, Lua 5.2.0, luac, modules, errors and binary streams')
    print('PASS identical 64-bit bytecode, cross-execution and stripped multiple inputs')
    calculator(work,bin_dir,fs.read('/T.BIN'),files)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-lua.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
