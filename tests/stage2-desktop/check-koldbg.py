#!/usr/bin/env python3
"""KolDbg supervised load, register display, symbols and child lifecycle."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
matches = runpy.run_path(str(HERE / 'check-mp3info.py'))['matches']
YELLOW, SILVER, WHITE, BACK = (bytes.fromhex(s) for s in ('ffff00', 'c0c0c0', 'ffffff', '1d272f'))


def status(f, text):
    return matches(f, 64, 86, text, YELLOW, BACK)


def log(f, text):
    return any(matches(f, 64, 364 + 16*i, text, WHITE, BACK) for i in range(9))


def check_memory(ui, command):
    cyan, green = bytes.fromhex('00ffff'), bytes.fromhex('00ff00')

    def address(f, addr):
        return matches(f, 64, 239, f'{addr:016X}', cyan, BACK)

    command('d rdi')
    ui.wait('live argument bytes outside image', lambda f:
            matches(f, 64, 217, 'LIVE    DATA', green, BACK) and
            matches(f, 600, 239, 'native64', WHITE, BACK))
    ui.key('pgdn')
    ui.wait('next data page', lambda f: address(f, 0x1007EF000 + 7*16))
    ui.key('pgup')
    ui.wait('previous data page', lambda f: matches(f, 600, 239, 'native64', WHITE, BACK))
    command('d rsp-8')
    ui.wait('short read at stack end', lambda f: address(f, 0x1007FFFF8) and
            matches(f, 600, 239, '........        ', WHITE, BACK))
    command('d rsp')
    ui.wait('bad address keeps previous view', lambda f: address(f, 0x1007FFFF8) and
            log(f, 'Cannot read process memory at this address.'))
    command('u rip')
    ui.wait('live disassembly', lambda f:
            matches(f, 64, 217, 'LIVE    DISASSEMBLY', green, BACK) and
            matches(f, 464, 239, 'cld', WHITE, BACK))


def check(work, bin_dir):
    run = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
    desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk, serial = work / 'desktop.img', work / 'serial.log'
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/KOLIBRIOS/DEVELOP/KOLDBG', '/PROGRAMS/SCANCODE.BIN')}
    probe = work / 'step.bin'
    # PROCESS_SELF, NOP, CALL inc_r12, MOV ECX,3, LOOP $, NOP, exit, inc_r12.
    probe.write_bytes(struct.pack('<8sIIQ', b'K64APP01', 24, 24, 0) +
                      bytes.fromhex('b80a000000 bf01000000 0f05 90 e80e000000 b903000000 '
                                    'e2fe 90 31ff 31c0 0f05 49ffc4 c3'))
    manifest['/PROGRAMS/STEP.BIN'] = probe
    segmented = work / 'segmented.bin'
    header = struct.pack('<8sIIQQQII', b'K64APP01', 48, 48, 5, 0, 0, 4096, 8192)
    segmented.write_bytes((header+bytes.fromhex('90 31ff 31c0 0f05')).ljust(4096, b'\0')+b'GLOBAL')
    manifest['/SEG.BIN'] = segmented
    sidecar = work / 'scancode.map'
    # The last name must still resolve after exceeding the old byte and
    # entry limits. Keep all register expressions available as well.
    sidecar.write_bytes(b'.text\r\n'+b''.join(
        f'0x100400018 generated_label_{i}\r\n'.encode() for i in range(20000))
        + b'  0x100400018 myentry\r\n')
    manifest['/PROGRAMS/SCANCODE.MAP'] = sidecar
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    with HW['machine'](work, bin_dir, disk, serial=f'file:{serial}'):
        ui = desktop(work)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())

        def command(text):
            for ch in text:
                ui.key({' ': 'spc', '?': 'shift-slash', '-': 'minus', '=': 'equal', '/': 'slash', '.': 'dot'}.get(ch, ch))
            ui.key('ret')

        def loaded(f):
            return status(f, 'Suspended') and matches(f, 128, 111, '0000000100400018', SILVER, BACK)

        run(ui, '/kolibrios/develop/koldbg /programs/scancode.bin native64')
        ui.wait('suspended at first instruction', loaded)
        command('help')
        ui.wait('original help groups', lambda f: log(f, 'List of known command groups'))
        command('h control')
        ui.wait('end of long help', lambda f: log(f, 'p [<num>]'))
        ui.key('shift-pgup')
        ui.wait('older command output', lambda f: log(f, 'List of control commands') and
                matches(f, 704, 217, 'Shift+PgDn', YELLOW, BACK))
        ui.key('shift-pgdn')
        ui.wait('return to latest output', lambda f: log(f, 'p [<num>]') and
                not matches(f, 704, 217, 'Shift+PgDn', YELLOW, BACK))
        command('h data')
        ui.wait('native data commands', lambda f: log(f, 'u [<expression>]'))
        command('h breakpoints')
        ui.wait('breakpoint commands', lambda f: log(f, 'bl [<number>]'))
        command('h g')
        ui.wait('command syntax with continuation', lambda f: log(f, 'Usage: g') and
                log(f, '   or: g <expression>'))
        command('h doload')
        ui.wait('test program syntax', lambda f: log(f, 'Usage: doload'))
        command('h nope')
        ui.wait('reject unknown help topic', lambda f: log(f, 'Unknown command. Type help.'))
        # Keep a partially edited command and its caret while looking back.
        for k in ('h','spc','b','left','up'):
            ui.key(k)
        ui.wait('recall prior help', lambda f: matches(f, 80, 520, 'h nope', WHITE, BACK))
        for k in ('down','right','p','ret'):
            ui.key(k)
        ui.wait('restore command draft', lambda f: log(f, 'Usage: bp <expression>'))
        check_memory(ui, command)
        command('? myentry')
        ui.wait('automatic symbol file', lambda f: log(f, '= 0000000100400018h'))
        command('load-symbols /missing.map')
        ui.wait('failed replacement', lambda f: log(f, 'Cannot load map'))
        command('? myentry-rip')
        ui.wait('retained map and register aliases', lambda f: log(f, '= 0000000000000000h'))
        command('r rip')
        ui.wait('initial RIP', lambda f: log(f, 'rip = 0000000100400018'))
        command('g')
        ui.wait('resume', lambda f: status(f, 'Running'))
        ui.click(250, 70)
        command('d rip')
        ui.wait('running child has no live view', lambda f: log(f, 'Program is running'))
        command('stop')
        ui.wait('suspend after execution', lambda f: status(f, 'Suspended') and
                matches(f, 128, 111, '00000001004000', YELLOW, BACK))
        command('reload')
        ui.wait('reloaded at entry', loaded)
        command('terminate')
        ui.wait('terminated', lambda f: status(f, 'No program loaded') and log(f, 'Program terminated.'))
        command('load /seg.bin')
        ui.wait('segmented child', lambda f: status(f, 'Suspended') and
                matches(f, 128, 111, '0000000400000030', SILVER, BACK))
        command('? entry')
        ui.wait('high entry symbol', lambda f: log(f, '= 0000000400000030h'))
        command('d 408000000')
        ui.wait('live globals', lambda f: matches(f, 600, 239, 'GLOBAL....', WHITE, BACK))
        command('bp 400000031')
        command('g')
        ui.wait('high address breakpoint', lambda f: log(f, 'Hit BP 00 at 0000000400000031'))
        command('g')
        ui.wait('segmented exit', lambda f: status(f, 'No program loaded'))
        command('d 408000000')
        ui.wait('offline globals', lambda f: matches(f, 600, 239, 'GLOBAL....', WHITE, BACK) and
                matches(f, 64, 217, 'IMAGE   DATA', bytes.fromhex('00ff00'), BACK))
        print('PASS segmented K64APP01, high entry and breakpoint, live and offline global data')
        command('load /programs/step.bin')
        ui.wait('step probe', loaded)

        def stepped(rip):
            ui.wait(f'single step to {rip:x}', lambda f: status(f, 'Suspended') and
                    matches(f, 128, 111, f'{rip:016X}', YELLOW, BACK))

        command('r rbx=123456789')
        ui.wait('write register before first entry', lambda f: log(f, 'rbx = 0000000123456789'))
        command('r bh 42')
        ui.wait('write high byte', lambda f: log(f, 'bh = 42'))
        command('r rip=0')
        ui.wait('reject unmapped instruction pointer', lambda f: log(f, 'Register update rejected.'))
        command('s 0')
        ui.wait('reject zero count', lambda f: loaded(f) and log(f, 'Invalid step count.'))
        command('bp 0')
        ui.wait('reject non-executable breakpoint', lambda f: log(f, 'Not an executable address.'))
        command('bp rip')
        ui.wait('register breakpoint', lambda f: log(f, 'BP 00 enabled  0000000100400018') and
                matches(f, 192, 239, '*', YELLOW, BACK))
        ui.key('ret')  # Repeat the command including its expression.
        ui.wait('reject duplicate', lambda f: log(f, 'Duplicate breakpoint'))
        command('bp 100400024')
        command('bp 100400025')
        command('bd 0 1')
        ui.wait('disable two IDs', lambda f: not matches(f, 192, 239, '*', YELLOW, BACK) and
                log(f, 'BP 00 disabled 0000000100400018') and
                log(f, 'BP 01 disabled 0000000100400024'))
        command('be 1')
        command('bc 1 ff')
        ui.wait('invalid list rejected', lambda f: log(f, 'Invalid breakpoint number'))
        command('bl')
        ui.wait('list retains earlier ID', lambda f: log(f, 'BP 01 enabled  0000000100400024'))
        command('s 2')
        stepped(0x100400022)
        command('r rbx')
        ui.wait('preserve upper bits across resume', lambda f: log(f, 'rbx = 0000000123454289'))
        command('r r9=bh')
        ui.wait('write expression after trap', lambda f: log(f, 'r9 = 0000000000000042'))
        command('g 10040002a')
        stepped(0x100400024)
        ui.wait('break after syscall before temporary target', lambda f: log(f, 'Hit BP 01 at 0000000100400024'))
        command('g')
        stepped(0x100400025)
        ui.wait('continue from persistent breakpoint', lambda f: log(f, 'Hit BP 02 at 0000000100400025'))
        command('bc 0 1 2')
        command('bl')
        ui.wait('remove all three IDs', lambda f: log(f, 'No breakpoints.'))
        command('r r10=r9')
        ui.wait('register after syscall', lambda f: log(f, 'r10 = 0000000000000042'))
        ui.key('f8')
        stepped(0x10040002a)
        command('r r12')
        ui.wait('call ran to return', lambda f: log(f, 'r12 = 0000000000000001'))
        command('bp 10040002f')
        command('p 2')
        stepped(0x10040002f)
        ui.wait('stop inside multi-step proceed', lambda f: log(f, 'Hit BP 00 at 000000010040002F'))
        command('g')
        command('r rcx')
        ui.wait('loop returns to same address', lambda f: log(f, 'rcx = 0000000000000002'))
        command('bc 0')
        command('p')
        stepped(0x100400031)
        command('bp rip')
        command('reload')
        ui.wait('reload clears breakpoints', loaded)
        command('bl')
        ui.wait('new child has an empty list', lambda f: log(f, 'No breakpoints.'))
        command('s 2')
        stepped(0x100400022)
        ui.key('f7')
        stepped(0x100400024)
        ui.key('f7')
        stepped(0x100400025)
        ui.key('f8')
        stepped(0x10040002a)
        command('p 2')
        stepped(0x100400031)
        command('g 100400032')
        stepped(0x100400032)
        command('g')
        ui.wait('exit after stepping', lambda f: status(f, 'No program loaded'))
        command('doload')
        ui.wait('original test program shortcut', loaded)
        command('detach')
        ui.wait('detached', lambda f: status(f, 'No program loaded'))
        ui.click(250, 70)
        command('quit')
        ui.wait('detached process survives', lambda f: any(
            matches(f, x, y, 'Key SCAN-codes', bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
            for x, y in ((216, 236), (344, 356))))
    print('PASS KolDbg persistent execution breakpoints, suspended launch, symbols, register edits, F7/F8, step over, run to, syscall stepping, live memory, paging, resume, suspend, reload, terminate and detach')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-koldbg-test-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
