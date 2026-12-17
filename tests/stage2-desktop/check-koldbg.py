#!/usr/bin/env python3
"""KolDbg supervised load, register display, symbols and child lifecycle."""
import argparse
from pathlib import Path
import runpy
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
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/KOLDBG.BIN', '/PROGRAMS/SCANCODE.BIN')}
    sidecar = work / 'scancode.map'
    sidecar.write_bytes(b'.text\r\n  0x100400018 myentry\r\n')
    manifest['/PROGRAMS/SCANCODE.MAP'] = sidecar
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    with HW['machine'](work, bin_dir, disk, serial=f'file:{serial}'):
        ui = desktop(work)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())

        def command(text):
            for ch in text:
                ui.key({' ': 'spc', '?': 'shift-slash', '-': 'minus'}.get(ch, ch))
            ui.key('ret')

        def loaded(f):
            return status(f, 'Suspended') and matches(f, 128, 111, '0000000100400018', SILVER, BACK)

        run(ui, 'koldbg /programs/scancode.bin native64')
        ui.wait('suspended at first instruction', loaded)
        check_memory(ui, command)
        command('? myentry')
        ui.wait('automatic symbol file', lambda f: log(f, '= 0000000100400018h'))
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
        command('doload')
        ui.wait('original test program shortcut', loaded)
        command('detach')
        ui.wait('detached', lambda f: status(f, 'No program loaded'))
        ui.click(250, 70)
        command('quit')
        ui.wait('detached process survives', lambda f: any(
            matches(f, x, y, 'Key SCAN-codes', bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
            for x, y in ((216, 236), (344, 356))))
    print('PASS KolDbg suspended launch, symbols, RIP, live memory, paging, resume, suspend, reload, terminate and detach')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-koldbg-test-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
