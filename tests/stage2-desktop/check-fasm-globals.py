#!/usr/bin/env python3
"""Cross-assemble the original GIF Viewer and verify FASM 1 deferred data blocks."""
import argparse
from pathlib import Path
import re
import runpy
import struct
import tempfile

HERE = Path(__file__).resolve().parent
defs = runpy.run_path(str(HERE/'check-fasm-predefines.py'))
cli, suite, ROOT, FASM, programs = (defs[k] for k in ('cli', 'suite', 'ROOT', 'FASM', 'programs'))
GIF = 'other/outdated/gifview/'
TREE = 'fs/unz/file_tree.inc'
BROWSER = 'other/outdated/sysxtree/sysxtree.asm'
BASE = 0x100400000


def check(work, bin_dir, tools, require):
    files = cli['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    headers = ('kglobals.inc', 'macros.inc')
    sdk = {'/PROGRAMS/'+name for name in headers}
    extra = {k: path for k, path in files.items() if k in ('/FASM', '/PROGRAMS/FASM.BIN')
             or k.startswith('/FASM/') or k in sdk}
    if tools:
        extra['/PROGRAMS/FASM.BIN'] = tools/'fasm.bin'
        for name in headers:
            for prefix in ('/FASM/', '/PROGRAMS/'):
                extra[prefix+name] = tools/name
    for name in headers:
        assert (ROOT/extra['/PROGRAMS/'+name]).read_bytes() == (ROOT/extra['/FASM/'+name]).read_bytes()

    def add(name, data):
        path = work/name.lstrip('/')
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(data)
        extra[name] = path

    add('/nested.asm', b"""use64
org 100400000h
include 'kglobals.inc'
include 'kglobals.inc'
macro item tag, val
    iglobal_nested
        tag db val
    endg_nested
    uglobal_nested
        tag#data dd 42
    endg_nested
end macro
item first, 1
item second, 2
db 'X'
IncludeAllGlobals
IncludeAllGlobals
dq first,second,firstdata,seconddata
""")
    add('/order.asm', b"""use32
include 'kglobals.inc'
iglobal
    db 'A',0
    dd alpha
endg
uglobal
    align 8
    alpha dd 99
endg
include 'other.inc'
IncludeUGlobals
IncludeIGlobals
iglobal
    db 'after'
endg
IncludeIGlobals
""")
    add('/other.inc', b"""iglobal
    db 'B',0
    dd beta
endg
uglobal
    beta db 1,2,3
endg
""")
    add('/cond.asm', b"""include 'kglobals.inc'
style equ GREEN
if ~ (style in <RED, GREEN, BLUE>)
    err
end if
iglobal
    if style eq RED
        err
    else if style eq GREEN
        db 23
    end if
    if ~(style in <WHITE, BLACK>)
        db 17
    end if
endg
value = 37
alias equ value
if alias eq value
    db 8
end if
IncludeIGlobals
""")
    add('/bad.asm', b"include 'kglobals.inc'\niglobal\ndb 99\n")
    add('/badnest.asm', b"include 'kglobals.inc'\nuglobal\niglobal\ndb 99\nendg\n")
    cases = [(FASM+'/nested.asm /nested', 0), (FASM+'/order.asm /order', 0),
             (FASM+'/cond.asm /cond', 0), (FASM+'-e1 /bad.asm /nested', 2),
             (FASM+'-e1 /badnest.asm /nested', 2)]

    missing = [programs/f for f in (GIF+'gifview.asm', GIF+'gif_lite.inc', TREE, BROWSER)
               if not (programs/f).is_file()]
    if missing and require:
        raise FileNotFoundError(missing)
    if not missing:
        for name in ('gifview.asm', 'gif_lite.inc'):
            extra['/PROGRAMS/'+GIF+name] = programs/GIF/name
        # build_en.bat writes this file immediately before invoking FASM.
        add('/PROGRAMS/'+GIF+'lang.inc', b'lang fix en_US\r\n')
        cases.append((FASM+'-s /gif.dbg /PROGRAMS/'+GIF+'gifview.asm /viewer', 0))
        for mode in ('PALETTE', 'MENUETOS', 'OTHER'):
            add('/'+mode+'.asm', b"use32\ninclude 'macros.inc'\nCOLOR_ORDER equ "+mode.encode()+
                b"\ninclude '/PROGRAMS/"+GIF.encode()+b"gif_lite.inc'\n"+
                b"dd ReadGIF.globalColor, ReadGIF.block_ofs, ReadGIF.gif_workarea, tail\nIncludeUGlobals\ntail:\n")
            cases.append((FASM+'/'+mode+'.asm /'+mode, 0))

        # Include the original file-tree constants and both global blocks.
        # Its unrelated FASM 1 p2p macro is never called by those declarations.
        tree = (programs/TREE).read_bytes()
        add('/tree.inc', tree[:tree.index(b'macro p2p')]+tree[tree.index(b'uglobal'):])
        add('/tree.asm', b"""include 'macros.inc'
KOS_APP_START
CODE
rdFoldforTree: ret
include 'tree.inc'
DATA
UDATA
KOS_APP_END
""")
        cases.append((FASM+'/tree.asm /tree', 0))

        browser = (programs/BROWSER).read_bytes()
        blocks = re.findall(rb'(?ms)^iglobal\s*\n.*?^endg\s*$', browser)
        assert len(blocks) == 6
        add('/browser.asm', b"include 'kglobals.inc'\n"+b'\n'.join(blocks)+b'\nIncludeIGlobals\n')
        cases.append((FASM+'/browser.asm /browser', 0))

    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _ in cases], memory=256)
    for (cmd, want), (rc, log) in zip(cases, results, strict=True):
        assert rc == want, (cmd, want, rc, log[:800])
        assert b'Please define COLOR_ORDER' not in log
    assert b'missing endg' in results[3][1] and b'nested global block' in results[4][1]
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert read('/nested') == b'X\2\1'+bytes(8)+struct.pack('<4Q', BASE+2, BASE+1, BASE+7, BASE+3)
    assert read('/order') == bytes(12)+struct.pack('<2sI2sI', b'B\0', 0, b'A\0', 8)+b'after'
    assert read('/cond') == bytes([8, 23, 17])
    print('PASS 64-bit nested declarations, reverse block order, alignment, repeated flushes and rejected malformed blocks')
    if missing:
        print('SKIP upstream project inputs unavailable')
        return
    data = read('/viewer')
    magic, version, entry, end, mem, stack, params, path = struct.unpack_from('<8s7I', data)
    assert (magic, version, end, mem, stack, params, path) == (b'MENUET01', 1, len(data), 4<<20, 4<<20, end, 0)
    assert 36 < entry < end and b'GIF8' in data[36:entry]
    assert b'GIF  VIEWER\0' in data and b'/sys/meos.gif' in data
    # filename, entered, colors, three animation counters and GIF_info
    base = (end+257+4+40+12+20+3) & ~3
    workspace = base+15*4+16384
    assert struct.unpack_from('<5I', data, end-20) == (0, 0, 0, 1<<20, workspace)
    labels = read('/gif.dbg').splitlines()
    for name, address in [('START', entry), ('filename', end), ('ReadGIF.globalColor', base),
                          ('ReadGIF.anim_delay', base+52), ('ReadGIF.gif_workarea', base+60),
                          ('workarea', workspace), ('Image', workspace+(1<<20))]:
        assert f'0x{address:X} {name}'.encode() in labels, (name, address)
    for mode in ('PALETTE', 'MENUETOS', 'OTHER'):
        data = read('/'+mode)
        start = (len(data)+3) & ~3
        offset = 28 if mode == 'PALETTE' else 32
        assert struct.unpack_from('<4I', data, len(data)-16) == (start, start+offset, start+offset+4,
                                                                 start+offset+4+16384)
    assert read('/MENUETOS') != read('/OTHER')
    print('PASS complete original GIF Viewer, animated interlaced palette and three single-image GIF Lite configurations')

    # DDt remains inline after RET. The initialized block points into
    # uninitialized buffers and back into CODE through rdFoldforTree.
    data = read('/tree')
    assert data[36:45] == b'\xc3'+bytes(4)+b'hd0\0'
    assert struct.unpack_from('<6I', data, 45) == (13, 110, 284, 300, 11, 0)
    assert struct.unpack_from('<5IBII', data, 69) == (1, 0, 0, 26, 98+2048, 0, 98, 36)
    top = ((98+2048+32+304*26+8+31) & ~31)+2048
    assert len(data) == 98 and struct.unpack_from('<3I', data, 16) == (98, top, top)
    layout = struct.pack('<15I', 15, 72, 350, 41, 0, 0, 8, 0xffffff, 0x778877, 0x335533, 0x224422, 10, 20, 350, 12)
    text = b''.join(s for block in reversed(blocks[:-1]) for s in re.findall(rb"\bdb\s+'([^']*)'", block))
    assert read('/browser') == layout+text
    print('PASS original Unz file tree with DATA/UDATA and all six initialized SysXTree blocks')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--tools', type=Path, help='private directory containing fasm.bin and SDK headers')
    parser.add_argument('--require-upstream', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-fasm-globals.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.tools.resolve() if args.tools else None,
              args.require_upstream)
