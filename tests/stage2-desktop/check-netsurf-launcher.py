#!/usr/bin/env python3
"""Test the NetSurf package launcher. The probe is not a browser engine."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile
import zipfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
Fat32 = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))['Fat32']
FONT = (ROOT / 'kernel/desktop/assets/classic-font.raw').read_bytes()
MISSING = 'NetSurf needs a native /NETSURF.ZIP'
FOREIGN = 'NetSurf requires a native 64-bit image'
STARTED = 'Native package launcher probe started'


def notice(frame, label):
    x = 1000 - 6*max(25, len(label))
    for i, ch in enumerate(label.encode('ascii')):
        for row in range(9):
            bits = FONT[ch*9+row]
            start = ((27+row)*1024+x+i*6)*3
            for col in range(5):
                pos = start+3*col
                if frame[pos:pos+3] != bytes([208 if bits & (1 << col) else 34])*3:
                    return False
    return True


def check(work, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = work / 'probe.bin'
    source = work / 'probe.asm'
    source.write_text(f"""use64
org 0x100400000
db 'K64APP01'
dd 24,24
dq 0
test rdi,rdi
jz .default
cmp byte [rdi],0
je .default
mov rsi,rdi
xor edx,edx
.length:
cmp byte [rsi+rdx],0
je .show
inc edx
jmp .length
.default:
lea rsi,[message]
mov edx,{len(STARTED)}
.show:
mov edi,63
xor r10d,r10d
mov eax,13
syscall
xor edi,edi
xor eax,eax
syscall
ud2
message db '{STARTED}'
""")
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", source, probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    base = {p:files[p] for p in ('/PROGRAMS/NETSURF.BIN','/PROGRAMS/UNZ.BIN')}
    disk = work / 'system.img'

    def image(extra):
        disk.write_bytes(builder['build_image'](manifest=base | extra)[0])

    def boot(name, expected, command=None):
        folder = work / name
        serial = folder / 'serial.log'
        with HW['machine'](folder, bin_dir, serial=f'file:{serial}',
                           devices=('virtio-blk-pci,drive=desktop',),
                           drives=(f'if=none,id=desktop,format=raw,file={disk}',)):
            ui = Desktop(folder)
            ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())
            if command:
                run_command(ui, command)
            else:
                ui.click(238, 160)
                ui.click(238, 160)
            ui.wait(name, lambda frame: notice(frame, expected))
        print('PASS NetSurf launcher', name)

    image({})
    boot('missing', MISSING)
    package = work / 'netsurf.zip'
    for name, content, expected in [('foreign', b'MENUET01'+bytes(256), FOREIGN),
                                     ('damaged', b'K64APP01'+bytes(256), FOREIGN),
                                     ('install', probe.read_bytes(), STARTED)]:
        with zipfile.ZipFile(package, 'w', zipfile.ZIP_DEFLATED) as archive:
            archive.writestr('NETSURF', content)
            archive.writestr('RES/DEFAULT.CSS', b'body { color: black }')
        image({'/NETSURF.ZIP':package})
        boot(name, expected)
        volume = Fat32(disk.read_bytes(), long_names=True)
        assert 'NETSURF.NEW' not in {e.name.upper() for e in volume.root()}
        if name != 'install':
            assert 'NETSURF' not in {e.name.upper() for e in volume.root()}
        else:
            assert volume.read('/NETSURF/NETSURF') == content
            assert volume.read('/NETSURF/RES/DEFAULT.CSS') == b'body { color: black }'
    boot('installed', STARTED)

    # Inspect the actual argument received by an installed native browser.
    page = work / 'page.htm'
    page.write_text('<title>Launch probe</title><p>Open in NetSurf</p>')
    web = runpy.run_path(str(HERE / 'check-webview.py'))
    run_command = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
    installer = {p: files[p] for p in ('/PROGRAMS/NSINSTALL.BIN','/PROGRAMS/RUN.BIN')}
    success = 'NetSurf installed. Run netsurf to start.'
    image(installer | {'/custom package.zip':package})
    boot('manual',success,'nsinstall /custom package.zip')
    before = Fat32(disk.read_bytes(), long_names=True).read('/NETSURF/NETSURF')
    assert before == probe.read_bytes()
    boot('existing','NetSurf directory already exists','nsinstall /custom package.zip')
    assert Fat32(disk.read_bytes(), long_names=True).read('/NETSURF/NETSURF') == before
    image(installer | {'/DOWNLOADS/NETSURF.ZIP':package})
    boot('downloads',success,'nsinstall')
    image({**{p:files[p] for p in ('/PROGRAMS/WEBVIEW.BIN','/LIB/UNICODE.K64','/PROGRAMS/RUN.BIN')},
           '/NETSURF/NETSURF':probe, '/PAGE.HTM':page})
    folder = work / 'from-webview'
    serial = folder / 'serial.log'
    with HW['machine'](folder, bin_dir, serial=f'file:{serial}',
                       devices=('virtio-blk-pci,drive=desktop',),
                       drives=(f'if=none,id=desktop,format=raw,file={disk}',)):
        ui = Desktop(folder)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        run_command(ui, 'webview /page.htm')
        ui.wait('active page', lambda f:web['tab_label'](f,0,'Launch probe'))
        ui.click(web['X']+724, web['Y']+20)
        ui.click(web['X']+590, web['Y']+312)
        ui.wait('active URL', lambda f:notice(f,'/page.htm'))
    print('PASS WebView forwards the active address to NetSurf')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-launch-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
