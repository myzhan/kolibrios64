#!/usr/bin/env python3
"""Browse ATAPI data discs and control PCI IDE and AHCI trays in QEMU."""
import argparse
from pathlib import Path
import runpy

image_test = runpy.run_path(str(Path(__file__).with_name('check-virtdisk.py')))
ImageDesktop = image_test['ImageDesktop']
Fat32 = image_test['Fat32']
Fat32Error = image_test['Fat32Error']
make_iso = image_test['make_iso']
IDE_PAYLOAD = image_test['OPTICAL_PAYLOAD']
SATA_PAYLOAD = IDE_PAYLOAD.replace(b'Optical', b'SATA-CD')


def prepare(art, disk):
    (art / 'ide.iso').write_bytes(make_iso())
    (art / 'sata.iso').write_bytes(make_iso(True).replace(IDE_PAYLOAD, SATA_PAYLOAD))
    builder = image_test['builder']
    root = image_test['ROOT']
    manifest = image_test['fixture_manifest'](builder, root / 'user/desktop-manifest.json')
    manifest['/PROGRAMS/OPTPROBE.BIN'] = root / 'build/native-test/optprobe.bin'
    script = art / 'cdroots.shs'
    script.write_text('#SHS\ncd 1:/\ncd /cd0/1\ncp notice.txt 0:/CDROOT.TXT\n'
                      'cd 2:/\ncd /sr0\ncp joliet.txt 0:/SRROOT.TXT\n', encoding='ascii')
    manifest['/CDROOTS.SHS'] = script
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])


def check(art, disk, mixed, tray):
    ui = ImageDesktop(art)
    monitor = image_test['desktop']['runtime']['monitor']

    def run(command):
        ui.click(32, 754)
        ui.click(100, 699)
        ui.type_line(command)
        ui.keys('ret')
        ui.move(990, 700)

    def browse(path):
        run('files ' + path)
        ui.text('Optical path is open', 332, 352, path, 'ade8f4')

    def eject(backend):
        output = monitor(art, 'eject -f ' + backend)
        assert 'error' not in output.lower() and 'not found' not in output.lower(), output
        ui.keys('down', 'f3')
        ui.text('Ejected disc cannot serve cached bytes', 332, 607, 'Could not read this path.', 'ade8f4')

    def wait_marker(path):
        def observed(_):
            volume = Fat32(disk.read_bytes())
            assert 'SWAP.ERR' not in {entry.name for entry in volume.root()}, 'native descriptor probe failed'
            try:
                return volume.read(path) == b'1'
            except Fat32Error:
                return False
        ui.wait(path, observed)

    def insert(backend, filename):
        output = monitor(art, f'change {backend} "{art / filename}" raw')
        assert 'error' not in output.lower() and 'not found' not in output.lower(), output

    def swap(backend, flag, replacement):
        run('optprobe ' + flag)
        wait_marker('/HELD.TXT')
        output = monitor(art, 'eject -f ' + backend)
        assert 'error' not in output.lower() and 'not found' not in output.lower(), output
        wait_marker('/EMPTY.TXT')
        insert(backend, replacement)
        wait_marker('/SWAP.OK')

    def copy(drive, name, payload):
        browse(f'/{drive}/1/')
        ui.text('Optical file is listed', 396, 405, name)
        ui.keys('down', 'f3')
        ui.text('Read through ATAPI', 732, 380, payload[:16].decode('ascii'))
        ui.keys('end')
        last = (len(payload) - 1) // 160 * 160
        final = ''.join(chr(b) if 32 <= b <= 126 else '.' for b in payload[last:last + 16])
        ui.text('Seek to the last optical sector', 732, 380, final)
        ui.keys('backspace', 'down', 'f5')
        ui.type_line(f'/{drive}.txt')
        ui.keys('ret')

        def data_matches(_):
            volume = Fat32(disk.read_bytes(), long_names=True)
            try:
                return volume.read(f'/{drive}.txt') == payload
            except Fat32Error:
                return False

        ui.wait('FAT32 copy matches the disc', data_matches)
        ui.keys('f4')
        ui.type_line('blocked.txt')
        ui.keys('ret')
        ui.type_line('no')
        ui.keys('ret')
        ui.text('Optical writes are blocked', 332, 607, 'Operation failed.', 'ade8f4')

    if tray:
        def wait_tray(backend, opened):
            def observed(_):
                info = monitor(art, 'info block').splitlines()
                for number, line in enumerate(info):
                    if line.startswith((backend + ':', backend + ' (')):
                        state = 'tray open' if opened else 'tray closed'
                        return any(state in text for text in info[number+1:number+5])
                return False
            ui.wait(f'{backend} tray is {"open" if opened else "closed"}', observed)

        run('optprobe t')
        wait_marker('/HELD.TXT')
        run('cd_tray')
        ui.text('SATA and IDE optical devices listed', 645, 364, 'Drive 3')
        ui.keys('right', 'right', 'delete')
        ui.text('IDE eject accepted', 344, 496, 'Eject completed.', 'ade8f4')
        wait_tray('opticalide', True)
        wait_marker('/EMPTY.TXT')
        ui.keys('f2')
        ui.text('IDE load accepted', 344, 496, 'Load completed.', 'ade8f4')
        wait_tray('opticalide', False)
        wait_marker('/SWAP.OK')

        ui.click(566, 443)
        ui.text('AHCI eject accepted', 344, 496, 'Eject completed.', 'ade8f4')
        wait_tray('opticaldisc', True)
        ui.click(566, 405)
        ui.text('AHCI load accepted', 344, 496, 'Load completed.', 'ade8f4')
        wait_tray('opticaldisc', False)

        ui.text('Empty AHCI drive is listed', 453, 364, 'Drive 1')
        ui.click(470, 443)
        ui.text('Empty AHCI tray eject accepted', 344, 496, 'Eject completed.', 'ade8f4')
        wait_tray('emptytray', True)
        ui.click(470, 405)
        ui.text('Empty AHCI tray load accepted', 344, 496, 'Load completed.', 'ade8f4')
        wait_tray('emptytray', False)
        ui.keys('esc')
        browse('/sr0/1/')
        ui.text('Loaded SATA disc is readable again', 396, 405, 'JOLIET.TXT')
        ui.keys('down', 'f3')
        ui.text('New SATA descriptor reads the loaded disc', 732, 380, SATA_PAYLOAD[:16].decode('ascii'))
        print('PASS: CD Tray controls IDE and AHCI, retires old descriptors and remounts after loading')

        ui.keys('backspace', 'esc')
        run('kfm')
        ui.text('Classic KFM started', 124, 168, '0:/', 'ade8f4', '365672')
        ui.keys('alt-f1', 'up', 'delete')
        wait_tray('opticalide', True)
        ui.keys('insert')
        wait_tray('opticalide', False)
        ui.keys('ret')
        ui.text('Selecting the IDE drive opens its assigned volume', 124, 168, '2:/', 'ade8f4', '365672')
        print('PASS: Classic KFM ejects and reloads an optical tray and opens the corresponding volume')
        return

    if mixed:
        run('hddinfo')
        ui.text('Boot disk is visible', 552, 414, 'VirtIO block', '142537', 'ffffff')
        ui.keys('f6')
        ui.text('SATA optical transport is reported', 552, 414, 'SATA (ATAPI)', '142537', 'ffffff')
        ui.keys('f6', 'f6')
        ui.text('IDE optical transport is reported', 552, 414, 'PCI IDE (ATAPI)', '142537', 'ffffff')
        ui.keys('esc')
        copy('sr0', 'JOLIET.TXT', SATA_PAYLOAD)
        ui.keys('esc')
        # The compatibility aliases and conventional numeric volumes reach
        # the same file system. The empty SATA tray publishes no volume.
        browse('1:/')
        ui.text('Numeric volume points to the SATA disc', 396, 405, 'JOLIET.TXT')
        ui.keys('esc')
        run('term /cdroots.shs')

        def shell_copied_both_discs(_):
            volume = Fat32(disk.read_bytes())
            try:
                return (volume.read('/CDROOT.TXT'), volume.read('/SRROOT.TXT')) == (IDE_PAYLOAD, SATA_PAYLOAD)
            except Fat32Error:
                return False

        ui.wait('Shell enters optical aliases from another selected volume', shell_copied_both_discs)
        ui.keys('esc')
        swap('opticaldisc', 's', 'ide.iso')
        browse('2:/')
        insert('emptytray', 'sata.iso')
        ui.keys('f6')
        ui.text('New SATA tray gets a volume', 332, 352, '3:/', 'ade8f4')
        ui.text('New disc contents are visible', 396, 405, 'JOLIET.TXT')
        ui.keys('esc')
    copy('cd0', 'NOTICE.TXT', IDE_PAYLOAD)
    if mixed:
        eject('opticalide')
    else:
        ui.keys('esc')
        swap('opticalide', 'i', 'sata.iso')
    print('PASS: ATAPI discovery, read-only copy, runtime insertion and replacement, stale files and directories rejected')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    parser.add_argument('disk', type=Path, nargs='?')
    parser.add_argument('--prepare', action='store_true')
    parser.add_argument('--mixed', action='store_true')
    parser.add_argument('--tray', action='store_true')
    args = parser.parse_args()
    if args.prepare:
        prepare(args.art, args.disk)
    else:
        check(args.art, args.disk, args.mixed, args.tray)
