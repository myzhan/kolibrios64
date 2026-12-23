#!/usr/bin/env python3
"""Check System Monitor, scheduler totals and mounted volume space in QEMU."""

import argparse
from configparser import ConfigParser
import os
from pathlib import Path
import runpy
import subprocess
import tempfile
import time


HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']


def check(work, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = work / 'sysprobe.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'sysmon-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = builder['load_manifest'](os.environ.get('K64_TEST_DESKTOP_MANIFEST', ROOT / 'user/desktop-manifest.json'))
    manifest['/PROGRAMS/SYSPROBE.BIN'] = probe
    # Supply stock keys plus unrelated bytes that the INI writer must retain.
    settings = work / 'app.ini'
    settings.write_bytes(b'[Other]\r\n; keep this line\r\nKey=test\r\n[Sysmon]\r\nshow_system=1\r\n')
    manifest['/SETTINGS/APP.INI'] = settings
    disk = work / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    ext = work / 'ext4.img'
    ext.write_bytes(runpy.run_path(str(HERE / 'check-ext.py'))['make_ext'](True)[0])
    exfat = work / 'exfat.img'
    runpy.run_path(str(HERE / 'check-exfat.py'))['bitmap_disk'](exfat, cycle=False)
    # Inspect the same writable volume used by the guest. A RAM disk
    # would leave the source APP.INI unchanged after saving settings.
    drives = (f'if=none,id=bootfs,format=raw,file={disk}',
              f'if=none,id=ext4,format=raw,file={ext}',
              f'if=none,id=exfat,format=raw,file={exfat}')
    devices = ('virtio-blk-pci-transitional,drive=bootfs', 'virtio-blk-pci,drive=ext4', 'virtio-blk-pci,drive=exfat')
    guest = work / 'guest'
    serial = guest / 'serial.log'

    def text(frame, x, y, value, background='f0f0f0'):
        expected = HW['glyph_line'](value, bytes.fromhex('121212'), bytes.fromhex(background))
        return HW['crop'](frame, x, y, len(value)*8, 16) == expected

    def wait(label, predicate):
        HW['wait_frame'](guest, label, predicate)

    with HW['machine'](guest, bin_dir, cpus=2, serial=f'file:{serial}', drives=drives, devices=devices):
        wait('boot', lambda _: serial.is_file() and 'K64-SMP-APP-OK' in serial.read_text())
        ui = DESKTOP(guest)
        ui.click(990, 161)
        ui.click(990, 161)
        wait('system-panel', lambda f: text(f, 424, 229, 'KolibriOS System Panel', 'dce0e7'))
        ui.key('pgdn')
        wait('monitoring', lambda f: text(f, 172, 306, 'Monitoring'))
        ui.click(319, 346)
        wait('sysmon', lambda f: text(f, 180, 136, 'Process'))
        # Account for both FAT copies and any new files created during boot.
        fat = runpy.run_path(str(HERE.parent / 'stage2-fs/fat32_model.py'))['Fat32']
        volume = fat(disk.read_bytes())
        free = sum(volume.fat_entry(c)==0 for c in range(2,volume.clusters+2))
        total_mb = volume.clusters*volume.cluster_bytes >> 20
        free_mb = free*volume.cluster_bytes >> 20
        wait('disk-capacity', lambda f: text(f,484,355,f'System disk: {free_mb} MB free of {total_mb} MB'))
        wait('secondary-volumes', lambda f:
             text(f, 484, 414, 'Disk 1: 0 MB free of 0 MB') and
             text(f, 484, 463, 'Disk 2: 127 MB free of 128 MB'))
        wait('stock-filter-setting', lambda f: text(f, 184, 546, '[x] System', 'e2e4e8'))
        # At the minimum height all K64 task slots fit on one page.
        # Capture the actual PID, since the guest chooses it at boot.
        first = []

        def first_process(frame):
            if not (text(frame,180,509,'PID ','e2e4e8')
                    and text(frame,338,509,'Threads ','e2e4e8')
                    and HW['crop'](frame,179,170,1,1)==bytes.fromhex('67cceb')):
                return False
            first.append(HW['crop'](frame,180,509,152,16))
            return True

        def same_pid(frame):
            return HW['crop'](frame,180,509,152,16)==first[0]

        wait('first-pid', first_process)
        ui.key('pgdn')
        wait('page-last', lambda f: not same_pid(f) and text(f,180,509,'PID ','e2e4e8'))
        ui.key('pgup')
        wait('page-first', same_pid)

        def order(x, arrow):
            return lambda f: text(f,x,136,arrow) and same_pid(f)

        digits = {HW['glyph_line'](ch, bytes.fromhex('121212'), bytes.fromhex(bg)): ch
                  for bg in ('67cceb', 'ffffff', 'f0f0f0') for ch in '0123456789 '}

        def ram_order(frame, descending):
            if not order(366,'v' if descending else '^')(frame):
                return False
            values = []
            for i in range(11):
                strip = HW['crop'](frame,310,172+25*i,72,16)
                value = ''.join(digits.get(b''.join(strip[j:j+24] for j in
                                range(x,len(strip),216)), '?') for x in range(0,216,24))
                if not value.strip():
                    break
                if '?' in value:
                    return False
                amount = int(value.replace(' ', ''))
                if value != f'{amount:9,}'.replace(',', ' '):
                    return False
                values.append(amount)
            return len(values)>=2 and values==sorted(values, reverse=descending)

        ui.click(332,144)
        ui.move(990,675)
        wait('ram-descending', lambda f: ram_order(f,True))
        ui.key('f2')
        wait('ram-ascending', lambda f: ram_order(f,False))
        ui.key('f3')
        wait('cpu-descending', order(432,'v'))
        ui.key('f1')
        wait('name-ascending', order(244,'^'))
        ui.key('f4')
        wait('slot-order', lambda f: order(244,' ')(f) and
             HW['crop'](f,179,170,1,1)==bytes.fromhex('67cceb'))
        # The panel that launched SysMon is alive. Cancel without ever
        # confirming a termination or interrupting the rest of the test.
        ui.key('delete')
        wait('confirm-pid', lambda f: text(f,199,451,'Terminate PID ','e2e4e8')
             and text(f,336,472,'Cancel (Esc)','ffffff'))
        ui.click(366,478)
        ui.move(990,675)
        wait('cancelled-termination', same_pid)
        ui.key('tab')
        ui.drag((857, 579), (945, 639))
        ui.move(990, 675)

        def resized(frame):
            return (HW['crop'](frame, 947, 641, 1, 1) == bytes.fromhex('788690')
                    and text(frame, 184, 606, '[ ] System', 'e2e4e8')
                    and text(frame, 484, 355, 'System disk: '))

        wait('resized-monitor', resized)
        ui.key('spc')
        wait('compact', lambda f: text(f, 180, 136, 'Process') and not text(f, 484, 355, 'System disk: '))
        ui.key('spc')
        wait('expanded', resized)
        ui.move(245, 180)
        HW['monitor'](guest, 'mouse_button 2')
        time.sleep(.15)
        HW['monitor'](guest, 'mouse_button 0')
        title = HW['glyph_line']('Thread Info', bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
        wait('thread-info', lambda f: any(HW['crop'](f, x+16, y+16, 88, 16) == title
                                          for x, y in ((192, 224), (320, 344), (256, 284), (384, 404))))
        ui.key('esc')
        wait('return-to-monitor', resized)
        ui.key('spc')
        ui.key('esc')
        wait('panel-after-save', lambda f: text(f, 172, 306, 'Monitoring'))
        raw = fat(disk.read_bytes()).read('/SETTINGS/APP.INI')
        assert raw.startswith(b'[Other]\r\n; keep this line\r\nKey=test\r\n'), raw
        ini = ConfigParser()
        ini.read_string(raw.decode('ascii'))
        assert [ini.getint('Sysmon', key) for key in
                ('x','y','w','h','show_sensors','show_system')] == [162,100,788,544,0,0], raw
        ui.click(319, 346)
        wait('compact-restored', lambda f: text(f, 184, 606, '[ ] System', 'e2e4e8')
             and not text(f, 484, 355, 'System disk: '))
        ui.key('spc')
        wait('expanded-restored', resized)
        ui.key('esc')
        ui.key('esc')

        ui.click(854, 160)
        ui.click(854, 160)
        special = {' ': 'spc', '/': 'slash', '.': 'dot'}
        for key in 'run /programs/sysprobe.bin':
            ui.key(special.get(key, key))
        ui.key('ret')
        statuses = [HW['glyph_line'](f'Exit status: {status}', b'\xe9\xed\xf2', b'\x10\x17\x1f')
                    for status in range(5)]

        def passed(frame):
            for row in range(17):
                pixels = HW['crop'](frame, 204, 234 + 16*row, 8*14, 16)
                if pixels in statuses:
                    status = statuses.index(pixels)
                    if status:
                        raise ValueError(f'System Monitor probe failed at stage {status}')
                    return True
            return False

        wait('syscall-probe', passed)
    print('PASS: System Monitor, page keys, column sorting, PID retention, cancel termination, resize and APP.INI, scheduler cycles, FAT32 allocation and reclamation, EXT and exFAT volume meters')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-sysmon.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve())
