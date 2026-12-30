#!/usr/bin/env python3
"""Use only temporary QEMU media for APM, END and RDsave power workflows."""
import argparse
from pathlib import Path
import re
import runpy
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE/'check-setup.py'))
hw = runpy.run_path(str(HERE/'check-hardware-boot.py'))
acpi = runpy.run_path(str(HERE/'check-battery.py'))
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
fat = runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))
matches = runpy.run_path(str(HERE/'check-mp3info.py'))['matches']
message = runpy.run_path(str(HERE/'check-rdsave.py'))['message']
INI = '/SYS/SETTINGS/RDSAVE.INI'
SETTINGS = b'; keep my settings\r\n[settings]\r\nautosave=0\r\nother=yes\r\n'
TARGET = '/SNAP/BOOT.IMG'


def command(ui, name):
    ui.open_run()
    for c in '/sys/'+name:
        ui.key({'/': 'slash', ' ': 'spc'}.get(c, c))
    ui.key('ret')
    ui.move(944, 690)


def disk_image(work, name, *, artwork):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/SYS/APM', '/SYS/END', '/SYS/RDSAVE', '/PROGRAMS/RUN.BIN')}
    if artwork:
        manifest['/SYSTEM/END.RAW'] = files['/SYSTEM/END.RAW']
    preferences = work/'rdsave.ini'
    preferences.write_bytes(SETTINGS)
    app = work/'app.ini'
    app.write_bytes(b'[RDSave]\r\npath=0:/SNAP/BOOT.IMG\r\nautoclose=0\r\n')
    old = work/'previous.img'
    old.write_bytes(b'previous image')
    manifest.update({INI: preferences, '/SYS/SETTINGS/APP.INI': app, TARGET: old})
    disk = work/name
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False,
                     writable_paths=(INI, TARGET), data_reserve_bytes=3 << 20)[0])
    return disk


def volume(disk):
    return fat['Fat32'](disk.read_bytes(), long_names=True)


def label(ui, text, x=361, y=485, ink='e9edf2', bg='182532'):
    ui.wait(text, lambda f: matches(f, x, y, text, bytes.fromhex(ink), bytes.fromhex(bg)))


def checkbox(ui, on):
    label(ui, '[X]' if on else '[ ]', 361, 466, 'ade8f4')


def power(guest, reboot):
    until = time.monotonic()+55
    while time.monotonic() < until:
        serial = (guest/'serial.log').read_bytes()
        if b'K64-POWER-EFI-RESET' in serial:
            assert b'K64-POWER-EFI-RETURNED' not in serial
            if reboot and serial.count(b'K64-FOUNDATION-OK') >= 2:
                return
            if not reboot and 'shutdown' in hw['monitor'](guest, 'info status').lower():
                return
        time.sleep(.2)
    raise ValueError('guest UEFI power transition did not complete')


def check_apm(ui, guest):
    def events():
        return re.findall(r'ide_bus_exec_cmd[^\n]*state (0x[0-9a-f]+).*cmd[ =]0x(e[0157])\b',
                          (guest/'qemu.log').read_text().lower())

    def apm(text, x=112, y=292, ink='142537'):
        label(ui, text, x, y, ink, 'ffffff')

    def toggle(text):
        label(ui, 'F4 Toggle: '+text, 124, 366, '142537', 'bbd5e6')

    command(ui, 'apm')
    apm('30 sec', 360, 172, '347636')
    ui.key('f6')
    apm('150 min', 360, 172, '347636')
    ui.click(154, 174)
    ui.move(944, 690)
    apm('30 sec', 360, 172, '347636')
    print('PASS /SYS/APM ACPI battery selection and sub-minute discharge time')
    tests = [('SATA AHCI', 'SATA-ONE', 48), ('PCI IDE', 'IDE-TWO', 56)]
    states = {}
    for i, (bus, serial, size) in enumerate(tests, 1):
        ui.key(str(i))
        apm(bus, 112, 229)
        apm(serial, 172, 340)
        apm(str(size), 388, 340)
        toggle('Standby')
        start = len(events())
        ui.key('f4')
        apm('Put the selected disk in standby?')
        ui.key('esc')
        toggle('Standby')
        assert all(code == 'e5' for _, code in events()[start:])
        ui.click(145, 372)
        ui.move(944, 690)
        apm('Put the selected disk in standby?')
        ui.key('ret')
        apm('Standby command completed.')
        toggle('Idle')
        transitions = [(slot, code) for slot, code in events()[start:] if code != 'e5']
        assert [code for slot, code in transitions] == ['e7', 'e0'], transitions
        assert transitions[0][0] == transitions[1][0]
        states[i] = transitions[0][0]
    assert states[1] != states[2]
    for i, (bus, serial, size) in enumerate(tests, 1):
        ui.key(str(i))
        apm(serial, 172, 340)
        toggle('Idle')
        start = len(events())
        ui.key('f4')
        apm('Return the selected disk to idle?')
        ui.key('ret')
        apm('Idle command completed.')
        toggle('Standby')
        assert [(slot, code) for slot, code in events()[start:] if code != 'e5'] == [(states[i], 'e1')]
    ui.key('esc')
    print('PASS SATA and IDE serial, MiB, cancel and per-disk F4 toggle with FLUSH, STANDBY, IDLE trace')


def with_ramdisk(work, bin_dir):
    # A raw 1440 KiB firmware image is distinct from the filesystem on
    # the external boot disk. Every sector has an independently known value.
    raw = work/'firmware.img'
    original = b''.join(i.to_bytes(4, 'little')*128 for i in range(1, 2881))
    raw.write_bytes(original)
    disk = disk_image(work, 'desktop.img', artwork=True)
    media = [work/'sata.img', work/'ide.img']
    for path, size in zip(media, (48, 56), strict=True):
        path.write_bytes(builder['build_image'](size_mib=size, include_roms=False)[0])
    drives = [f'if=none,id=d{i},format=raw,file={path}' for i, path in enumerate((disk, *media))]
    devices = ('virtio-blk-pci,drive=d0', 'ich9-ahci,id=sata',
               'ide-hd,bus=sata.0,drive=d1,serial=SATA-ONE',
               'ide-hd,bus=ide.0,unit=1,drive=d2,serial=IDE-TWO')
    guest = work/'ram'
    serial = guest/'serial.log'
    battery, items = acpi['battery'], acpi['items']
    table = acpi['ssdt'](work/'PWRTEST.aml', battery(0, items(1, 12000, 100, 11000)) +
                         battery(1, items(1, 12000, 30000, 11000)))
    with hw['machine'](guest, bin_dir, raw, memory=256, cpus=2, serial=f'file:{serial}', drives=drives,
                       devices=devices, trace=('ide_bus_exec_cmd',), acpi_tables=(table,)):
        ui = setup['DESKTOP']['Desktop'](guest)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes(), timeout=60)
        check_apm(ui, guest)
        command(ui, 'rdsave')
        label(ui, '0:/SNAP/BOOT.IMG', 217, 256, '141414', 'ffffff')
        ui.key('esc')
        command(ui, 'end')
        checkbox(ui, False)
        ui.key('ctrl-s')
        checkbox(ui, True)
        ui.key('esc')
        command(ui, 'end')
        checkbox(ui, False)
        assert volume(disk).read(INI) == SETTINGS
        ui.click(400, 472)
        ui.move(944, 690)
        checkbox(ui, True)
        ui.key('end')
        power(guest, reboot=False)
    assert volume(disk).read(INI) == SETTINGS.replace(b'autosave=0', b'autosave=1')
    assert volume(disk).read(TARGET) == original == raw.read_bytes()
    for path, size in zip(media, (48, 56), strict=True):
        assert path.read_bytes() == builder['build_image'](size_mib=size, include_roms=False)[0]
    print('PASS /SYS/RDSAVE configured path, /SYS/END cancel, h save of all 2880 sectors before guest poweroff')


def without_ramdisk(work, bin_dir):
    disk = disk_image(work, 'disk-only.img', artwork=False)
    guest = work/'disk-only'
    with setup['machine'](guest, bin_dir, disk, pcie=True, memory=256) as ui:
        command(ui, 'end')
        checkbox(ui, False)
        label(ui, 'Shut down ', 377, 325, 'ade8f4')
        ui.key('home')
        label(ui, 'Kernel reload unavailable')
        ui.click(519, 441)
        ui.move(944, 690)
        ui.wait('manual RDsave', lambda f: message(f, 'No firmware RAM disk loaded'))
        ui.key('esc')
        ui.key('ctrl-s')
        checkbox(ui, True)
        ui.key('ret')
        label(ui, 'No firmware RAM disk loaded')
        assert volume(disk).read(TARGET) == b'previous image'
        assert b'K64-POWER-EFI-RESET' not in (guest/'serial.log').read_bytes()
        ui.key('esc')
        command(ui, 'end')
        checkbox(ui, True)
        ui.key('ctrl-s')
        checkbox(ui, False)
        ui.key('ret')
        power(guest, reboot=True)
    assert volume(disk).read(INI) == SETTINGS
    assert volume(disk).read(TARGET) == b'previous image'
    print('PASS disk-only END, no bitmap or aliases, failed autosave prevents reset, explicit opt-out and UEFI reboot')


def check(work, bin_dir):
    with_ramdisk(work, bin_dir)
    without_ramdisk(work, bin_dir)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-power-tools-', dir='/tmp') as tmp:
        check(Path(tmp), parser.parse_args().bin_dir.resolve())
