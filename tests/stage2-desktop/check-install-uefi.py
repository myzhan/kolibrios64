#!/usr/bin/env python3
"""Check removable-media and side-by-side UEFI installs in temporary directories."""
import argparse
import hashlib
import os
from pathlib import Path
import runpy
import shutil
import struct
import subprocess
import sys
import tempfile
import time
from unittest.mock import patch

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
TOOL = ROOT/'tools/install-uefi.py'
installer = runpy.run_path(str(TOOL))
extract, install = installer['extract'], installer['install']
BOOT = 'BOOTX64.EFI'
KERNEL = 'KERNEL64.BIN'
RAM = 'RAMDISK.IMG'


def rejects(fn, message):
    try:
        fn()
    except (ValueError, OSError) as e:
        assert message in str(e), (message, e)
    else:
        raise AssertionError(f'did not reject {message}')


def corrupt_images(work, image):
    bad = work/'bad.img'
    rejects(lambda: extract(image, '0'*64), 'SHA-256 mismatch')
    bad.write_bytes(image.read_bytes())
    with bad.open('r+b') as f:
        lba, = struct.unpack_from('<I', f.read(512), 454)
        esp = installer['FAT']['Fat32'](f.read()[(lba-1)*512:])

        def offset(name):
            entry = esp.resolve(installer['SOURCES'][name])
            return lba*512+esp.cluster_off(entry.cluster)

        efi = offset(BOOT)
        pe, = struct.unpack_from('<I', esp.read(installer['SOURCES'][BOOT]), 60)
        kernel = offset(KERNEL)
        for pos, text in ((450, 'single EFI partition'),
                          (lba*512+6*512, 'backup BPB'),
                          (lba*512+esp.fat_start, 'FAT copies'),
                          (efi+pe+4, 'x86-64 PE'),
                          (efi+pe+24+68, 'EFI application'),
                          (kernel, 'kernel entry'),
                          (kernel+16, 'stack size'),
                          (offset(RAM)+510, 'boot signature')):
            f.seek(pos)
            old = f.read(1)
            f.seek(pos)
            f.write(bytes([old[0]^1]))
            f.flush()
            rejects(lambda: extract(bad), text)
            f.seek(pos)
            f.write(old)
    bad.unlink()
    print('PASS digest, MBR, FAT mirrors, EFI architecture and subsystem, kernel and RAM disk checks')


def conflict_and_rollback(work, files):
    failed = work/'failed'
    failed.mkdir()
    for mode in ('disk', 'usb'):
        def interrupt(fd, payload):
            os.write(fd, payload[:1024])
            if payload is files[BOOT]:
                raise KeyboardInterrupt

        with patch.dict(install.__globals__, write_verified=interrupt):
            try:
                install(files, failed, mode)
            except KeyboardInterrupt:
                pass
            else:
                raise AssertionError('interruption was not reached')
        assert not list(failed.iterdir()), 'partial installation survived interrupt'

    efi = failed/'efi'
    efi.mkdir()
    keep = efi/'kernel64.bin'
    keep.write_bytes(b'Another operating system')
    rejects(lambda: install(files, failed, 'usb'), 'refusing to overwrite')
    assert list(efi.iterdir()) == [keep]
    assert keep.read_bytes() == b'Another operating system'
    outside = work/'outside'
    outside.mkdir()
    (efi/'boot').symlink_to(outside, target_is_directory=True)
    rejects(lambda: install(files, failed, 'usb'), 'boot')
    assert not list(outside.iterdir())
    (efi/'boot').unlink()
    keep.unlink()

    # Another writer wins after the preflight check. O_EXCL must protect
    # that file, and rollback must leave both it and its parent intact.
    def collision(fd, payload):
        if payload is files[KERNEL]:
            (efi/RAM).write_bytes(b'other data')

    with patch.dict(install.__globals__, write_verified=collision):
        rejects(lambda: install(files, failed, 'usb'), RAM)
    assert list(efi.iterdir()) == [efi/RAM]
    assert (efi/RAM).read_bytes() == b'other data'
    print('PASS case-insensitive collisions, symlink rejection, interrupted writes and rollback')


# A firmware boot entry points directly at the private loader. Simulate
# that selection via UEFI LoadImage/StartImage without touching host NVRAM.
CHAINLOADER = r"""
format pe64 efi
entry main
section '.text' code executable readable
include 'kernel/fasm2_compat.inc'
include 'kernel/boot/uefi64.inc'

proc main uses rbx rsi rdi r12
        mov r12,rcx
        mov rbx,[rdx+EFI_SYSTEM_TABLE.BootServices]
        fstcall qword [rbx+EFI_BOOT_SERVICES.HandleProtocol],r12,loaded_guid,loaded
        test rax,rax
        jnz .done
        mov rax,[loaded]
        mov rax,[rax+EFI_LOADED_IMAGE_PROTOCOL.DeviceHandle]
        fstcall qword [rbx+EFI_BOOT_SERVICES.HandleProtocol],rax,path_guid,device
        test rax,rax
        jnz .done
        mov rsi,[device]
        lea rdi,[fullpath]
.next:
        cmp byte [rsi],0x7f
        je .append
        movzx ecx,word [rsi+2]
        cmp ecx,4
        jb .error
        lea rdx,[rdi+rcx]
        lea rax,[fullpath+4096]
        cmp rdx,rax
        ja .error
        rep movsb
        jmp .next
.append:
        lea rsi,[node]
        mov ecx,node_end-node
        rep movsb
        fstcall qword [rbx+EFI_BOOT_SERVICES.ImageLoad],0,r12,fullpath,0,0,child
        test rax,rax
        jnz .done
        ; Check what the selected loader will actually see. OVMF removes
        ; the volume device prefix, leaving FILEPATH plus End Entire.
        fstcall qword [rbx+EFI_BOOT_SERVICES.HandleProtocol],[child],loaded_guid,loaded
        test rax,rax
        jnz .done
        mov rax,[loaded]
        mov rsi,[rax+EFI_LOADED_IMAGE_PROTOCOL.FilePath]
        test rsi,rsi
        jz .error
        lea rdi,[node]
        mov ecx,node_end-node
        repe cmpsb
        jne .error
        fstcall qword [rbx+EFI_BOOT_SERVICES.ImageStart],[child],0,0
.done:
        ret
.error:
        mov rax,EFI_LOAD_ERROR
        ret
endp

section '.data' data readable writeable
loaded_guid db EFI_LOADED_IMAGE_PROTOCOL_GUID
path_guid dd 0x09576e91
          dw 0x6d3f,0x11d2
          db 0x8e,0x39,0,0xa0,0xc9,0x69,0x72,0x3b
node db 4,4
     dw end_device-node
     du '\EFI\KolibriOS64\BOOTX64.EFI',0
end_device db 0x7f,0xff,4,0
node_end:
align 8
loaded dq 0
device dq 0
child dq 0
fullpath rb 4096+node_end-node
section '.reloc' fixups data discardable
"""


def chainloader(work):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    asm = os.environ.get('FASMG', str(fork/'build/fasm2-bootstrap/fasmg-macos-x64'))
    src = work/'select.asm'
    out = work/'select.efi'
    src.write_text(CHAINLOADER.replace("include 'kernel/", f"include '{ROOT}/kernel/"))
    subprocess.run([asm, "-iInclude 'fasm2.inc'", src, out], check=True, cwd=ROOT,
                   env=dict(os.environ, INCLUDE=str(fork/'include')))
    path = ('\\EFI\\KolibriOS64\\BOOTX64.EFI' + chr(0)).encode('utf-16le')
    node = struct.pack('<BBH', 4, 4, len(path)+4) + path + bytes((0x7f, 0xff, 4, 0))
    assert node in out.read_bytes(), 'incorrect assembled FILEPATH device-path node'
    return out


def usb_firmware(work):
    # The repository OVMF boots ATA but lacks a USB mass-storage driver.
    # Use fresh variables for the USB VM. Never load the host's NVRAM.
    if os.environ.get('K64_USB_OVMF'):
        return Path(os.environ['K64_USB_OVMF']).resolve(strict=True)
    qemu = Path(shutil.which('qemu-system-x86_64')).resolve()
    share = qemu.parents[1]/'share/qemu'
    for code, variables in [
        (share/'edk2-x86_64-code.fd', share/'edk2-i386-vars.fd'),
        (Path('/usr/share/OVMF/OVMF_CODE_4M.fd'), Path('/usr/share/OVMF/OVMF_VARS_4M.fd')),
        (Path('/usr/share/OVMF/OVMF_CODE.fd'), Path('/usr/share/OVMF/OVMF_VARS.fd')),
    ]:
        if code.is_file() and variables.is_file():
            firmware = work/'usb-ovmf.fd'
            firmware.write_bytes(variables.read_bytes()+code.read_bytes())
            return firmware
    raise RuntimeError('Set K64_USB_OVMF to a combined x86-64 firmware image with USB boot support')


def boot(work, target, mode, missing_ram=False):
    # Use only the installer output. No build-directory kernel or RAM disk
    # is exposed to the VM, and the firmware boot manager is isolated.
    image = work/'boot.img'
    manifest = {'/'+str(f.relative_to(target)):f for f in target.rglob('*') if f.is_file()}
    if mode == 'disk':
        manifest['/EFI/BOOT/'+BOOT] = chainloader(work)
        if missing_ram:
            # A different install's fallback payload must never be substituted.
            manifest['/EFI/'+RAM] = manifest.pop('/EFI/KolibriOS64/'+RAM)
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    builder['write_efi_disk'](image, manifest)
    serial = work/'serial.log'
    drive = f'file={image},format=raw,snapshot=on'
    argv = ['qemu-system-x86_64', '-accel', 'tcg', '-m', '256', '-cpu', 'qemu64,+popcnt',
            '-machine', 'pc,i8042=off', '-device', 'qemu-xhci,id=hc',
            '-bios', str(usb_firmware(work) if mode=='usb' else ROOT/'OVMF.fd'), '-serial', f'file:{serial}', '-no-reboot', '-nic', 'none',
            # Desktop.logical_capture verifies every 2x2 block of a 2048x1536 scanout.
            '-vga', 'none', '-device', 'VGA,xres=2048,yres=1536',
            '-monitor', f'unix:{work/"monitor.sock"},server=on,wait=off', '-display', 'none']
    if mode == 'usb':
        argv.extend(['-drive', drive+',if=none,id=media',
                     '-device', 'usb-storage,bus=hc.0,drive=media,bootindex=1'])
    else:
        argv.extend(['-drive', drive])
    helpers = runpy.run_path(str(HERE/'check-hardware-boot.py'))
    for device in helpers['launcher']['usb_input_devices']('hc'):
        argv.extend(['-device', device])
    session = runpy.run_path(str(HERE/'demo-session.py'))
    with (work/'qemu.log').open('w') as log:
        vm = subprocess.Popen(argv, stdout=log, stderr=subprocess.STDOUT, cwd=work)
        try:
            deadline = time.monotonic()+60
            while time.monotonic()<deadline:
                trace = serial.read_bytes() if serial.exists() else b''
                if b'K64-FOUNDATION-OK' in trace:
                    break
                if vm.poll() is not None or any(x in trace for x in (b'ERROR:', b'K64-FAIL', b'Interactive Shell')):
                    break
                time.sleep(.2)
            if missing_ram:
                assert b"ERROR: can't open" in trace and b'K64-BOOT-OK' not in trace, trace[-500:]
                print('PASS disk install rejects missing private RAM disk despite fallback')
                return
            if b'K64-FOUNDATION-OK' not in trace:
                raise AssertionError((mode, trace[-1500:], (work/'qemu.log').read_text()[-500:]))
            # Launch CHIP-8 from the desktop to prove the loaded volume
            # includes working native apps, beyond the serial boot marker.
            ui = session['Desktop'](work)
            helpers['wait_desktop'](work)
            for x, y in ((32, 754), (100, 570), (300, 727)):
                ui.click(x, y)
            # The top edge of the taskbar has the same colour with or without a task.
            title = session['runtime']['caption_line']('CHIP-8')

            def splash(rgb):
                def row(x, y, width):
                    start = (y*1024+x)*3
                    return rgb[start:start+width*3]
                return (b''.join(row(200, y, 48) for y in range(204, 220)) == title and
                        any(bytes.fromhex('ade8f4') in row(192, y, 640) for y in range(224, 544)))

            ui.wait('CHIP-8 splash', splash)
        finally:
            helpers['stop_qemu'](vm)
    print(f'PASS OVMF {mode} boot and application launch from the installed files')


def check(work, image, qemu, ramdisk=None):
    limit = 148 * 1024 * 1024
    check_size = installer['check_ramdisk_size']
    check_size(64 * 1024 * 1024 + 512)
    check_size(limit)
    for size in (0, limit - 1, limit + 512):
        rejects(lambda: check_size(size), 'invalid RAM disk size')
    if ramdisk:
        files = {name: (image.parent/name).read_bytes() for name in (BOOT, KERNEL)}
        files[RAM] = ramdisk.read_bytes()
        installer['check_payloads'](files)
    else:
        image = image.resolve()
        digest = hashlib.sha256(image.read_bytes()).hexdigest()
        files = extract(image, digest)
        corrupt_images(work, image)
    conflict_and_rollback(work, files)
    for mode in ('usb', 'disk'):
        with tempfile.TemporaryDirectory(dir=work) as tmp:
            folder = Path(tmp)
            target = folder/'mnt'
            target.mkdir()
            if mode == 'disk':
                fallback = target/'EFI/BOOT'/BOOT
                fallback.parent.mkdir(parents=True)
                fallback.write_bytes(b'Existing fallback loader')
            if ramdisk:
                install(files, target, mode)
            else:
                subprocess.run([sys.executable, '-B', TOOL, '--mode', mode, '--image', image,
                                '--target', target, '--sha256', digest], check=True)
            if mode == 'disk':
                assert fallback.read_bytes() == b'Existing fallback loader'
                base = target/'EFI/KolibriOS64'
                loader = base/BOOT
            else:
                base = target/'EFI'
                loader = base/'BOOT'/BOOT
            rejects(lambda: install(files, target, mode), 'refusing to overwrite')
            for path in (base/KERNEL, base/RAM, loader):
                assert path.read_bytes() == files[path.name], path
            print(f'PASS {mode} layout, verified bytes, no replacement on second install')
            if qemu:
                boot(folder, target, mode)
                if mode == 'disk':
                    negative = folder/'missing'
                    negative.mkdir()
                    boot(negative, target, mode, missing_ram=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--qemu', action='store_true', help='boot both layouts in OVMF')
    parser.add_argument('--ramdisk', type=Path, help='use development files instead of a packaged disk')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-esp.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir/'KolibriOS64.img', args.qemu, args.ramdisk)
