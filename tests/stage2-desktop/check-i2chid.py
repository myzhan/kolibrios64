#!/usr/bin/env python3
"""Exercise the DesignWare state machine and its desktop HID integration."""
import argparse
import os
from pathlib import Path
import runpy
import shutil
import subprocess
import tempfile
import time
from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
DRIVER = ROOT/'kernel/drivers/i2chid'
HW = runpy.run_path(str(HERE/'check-hardware-boot.py'))


def check(work, binary, host_only, touchpad):
    work.mkdir(parents=True, exist_ok=True)
    model = work/'i2chid-model.c'
    shutil.copyfile(HERE/model.name, model)
    subprocess.run([os.environ.get('CC', 'cc'), '-std=c11', '-Wall', '-Wextra', '-Werror',
                    '-DDW_HOST', '-I', DRIVER, '-I', DRIVER.parent/'usb', model,
                    '-o', work/'model'], check=True)
    subprocess.run([work/'model'], check=True)
    if host_only:
        return
    tools = runpy.run_path(str(ROOT/'tools/native_fasm.py'))
    asm = tools['compile_c'](model, os.environ.get('CLANG', 'clang'), extra_flags=(
        '-I', str(DRIVER), '-mno-sse', '-mno-sse2', '-mno-mmx', '-msoft-float'))
    generated = tools['fasm_source'](asm, 'dw_i2c', '0', read_only_tables=True)
    generated = generated.removesuffix('\nvirtual at 0\n\nend virtual\n')
    # Present an unrelated function, a disabled controller and a live
    # 64-bit BAR above 4 GiB. Exercise the real scan and input path.
    driver = 'drivers/i2chid/i2chid.inc'
    scan = (ROOT/'kernel'/driver).read_text().split('i2chid_init:',1)[1].split('; Serialized',1)[0]
    model_scan = scan.replace('call    pci_', 'call    mock_pci_').replace(
        'call    vmm_map_mmio', 'call    mock_map') + '''
mock_pci_next_function:
        xor     eax,eax
        cmp     ecx,3
        jae     .done
        mov     edx,ecx
        lea     r8d,[rcx+1]
        shl     r8d,8
        or      r8d,0x80000000
        mov     eax,0x12348086
.done:
        ret
mock_pci_cfg_read:
        xor     eax,eax
        cmp     ecx,0x80000208
        jb      .done
        mov     eax,0x0c800001
        cmp     cl,8
        je      .done
        xor     eax,eax
        cmp     ecx,0x80000304
        jb      .done
        mov     eax,2
        cmp     cl,4
        je      .done
        mov     eax,0x10004
        cmp     cl,16
        je      .done
        mov     eax,1
.done:
        ret
mock_map:
        mov     eax,1
        mov     r8,0x100010000
        cmp     rdx,r8
        jne     .done
        mov     r8,I2C_MMIO
        cmp     rcx,r8
        jne     .done
        xor     eax,eax
.done:
        ret
'''
    registers = 'i2c_model: db 256 dup 0\n        dd %d\n        db 252 dup 0\ni2c_context:' % (2 if touchpad else 0)
    fixture = HW['fixture_kernel'](work, binary, [
        (driver, "include 'designware-core.inc'", generated),
        (driver, scan, model_scan),
        (driver, '        mov     rsi,I2C_MMIO', '        lea     rsi,[i2c_model]'),
        ('drivers/i2chid/state.inc', 'i2c_context:', registers),
    ])
    case = work/'vm'
    serial = case/'serial.log'
    disk = ROOT/'build/fs-v1/disk-desktop.img'
    devices = ()
    if touchpad:
        # Attach only a keyboard for Run. All movement and clicks come from
        # the I2C controller. The shorter movement requires the INI override.
        devices = ('qemu-xhci,id=x', 'usb-kbd,bus=x.0,port=1')
        builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
        files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
        ini = work/'system.ini'
        ini.write_text('[touchpad]\nspeed=200\nscroll_step=0\n')
        images = {f'/PROGRAMS/{app}.BIN': files[f'/PROGRAMS/{app}.BIN']
                  for app in ('TINYPAD','RUN','DBGBOARD','TPRELOAD')}
        images['/SETTINGS/SYSTEM.INI'] = ini
        disk = work/'touch.img'
        disk.write_bytes(builder['build_image'](manifest=images)[0])
    with HW['machine'](case, fixture, disk, machine='pc,i8042=off', devices=devices,
                       serial=f'file:{serial}'):
        HW['wait_frame'](case, 'desktop', lambda _: serial.is_file() and
                         b'K64-FOUNDATION-OK' in serial.read_bytes())
        messages = serial.read_text().splitlines()
        if 'K64-INPUT-OK' not in messages or ('K64-USB-HID-OK' in messages) != touchpad:
            raise ValueError(f'unexpected input initialization for I2C HID in {serial}')
        HW['text'](case, 'tinypad', 204, 234, 'Untitled', 'ade8f4', '182532')
        if touchpad:
            ui = runpy.run_path(str(HERE/'demo-session.py'))['Desktop'](case)
            ui.key('alt-f4')
            time.sleep(.4)
            for command in ('tpreload', 'dbgboard'):
                ui.key('meta_l-r')
                prompt = HW['glyph_line']('Open a program',bytes.fromhex('ade8f4'),bytes.fromhex('182532'))
                HW['wait_frame'](case,'run-'+command,lambda f: any(
                    HW['crop'](f,x,y,14*8,16)==prompt for x,y in ((214,252),(342,372))))
                for key in command:
                    ui.key(key)
                ui.key('ret')
                time.sleep(.4)
            label = 'tpreload: touchpad settings reloaded'
            expected = HW['glyph_line'](label,bytes.fromhex('e9edf2'),bytes.fromhex('182532'))
            HW['wait_frame'](case, 'board', lambda frame: any(
                HW['crop'](frame,192,y,len(label)*8,16)==expected for y in range(120,632,16)))
            print('PASS precision touchpad double tap, SYSTEM.INI scale and TPRELOAD')
        else:
            print('PASS I2C HID double click opens TinyPad with no USB device attached')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--art-dir', type=Path)
    parser.add_argument('--touchpad', action='store_true')
    parser.add_argument('--host-only', action='store_true')
    args = parser.parse_args()
    if args.art_dir:
        check(args.art_dir.resolve(), args.bin_dir.resolve(), args.host_only, args.touchpad)
    else:
        with tempfile.TemporaryDirectory(prefix='k64-i2c-') as tmp:
            check(Path(tmp), args.bin_dir.resolve(), args.host_only, args.touchpad)
