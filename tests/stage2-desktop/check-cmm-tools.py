#!/usr/bin/env python3
"""Exercise desktop C-- tools against a disposable FAT32 disk, without network access."""
import argparse
import hashlib
import os
import subprocess
import sys
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
setup = runpy.run_path(str(HERE/'check-setup.py'))
ROOT = setup['ROOT']


def check_export(work):
    sys.path.insert(0, str(ROOT/'tools'))
    from cmm64 import translate, read_source
    source = translate(read_source(ROOT/'user/acpi_install/acpi_install.cmm'))
    exporter, entry, _ = source.partition('void cmm_entry(')
    assert entry
    (work/'acpi-export.inc').write_text(exporter)
    subprocess.run([os.environ.get('CLANG', 'clang'), '-std=c++17', '-I', work,
                    HERE/'cmm/acpi-install-host.cpp', '-o', work/'acpi-host'], check=True)
    subprocess.run([work/'acpi-host'], check=True)
    print('PASS ACPI routing export, invalid snapshots and write failure')


def launch(ui, name):
    ui.click(32, 754)
    ui.click(100, 699)
    for ch in name:
        ui.key({' ': 'spc', '/': 'slash'}.get(ch, ch))
    ui.key('ret')
    ui.move(900, 640)


def label(ui, value, x, y, ink='222222', bg='f0f0f0', timeout=30):
    ui.wait(value, lambda f: setup['MATCH'](f, x, y, value,
                                             bytes.fromhex(ink), bytes.fromhex(bg)), timeout=timeout)


def check_local_image(work, bin_dir):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    image = work/'KolibriOS64.img'
    builder['write_efi_disk'](image, {'/EFI/BOOT/BOOTX64.EFI': bin_dir/'BOOTX64.EFI'})
    signature = work/'KolibriOS64.img.sha256'
    signature.write_text(hashlib.sha256(image.read_bytes()).hexdigest()+'  '+image.name+'\n')
    files = {path: manifest[path] for path in (
        '/PROGRAMS/RUN.BIN', '/PROGRAMS/OSUPDATE.BIN', '/PROGRAMS/FILES.BIN',
        '/SYS/File Managers/OPENDIAL', '/LIB/PROC_LIB.K64', '/LIB/SORT.K64',
        '/FONTS/CJK16.RAW')}
    files.update({'/'+p.name: str(p) for p in (image, signature)})
    disk = work/'local.img'
    disk.write_bytes(builder['build_image'](40, files)[0])
    with setup['machine'](work/'local', bin_dir, disk) as ui:
        launch(ui, 'osupdate')
        label(ui, 'Online Updater', 225, 148, '137bb0')
        ui.key('ret')
        ui.wait('folder chooser', lambda f: setup['DESKTOP']['pixels'](
            f, [(322,347),(322,393)]) == ((24,37,50),(48,75,101)))
        ui.key('f4')
        # Folder paths use the small 6x9 font. Match the slash in the root path.
        ui.wait('root selected', lambda f: setup['DESKTOP']['pixels'](
            f, [(229,256),(228,258),(227,260),(226,262)]) == ((51,51,51),)*4)
        ui.click(581, 381)
        # Poll the 450-pixel progress bar in quarters. A slow TCG runner
        # can take over three minutes, but a stalled read must time out.
        for offset in (112, 224, 336):
            ui.wait(f'local verification at {offset}/450', lambda frame:
                    setup['DESKTOP']['pixels'](frame, [(225+offset, 294)]) == ((0,146,216),),
                    timeout=90, interval=.5)
        label(ui, 'Checksum matched. Boot KolibriOS64.img via Ventoy.', 225, 319, timeout=90)
    print('PASS OSUpdate local UEFI disk and SHA-256 verification')


def check(work, bin_dir):
    disk = work/'tools.img'
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    # Keep the five stock launchers. A sixth exercises paging and launch.
    pins = '/SYS/SETTINGS/APPICONS.INI'
    config = Path(manifest[pins]).read_text()
    ini = work/'appicons.ini'
    ini.write_text(config.replace('[taskbar]', '/PROGRAMS/OSUPDATE.BIN=?\n[taskbar]'))
    manifest[pins] = str(ini)
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    with setup['machine'](work/'tools', bin_dir, disk) as ui:
        launch(ui, 'taskbar /status')
        label(ui, 'Enabled', 134, 124, 'ffffff', '3b3b3b')
        label(ui, 'eolite', 234, 439, 'ffffff', '323232')
        ui.click(517, 470)
        label(ui, 'OSUPDATE.B', 133, 439, 'ffffff', '323232')
        ui.key('f5')
        label(ui, 'eolite', 234, 439, 'ffffff', '323232')
        ui.click(517, 470)
        label(ui, 'OSUPDATE.B', 133, 439, 'ffffff', '323232')
        ui.click(163, 420)
        label(ui, 'Online Updater', 225, 148, '137bb0')
        ui.click(581, 381)
        label(ui, 'Select a writable destination folder first.', 225, 319)
        ui.key('esc')
        label(ui, 'Enabled', 134, 124, 'ffffff', '3b3b3b')
        ui.key('esc')
        launch(ui, 'nextinst')
        label(ui, 'Install the KolibriNext desktop theme?', 241, 248)
        ui.key('ret')
        label(ui, 'Install complete', 241, 322)
        ui.key('esc')
    volume = setup['FAT'](disk.read_bytes(), long_names=True)
    for name, directory in [('icon','/SETTINGS'), ('app_plus','/SETTINGS'), ('docky','/SYS/SETTINGS')]:
        data = (ROOT/'user/nextinst'/(name+'.ini')).read_bytes()
        assert volume.read(directory+'/'+name.upper()+'.INI') == data, name
    assert b'Attachment=0' in volume.read('/SETTINGS/TASKBAR.INI')
    assert volume.read('/SETTINGS/DOCKY64.CFG').startswith(b'KDK')
    print('PASS taskbar shortcut paging, reload and launch, offline update guard and KolibriNext installation')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        check_export(Path(tmp))
        check(Path(tmp), args.bin_dir.resolve())
        check_local_image(Path(tmp), args.bin_dir.resolve())
