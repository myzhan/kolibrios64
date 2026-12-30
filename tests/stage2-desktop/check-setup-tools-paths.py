#!/usr/bin/env python3
"""Exercise Setup and @SS with the original SYSTEM.INI layout and a real idle minute."""

import argparse
from pathlib import Path
import runpy
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
setup = runpy.run_path(str(HERE / 'check-setup.py'))
assemble = runpy.run_path(str(HERE / 'check-startup-paths.py'))['assemble']
terminal = runpy.run_path(str(HERE / 'check-whois.py'))['terminal_text']
ROOT, text = setup['ROOT'], setup['text']
INI, OTHER = '/SYS/SETTINGS/SYSTEM.INI', '/SETTINGS/SYSTEM.INI'

# Change the file after boot while the screen saver is disabled. Only an
# explicit @SS reload can arm it. Disturb the three live pointer settings
# independently, then query them again after SETUP BOOT.
PROBE = """
use64
include 'user/common/system.inc'
include 'user/common/pointer-config.inc'
include 'user/common/file-write.inc'
org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq 0
result = 0x100600000
start:
        cmp     byte [rdi],'a'
        jne     .sample
        mov     edi,MUTATE_WRITE_AT
        lea     rsi,[ini_file]
        lea     rdx,[one]
        mov     r10d,1
        mov     r9d,TIMEOUT_OFFSET
        mov     eax,11
        syscall
        test    rax,rax
        jnz     .exit
        xor     ebx,ebx
.change:
        mov     edi,SYSTEM_POINTER_CONFIG
        mov     esi,ebx
        mov     edx,7
        mov     eax,SYS_SYSTEM
        syscall
        inc     ebx
        cmp     ebx,3
        jb      .change
.sample:
        xor     ebx,ebx
        mov     rbp,result
.next:
        mov     edi,SYSTEM_POINTER_CONFIG
        mov     esi,ebx
        mov     rdx,-1
        mov     eax,SYS_SYSTEM
        syscall
        mov     [rbp+rbx],al
        inc     ebx
        cmp     ebx,3
        jb      .next
        mov     edi,MUTATE_APPEND_FILE
        lea     rsi,[output]
        mov     rdx,rbp
        mov     r10d,3
        mov     eax,11
        syscall
.exit:
        xor     edi,edi
        xor     eax,eax
        syscall
ini_file db '/SYS/SETTINGS/SYSTEM.INI',0
output db '/MOUSE.LOG',0
one db '1'
"""


def launch(ui, command):
    ui.key('meta_l-r')
    ui.wait('Run dialog', lambda f: any(
        setup['MATCH'](f, x, y, 'Open a program', bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
        for x, y in ((214, 252), (342, 372), (342, 368))))
    for char in command:
        ui.key({' ': 'spc', '/': 'slash', '@': 'shift-2', '-': 'minus'}.get(char, char))
    ui.key('ret')


def check(work, bin_dir, tools):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    # No aliases for Setup, @SS or the actual saver.
    paths = ('/SYS/SETUP', '/SYS/@SS', '/SYS/DEMOS/SPIRAL', '/PROGRAMS/RUN.BIN',
             '/PROGRAMS/TERM.BIN')
    manifest = {name: files[name] for name in paths}
    if tools:
        manifest['/SYS/SETUP'] = tools / 'setup.bin'
        manifest['/SYS/@SS'] = tools / 'scrsaver.bin'
    original = (b'\xef\xbb\xbf' + b'; Keep this line.\r\n'*240 +
                b'[screensaver]\r\ntimeout=0\r\nprogram=/sys/demos/spiral\r\n'
                b'available=demos/web|demos/spiral\r\n'
                b'[mouse]\r\nspeed=4\r\nacceleration=3\r\ndouble_click_delay=61\r\n'
                b'[system]\r\nlanguage=de\r\nspeaker mute=off\r\nfont smoothing=sbp\r\n'
                b'font height=17\r\n[low-level]\r\nLBA=on\r\nPCI=off\r\n'
                b'[custom]\r\nleave=untouched\r\n').ljust(65536, b' ')
    alternate = b'[system]\r\nlanguage=it\r\nfont height=19\r\n'
    manifest[INI] = work / 'original.ini'
    manifest[INI].write_bytes(original)
    manifest[OTHER] = work / 'fallback.ini'
    manifest[OTHER].write_bytes(alternate)
    offset = original.index(b'timeout=0') + len(b'timeout=')
    manifest['/PROBE'] = assemble(work, 'probe', PROBE.replace('TIMEOUT_OFFSET', str(offset)))
    disk = work / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])

    def volume():
        return setup['FAT'](disk.read_bytes(), long_names=True)

    def report(expected):
        fs = volume()
        return any(e.name == 'MOUSE.LOG' for e in fs.readdir('/')) and fs.read('/MOUSE.LOG') == expected

    with setup['machine'](work/'edit', bin_dir, disk) as ui:
        launch(ui, '/sys/setup')
        ui.wait('German from primary file', text('German', 206, 18))
        ui.wait('subpixel rendering', setup['caption'](17, 'subpixel'))
        ui.wait('legacy LBA on', text('On', 206, 178))
        ui.wait('PCI off', text('Off', 206, 218))
        ui.click(548, 217)
        ui.click(552, 334)
        ui.wait('edited language', text('Russian', 206, 18))
        ui.key('f2')
        ui.wait('Save all', text('Settings saved for next boot.', 12, 306, 'acbccd'))
        ui.wait('saving alone does not apply', setup['caption'](17, 'subpixel'))
        ui.key('esc')
        saved = original.replace(b'language=de', b'language=ru').replace(b'height=17', b'height=18')
        assert volume().read(INI) == saved and volume().read(OTHER) == alternate
        launch(ui, '/probe arm')
        ui.wait('mutated pointer settings', lambda _: report(bytes([7, 7, 7])))
        launch(ui, '/sys/setup boot')
        launch(ui, '/probe')
        ui.wait('SETUP BOOT restores the three mouse values',
                lambda _: report(bytes([7, 7, 7, 4, 3, 61])))
        launch(ui, '/sys/setup')
        ui.wait('live language reload', text('Russian', 206, 18))
        ui.wait('live font reload', setup['caption'](18, 'subpixel'))
        ui.key('esc')
        start = time.monotonic()
        launch(ui, 'term --exec /sys/@ss')
        prompt = terminal('[Program exited] Status 0')
        ui.wait('monitor rearmed', prompt)
        grid = [(x, y) for y in range(5, 768, 5) for x in range(5, 1024, 5)]

        def spiral(frame):
            colors = setup['DESKTOP']['pixels'](frame, grid)
            if all(c == (0, 0, 0) or (min(c) == 0 and max(c) == 255) for c in colors):
                return colors if len(set(colors)) > 150 else None

        print('Setup save, BOOT and @SS reload passed. Waiting one idle minute for Spiral.')
        first = ui.wait('Spiral starts from the original path', spiral, timeout=110, interval=1)
        assert time.monotonic() - start >= 55, 'saver started before a minute of idle time'
        ui.wait('Spiral hue cycle', lambda f: (value := spiral(f)) and value != first)
        ui.move(590, 350)
        ui.wait('pointer motion wakes @ss and returns to terminal', prompt)

    with setup['machine'](work/'cold', bin_dir, disk) as ui:
        launch(ui, '/sys/setup')
        ui.wait('cold boot uses edited language', text('Russian', 206, 18))
        ui.wait('cold boot uses edited subpixel size', setup['caption'](18, 'subpixel'))
    assert volume().read(INI) == saved.replace(b'timeout=0', b'timeout=1')
    assert volume().read(OTHER) == alternate

    oversized = original.ljust(65537, b' ')
    manifest[INI].write_bytes(oversized)
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    with setup['machine'](work/'overflow', bin_dir, disk) as ui:
        launch(ui, '/sys/setup')
        ui.wait('oversize does not select fallback', text('English', 206, 18))
        ui.key('f2')
        ui.wait('reject oversized file', text('Could not save the settings.', 12, 306, 'acbccd'))
    assert volume().read(INI) == oversized and volume().read(OTHER) == alternate
    # A machine with no configured saver still accepts the stock @SS entry.
    del manifest[INI], manifest[OTHER]
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    with setup['machine'](work/'missing', bin_dir, disk) as ui:
        launch(ui, 'term --exec /sys/@ss')
        ui.wait('no configured saver', terminal('[Program exited] Status 0'))
    print('PASS original Setup, BOOT pointer restore, @SS idle launch and wake, cold restore and bounds')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--tools', type=Path, help='optional directory of staged applications')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-setup-tools.', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve(), args.tools and args.tools.resolve())
