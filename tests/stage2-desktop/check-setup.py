#!/usr/bin/env python3
"""Verify System Settings apply/save, cold restore, caption rendering and speaker mute."""
import argparse
from contextlib import contextmanager
import os
from pathlib import Path
import runpy
import subprocess
import tempfile
import time
from types import SimpleNamespace

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))
AC97SND = runpy.run_path(str(HERE / 'check-ac97snd.py'))
PIANO = runpy.run_path(str(HERE / 'check-piano.py'))
MATCH = AC97SND['mp3info']['matches']
ROOT = DESKTOP['ROOT']
RUNNER = DESKTOP['runtime']['runner']
RUNTIME = DESKTOP['runtime']
FAT = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))['Fat32']


@contextmanager
def machine(art, bin_dir, disk, capture=None, *, pcie=False, cpu='qemu64,+popcnt', memory=128,
            pause_shutdown=False):
    art.mkdir()
    esp = RUNNER['make_esp'](str(art), str(bin_dir))
    opts = SimpleNamespace(qemu='qemu-system-x86_64', mem=memory, cpu=cpu,
                           disk=str(disk), desktop=True, display='none',
                           smp=2 if pcie else 1,
                           speaker_audio=f'wav,path={capture}' if capture else None)
    argv = RUNNER['qemu_argv'](opts, str(art), esp, machine='q35' if pcie else 'pc')
    if pause_shutdown:
        argv.append('-no-shutdown')
    if pcie:
        argv += ['-device', 'pcie-root-port,addr=0x08,port=8,chassis=8',
                 '-device', 'pcie-root-port,addr=0x09,port=9,chassis=9']
    else:
        argv += ['-device', 'pci-testdev,addr=0x10']
    with (art / 'qemu.log').open('w') as log:
        vm = subprocess.Popen(argv, cwd=art,
                              stdout=log, stderr=subprocess.STDOUT)
        try:
            ui = DESKTOP['Desktop'](art)
            serial = art / 'serial.log'
            ui.wait('boot', lambda _: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
            yield ui
        finally:
            if vm.poll() is None:
                vm.terminate()
            vm.wait(timeout=10)


def text(label, x, y, ink='e9edf2'):
    return lambda frame: MATCH(frame, 192+x, 192+y, label,
                               bytes.fromhex(ink), bytes.fromhex('182532'))


def caption(height, mode):
    label = 'System settings'
    width = len(label) * 8
    ink = bytes.fromhex('333333')
    bitmap = RUNTIME['glyph_line'](label, ink, bytes(3))
    pixels = bytearray()
    for row in range(height):
        background = bytes([RUNTIME['TITLE_ACTIVE'][(24-height)//2+row]])*3
        gray = bytes((channel // 4) * 3 + 12 for channel in background)
        start = (row * 16 // height) * width * 3
        line = bitmap[start:start + width * 3]
        for x in range(width):
            pos = x * 3
            color = line[pos:pos + 3]
            if color != ink:
                color = background
            if color != ink and mode:
                left = x % 8 > 0 and line[pos - 3:pos] == ink
                right = x % 8 < 7 and line[pos + 3:pos + 6] == ink
                if left:
                    color = gray if mode == 'gray' else background[:1] + gray[1:]
                elif right:
                    color = gray if mode == 'gray' else gray[:2] + background[2:]
            pixels.extend(color)
    y = 168 + (24 - height) // 2

    def matches(frame):
        rows = ((row * 1024 + 200) * 3 for row in range(y, y + height))
        return b''.join(frame[start:start + width * 3] for start in rows) == pixels

    return matches


def probe_pci(ui, disk, name, args=''):
    def reported(_):
        fs = FAT(disk.read_bytes(), long_names=True)
        paths = {entry.name for entry in fs.readdir('/')}
        assert 'PCIFAIL.OK' not in paths, 'PCI configuration system call probe failed'
        return name in paths and fs.read('/' + name) == b'OK'

    AC97SND['run_command'](ui, '/programs/pciprobe.bin' + args)
    ui.wait(name, reported)


def check(art, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    ini = art / 'system.ini'
    ini.write_bytes(b'[mouse]\r\nspeed=4\r\n[system]\r\nlanguage=en\r\nspeaker mute=off\r\n'
                    b'[low-level]\r\nLBA=OFF\r\nPCI=ON\r\n')
    manifest['/SETTINGS/SYSTEM.INI'] = ini
    fork = Path(os.environ.get('FASM2_DIR', str(ROOT.parent / 'fasm2'))).resolve()
    assembler = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    probe = art / 'pciprobe.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'",
                    str(HERE / 'setup-pci-probe.asm'), str(probe)],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    manifest['/PROGRAMS/PCIPROBE.BIN'] = probe
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])

    muted = art / 'muted.wav'
    with machine(art / 'first', bin_dir, disk, muted) as ui:
        ui.click(990, 161)
        ui.click(990, 161)
        ui.wait('System Panel', lambda frame:
                MATCH(frame,424,229,'KolibriOS System Panel',
                      bytes.fromhex('121212'),bytes.fromhex('dce0e7')))
        ui.click(798, 387)
        ui.wait('initial language', text('English', 206, 18))
        ui.wait('initial speaker state', text('Off', 206, 58))
        ui.wait('initial legacy LBA setting', text('Off', 206, 178))
        ui.wait('initial PCI setting', text('On', 206, 218))
        ui.wait('initial caption', caption(16, None))
        ui.click(548, 217)
        ui.click(548, 258)
        ui.click(552, 294)
        ui.click(552, 334)
        ui.click(552, 334)
        ui.click(552, 374)
        ui.click(514, 414)
        ui.wait('edited font height', text('18', 206, 138))
        ui.wait('edited smoothing mode', text('Grayscale', 206, 98))
        ui.wait('caption before applying changes', caption(16, None))
        ui.key('ret')
        ui.wait('apply settings', text('Applied for this session.', 12, 306, 'acbccd'))
        ui.wait('resized grayscale caption', caption(18, 'gray'))
        ui.key('f2')
        ui.wait('save confirmation', text('Settings saved for next boot.', 12, 306, 'acbccd'))
        ui.key('esc')
        probe_pci(ui, disk, 'PCIOFF.OK')
        AC97SND['run_command'](ui, 'startmus')
        time.sleep(2)

    config = FAT(disk.read_bytes(), long_names=True).read('/SETTINGS/SYSTEM.INI')
    assert all(setting in config.splitlines() for setting in
               (b'language=fi', b'speaker mute=on', b'speed=4',
                b'font height=18', b'font smoothing=on', b'LBA=on', b'PCI=off')), config
    if muted.exists() and muted.stat().st_size > 44:
        assert not PIANO['measure_tones'](muted, .04), 'speaker emitted tones while muted'

    audible = art / 'audible.wav'
    with machine(art / 'second', bin_dir, disk, audible) as ui:
        AC97SND['run_command'](ui, 'pcidev')
        ui.wait('PCI Device Enumerator shows persisted denial', lambda frame:
                MATCH(frame, 208, 524, 'PCI access is disabled in System Settings.',
                      bytes.fromhex('172737'), bytes.fromhex('ffffff')) or
                MATCH(frame, 336, 644, 'PCI access is disabled in System Settings.',
                      bytes.fromhex('172737'), bytes.fromhex('ffffff')))
        ui.key('esc')
        AC97SND['run_command'](ui, 'setup')
        ui.wait('language restored after cold boot', text('Finnish', 206, 18))
        ui.wait('speaker mute restored after cold boot', text('On', 206, 58))
        ui.wait('font height restored after cold boot', text('18', 206, 138))
        ui.wait('smoothing restored after cold boot', text('Grayscale', 206, 98))
        ui.wait('legacy LBA flag restored after cold boot', text('On', 206, 178))
        ui.wait('PCI access disabled after cold boot', text('Off', 206, 218))
        ui.wait('restored caption pixels', caption(18, 'gray'))
        ui.click(552, 294)
        ui.click(620, 294)
        ui.wait('subpixel caption', caption(18, 'subpixel'))
        ui.click(514, 258)
        ui.click(620, 258)
        ui.wait('apply speaker setting alone', text('Applied for this session.', 12, 306, 'acbccd'))
        ui.wait('keep subpixel caption when applying speaker setting', caption(18, 'subpixel'))
        ui.click(552, 414)
        ui.click(620, 414)
        ui.key('esc')
        probe_pci(ui, disk, 'PCION.OK')
        AC97SND['run_command'](ui, 'startmus')
        time.sleep(2)
    assert PIANO['measure_tones'](audible, .04), 'speaker did not play after unmuting'
    assert FAT(disk.read_bytes(), long_names=True).read('/SETTINGS/SYSTEM.INI') == config
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    with machine(art / 'ecam', bin_dir, disk, pcie=True) as ui:
        probe_pci(ui, disk, 'PCIECAM.OK', ' ecam')
    print('PASS: Setup settings, caption pixels, cold restore, PCI access gate and ECAM')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-setup.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve())
