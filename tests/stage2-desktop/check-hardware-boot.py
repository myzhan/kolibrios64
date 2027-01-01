#!/usr/bin/env python3
"""Boot with no emulated UART or VirtIO devices and exercise the GOP path."""

import argparse
import gzip
import os
from pathlib import Path
import runpy
import shutil
import subprocess
import sys
import time
from contextlib import contextmanager
from threading import BoundedSemaphore

REPO = Path(__file__).resolve().parents[2]
runtime = runpy.run_path(str(Path(__file__).with_name('check-runtime.py')))
launcher = runtime['runner']
capture = runtime['capture']
monitor = runtime['monitor']
glyph_line = runtime['glyph_line']
# Parallel QEMU fixtures can share a runner, but each full assembly uses GiBs.
kernel_assemblies = BoundedSemaphore(2)


def stop_qemu(proc, timeout=15):
    """Reap even an emulator whose main loop no longer handles SIGTERM."""
    if proc.poll() is not None:
        return
    proc.terminate()
    try:
        proc.wait(timeout=timeout)
    except subprocess.TimeoutExpired:
        proc.kill()
        proc.wait(timeout=5)
        # The guest assertions have their own timeouts. A successful forced
        # reap during teardown should not undo their result.
        print(f"QEMU {proc.pid} needed SIGKILL after {timeout}s of shutdown", file=sys.stderr)


def input_topology(machine, devices, input_devices):
    """Keep explicit input fixtures intact and share existing xHCI buses."""
    # Controller, HID failure, storage hotplug and digitizer fixtures may
    # depend on a particular number of hosts, occupied ports or empty buses.
    # input_devices=False leaves even a completely empty topology alone.
    if input_devices is False or (input_devices is None and 'i8042=off' in machine.split(',')):
        return ()
    models = [device.split(',', 1)[0] for device in devices]
    keyboard = 'usb-kbd' not in models
    mouse = not any(model in ('usb-mouse', 'usb-tablet') for model in models)
    if input_devices is None and ('usb-kbd' in models or 'usb-mouse' in models):
        return ()
    if not keyboard and not mouse:
        return ()
    for model, device in zip(models, devices):
        if model in ('qemu-xhci', 'nec-usb-xhci'):
            # Attach after the fixture's own devices, leaving their assigned
            # port numbers and PCI order unchanged.
            host = next((word[3:] for word in device.split(',') if word.startswith('id=')), None)
            if host is None:
                return ()
            return launcher['usb_input_devices'](host, mouse=mouse, keyboard=keyboard)
    if input_devices is None and any(m.endswith(('uhci', 'ohci', 'ehci')) for m in models):
        return ()
    return launcher['usb_input_devices'](mouse=mouse, keyboard=keyboard)


@contextmanager
def machine(art, bin_dir, ramdisk=None, *, machine='pc', serial='none',
            devices=(), drives=(), chardevs=(), memory=None, vga='std', trace=(), nodefaults=False,
            cpus=1, x2apic=False, qmp=False, speaker_audio=None, vnc_socket=None, acpi_tables=(), netdevs=(),
            input_devices=None, cpu='qemu64,+popcnt'):
    art.mkdir(parents=True, exist_ok=True)
    esp = Path(launcher['make_esp'](str(art), str(bin_dir)))
    payload = esp / 'EFI/RAMDISK.IMG'
    if ramdisk:
        shutil.copyfile(ramdisk, payload)
    else:
        payload.unlink(missing_ok=True)
    if memory is None:
        memory = launcher['desktop_memory_mib'](payload.stat().st_size if ramdisk else 0)
    if x2apic or cpus > 255:
        cpu += ',+x2apic,enforce=on'
    devices = tuple(devices)
    devices += input_topology(machine, devices, input_devices)
    machine = launcher['usb_machine'](machine)
    if speaker_audio is not None:
        machine += ',pcspk-audiodev=k64speaker'
    argv = [
        'qemu-system-x86_64', '-machine', machine, '-accel', 'tcg', '-m', str(memory), '-cpu', cpu,
        '-smp', str(cpus),
        '-bios', str(REPO / 'OVMF.fd'), '-drive', launcher['esp_drive'](str(esp)),
        '-display', 'none', '-vga', vga, '-serial', serial, '-nic', 'none',
        '-monitor', f'unix:{art / "monitor.sock"},server=on,wait=off',
        '-no-reboot', '-no-shutdown',
    ]
    if qmp:
        argv.extend(('-qmp', f'unix:{art / "qmp.sock"},server=on,wait=off'))
    if vnc_socket is not None:
        argv.extend(('-vnc', f'unix:{vnc_socket}'))
    if speaker_audio is not None:
        argv.extend(('-audiodev', f'wav,id=k64speaker,path={speaker_audio}'))
    if nodefaults:
        argv.append('-nodefaults')
    for table in acpi_tables:
        argv.extend(('-acpitable', f'file={table}'))
    for drive in drives:
        argv.extend(('-drive', drive))
    for chardev in chardevs:
        argv.extend(('-chardev', chardev))
    for backend in netdevs:
        argv.extend(('-netdev', backend))
    for device in devices:
        argv.extend(('-device', device))
    for event in trace:
        argv.extend(('-trace', f'enable={event}'))
    # The guest is started asynchronously. A previous boot marker could
    # otherwise release the caller before the new monitor socket exists.
    boot_log = art / 'serial.log'
    if serial == f'file:{boot_log}':
        boot_log.unlink(missing_ok=True)
    with (art / 'qemu.log').open('w') as log:
        proc = subprocess.Popen(argv, cwd=art, stdout=log, stderr=subprocess.STDOUT)
        try:
            yield payload
        except BaseException as failure:
            # Keep the failing guest operation as the primary exception.
            try:
                stop_qemu(proc)
            except (OSError, subprocess.TimeoutExpired) as cleanup:
                if hasattr(failure, 'add_note'):
                    failure.add_note(f'QEMU cleanup: {cleanup}')
            raise
        else:
            stop_qemu(proc)


def fixture_kernel(case, bin_dir, edits):
    """Build a normal kernel from an isolated tree with precise source edits."""
    tree = case / 'source'
    tree.mkdir(parents=True, exist_ok=True)
    shutil.copytree(REPO / 'kernel', tree / 'kernel', dirs_exist_ok=True)
    for directory in ('build', 'user'):
        link = tree / directory
        if not link.is_symlink():
            link.symlink_to(REPO / directory, target_is_directory=True)
    for path, before, after in edits:
        source_file = tree / 'kernel' / path
        source = source_file.read_text()
        if source.count(before) != 1:
            raise ValueError(f'{path}: wrong number of fixture anchors for {before}')
        source_file.write_text(source.replace(before, after))
    output = case / 'bin'
    output.mkdir(exist_ok=True)
    shutil.copyfile(bin_dir / 'BOOTX64.EFI', output / 'BOOTX64.EFI')
    fork = Path(os.environ.get('FASM2_DIR', str(REPO.parent / 'fasm2'))).resolve()
    assembler = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    with kernel_assemblies:
        subprocess.run([assembler, "-iInclude 'fasm2.inc'", str(tree / 'kernel/kernel64.asm'),
                        str(output / 'KERNEL64.BIN')],
                       env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    return output


def wait_frame(art, name, probe):
    deadline = time.monotonic() + 40
    ppm = None
    while time.monotonic() < deadline:
        try:
            ppm = capture(art, name=name + '.ppm')
        except (OSError, ValueError):
            time.sleep(0.15)
            continue
        result = probe(ppm)
        if result:
            return result
        time.sleep(0.15)
    failure_dir = os.environ.get('K64_TEST_FAILURE_DIR')
    if failure_dir:
        evidence = Path(failure_dir) / f'{art.name}-{name}'
        evidence.mkdir(parents=True, exist_ok=True)
        if ppm:
            (evidence / 'screen.ppm.gz').write_bytes(gzip.compress(ppm))
        for filename in ('serial.log', 'qemu.log'):
            source = art / filename
            if source.exists():
                with source.open('rb') as stream:
                    stream.seek(max(0, source.stat().st_size - 65536))
                    (evidence / filename).write_bytes(stream.read())
    raise ValueError(f'{art.name}: missing {name}')


def crop(ppm, x, y, width, height):
    screen_width, screen_height, rgb = runtime['parse_ppm'](ppm)
    if (screen_width, screen_height) == (1024, 768):
        scale = 1
    elif (screen_width, screen_height) == (2048, 1536):
        scale = 2
    else:
        return b''
    return b''.join(
        rgb[offset:offset + 3]
        for row in range(y, y + height)
        for col in range(x, x + width)
        for offset in ((row * screen_width + col) * scale * 3,)
    )


def text(art, name, x, y, label, ink, background, rows=16):
    pixels = glyph_line(label, bytes.fromhex(ink), bytes.fromhex(background))
    expected = pixels[:len(label) * 8 * 3 * rows]
    wait_frame(art, name, lambda ppm: crop(ppm, x, y, len(label) * 8, rows) == expected)


def wait_desktop(art, name='desktop'):
    wallpaper = (REPO / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()

    def desktop(ppm):
        locations = [(10, 200), (500, 300), (16, 747)]
        for x, y in locations:
            offset = (1024 * y + x) * 4
            if crop(ppm, x, y, 1, 1) != wallpaper[offset:offset + 3][::-1]:
                return False
        return True

    wait_frame(art, name, desktop)


def check(art, bin_dir):
    image = REPO / 'build/fs-v1/disk-desktop.img'
    good = art / 'ramdisk'
    with machine(good, bin_dir, image) as payload:
        wait_desktop(good)
        print('PASS: GOP desktop boot from RAM disk with COM1 and VirtIO absent')

        def key(*names):
            for name in names:
                monitor(good, f'sendkey {name} 40')
                time.sleep(0.13)

        x, y = 517, 387
        def open_icon(target_x, target_y):
            nonlocal x, y
            while (x, y) != (target_x, target_y):
                dx = min(127, max(-127, target_x - x))
                dy = min(127, max(-127, target_y - y))
                monitor(good, f'mouse_move {dx} {dy}')
                x += dx
                y += dy
                time.sleep(0.06)
            for state in (1, 0, 1, 0):
                monitor(good, f'mouse_button {state}')
                time.sleep(0.10)

        def open_tinypad(label):
            open_icon(34, 92)
            text(good, label, 204, 234, 'Untitled', 'ade8f4', '182532')

        open_tinypad('tinypad')
        key(*'volatile', 'f2', 'slash', 'r', 'd', 'slash', '1', 'slash',
            *'ramtest', 'dot', *'txt', 'ret')
        text(good, 'saved', 204, 499, 'Saved.', 'ade8f4', '182532')
        key('esc')
        wait_desktop(good, 'closed')
        open_tinypad('new-process')
        key('f3', *'ramtest', 'dot', *'txt', 'ret')
        text(good, 'reopened', 206, 269, 'volatile', 'e9edf2', '263b4c', rows=14)
        key('esc')
        wait_desktop(good, 'done-editing')
        open_icon(854, 160)

        def shell_text(name, label):
            expected = glyph_line(label, b'\xe9\xed\xf2', b'\x10\x17\x1f')
            wait_frame(good, name, lambda ppm: any(
                crop(ppm, 204, 234 + 16 * row, len(label) * 8, 16) == expected
                for row in range(17)))

        shell_text('root-shell', '0:/> ')
        key('c', 'd', 'spc', 'slash', 'r', 'd', 'ret')
        # Physical device names bypass the default volume prefix.
        shell_text('stat-rd', '/rd> ')
        key('l', 's', 'spc', 'minus', '1', 'ret')
        shell_text('rd-entries', '1/')
        key('r', 'm', 'spc', 'slash', 'r', 'd', 'ret')
        shell_text('rd-readonly', 'Operation failed.')
        key('c', 'd', 'spc', '1', 'ret')
        shell_text('rd-partition', '/rd/1> ')
    if payload.read_bytes() != image.read_bytes():
        raise ValueError('runtime RAM disk writes modified the source image')
    print('PASS: FAT32 save via /rd/1 and reopen via volume 0, with the firmware image unchanged')
    print('PASS: /rd is a read-only directory listing its mounted partition')

    missing = art / 'no-disk'
    with machine(missing, bin_dir, input_devices=False):
        text(missing, 'screen-error', 16, 16, 'K64-BOOT-ERROR', 'ffffff', '231a2a')
        text(missing, 'block-error', 16, 44, 'foundation: blk bring-up failed',
             'ffffff', '231a2a')
        text(missing, 'error-code', 16, 66, 'Status 0xFFFFFFFFFFFFFFFD',
             'ffffff', '231a2a')
    print('PASS: a missing boot disk is reported on GOP with COM1 absent')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    parser.add_argument('--bin-dir', required=True, type=Path)
    options = parser.parse_args()
    check(options.art_dir.resolve(), options.bin_dir.resolve())
