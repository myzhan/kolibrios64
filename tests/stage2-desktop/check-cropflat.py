"""Exercise CropFlat on firmware and VirtIO outputs, including USB absolute input."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import json
from pathlib import Path
import runpy
import socket
import tempfile
import time

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
RUNTIME = HW['runtime']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
select_mouse = runpy.run_path(str(HERE / 'check-xhci.py'))['select_mouse']
disk = HW['REPO'] / 'build/fs-v1/disk-desktop.img'


def frame(ppm):
    return RUNTIME['parse_ppm'](ppm, qemu_row_padding=True)


def has_bounds(ppm, size, rect):
    width, height, rgb = frame(ppm)
    if (width, height) != size:
        return False
    x, y, w, h = rect
    # Check every excluded pixel and an interior row at both horizontal edges.
    stride = width * 3
    if rgb[:y*stride].strip(b'\0') or rgb[(y+h)*stride:].strip(b'\0'):
        return False
    for row in range(y, y+h):
        start = row * stride
        if rgb[start:start+x*3].strip(b'\0') or rgb[start+(x+w)*3:start+stride].strip(b'\0'):
            return False
    for row in (y, y+h//3, y+h-1):
        start = row * stride + x*3
        if not any(rgb[start:start+24]) or not any(rgb[start+w*3-24:start+w*3]):
            return False
    return True


def tablet_click(guest, x, y, clicks=1):
    select_mouse(guest, 'Tablet')
    with socket.socket(socket.AF_UNIX) as sock:
        sock.settimeout(10)
        sock.connect(str(guest / 'qmp.sock'))
        with sock.makefile('rwb') as stream:
            assert 'QMP' in json.loads(stream.readline())

            def command(name, **args):
                stream.write(json.dumps(dict(execute=name, arguments=args)).encode() + b'\n')
                stream.flush()
                for line in stream:
                    reply = json.loads(line)
                    if 'error' in reply:
                        raise ValueError(reply)
                    if 'return' in reply:
                        return
                raise ValueError('QMP closed')

            command('qmp_capabilities')
            command('input-send-event', events=[
                dict(type='abs', data=dict(axis='x', value=x*32767//2047)),
                dict(type='abs', data=dict(axis='y', value=y*32767//1535))])
            for down in (True, False) * clicks:
                time.sleep(.12)
                command('input-send-event', events=[dict(type='btn', data=dict(button='left', down=down))])


def open_editor(guest):
    # 1280x768 bounds have a 128-pixel left margin on a 2048x1536 surface.
    tablet_click(guest, 128 + 34, 92, clicks=2)
    title = HW['glyph_line']('Untitled', bytes.fromhex('ade8f4'), bytes.fromhex('182532'))

    def editor(ppm):
        width, _, rgb = frame(ppm)
        return b''.join(rgb[i:i+192] for y in range(234,250)
                        for i in [(y*width+128+204)*3]) == title

    HW['wait_frame'](guest, 'editor', editor)


def check(guest, bin_dir, virtio):
    serial = guest / 'serial.log'
    vnc = guest / 'vnc.sock'
    devices = ('qemu-xhci,id=xhci', 'usb-tablet,bus=xhci.0,port=1')
    if virtio:
        devices += ('virtio-vga,xres=2048,yres=1536',)
    with HW['machine'](guest, bin_dir, disk, serial=f'file:{serial}', devices=devices,
                       vga='none' if virtio else 'std', qmp=True, vnc_socket=vnc if virtio else None):
        wait = HW['wait_frame']
        wait(guest, 'boot', lambda _: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
        ui = Desktop(guest)
        size = (2048, 1536)

        def expect(label, rect, surface=size):
            wait(guest, label, lambda ppm: has_bounds(ppm, surface, rect))

        def run(command):
            ui.key('meta_l-r')
            time.sleep(.4)
            for ch in command:
                ui.key('spc' if ch == ' ' else ch)
            ui.key('ret')
            time.sleep(.45)

        expect('initial', (0, 0, *size))
        run('cropflat xs800 ys480')
        expect('both', (80, 0, 640, 480))
        run('cropflat xs1280')
        expect('width', (320, 0, 640, 480))
        run('cropflat ys768')
        rect = (128, 0, 1024, 768)
        expect('height', rect)
        run('cropflat xs640 ys2000')
        expect('reject', rect)
        open_editor(guest)
        ui.key('esc')
        if virtio:
            with RUNTIME['rfb_display'](vnc) as resize:
                resize(800, 600)
                expect('smaller-host', (0, 0, 800, 600), (800, 600))
                resize(*size)
                expect('larger-host', rect)
        else:
            ui.key('ctrl-alt-f9')
            expect('fill', (0, 0, 1280, 768))
            ui.key('ctrl-alt-f9')
            expect('safe', (64, 38, 1152, 692))
            ui.key('ctrl-alt-f9')
            expect('fit', rect)
        run('vmode')
        title = HW['glyph_line']('Area: 1280 x 768', bytes.fromhex('326684'), bytes.fromhex('f0f0f0'))

        def shows_area(ppm):
            width, _, rgb = frame(ppm)
            return b''.join(rgb[i:i+len(title)//16] for y in range(342, 358)
                            for i in [(y*width+128+516)*3]) == title

        wait(guest, 'area', shows_area)
        ui.key('f4')
        expect('f4-cleared', (0, 0, *size))
        ui.key('esc')
        run('cropflat xs1280 ys768')
        expect('bounded-again', rect)
        run('cropflat auto')
        expect('restored', (0, 0, *size))

        # Preserve every logical row and column, including the last, when
        # projecting an 800x480 desktop onto a letterboxed 2048x1536 output.
        run('cropflat logical xs800 ys480')
        wide = (0, 154, 2048, 1228)
        expect('logical-wide', wide)
        left, top, w, h = wide

        def pixel(x, y):
            return left + (x*w + 799)//800, top + (y*h + 479)//480

        # The Start button moves up with the taskbar. A successful click
        # displays the first menu label 440 logical pixels above the bottom.
        tablet_click(guest, *pixel(14, 466))
        welcome = HW['glyph_line']('Welcome', bytes.fromhex('101010'), bytes.fromhex('ddd7cf'))

        def logical_line(ppm, x0, y0, expected):
            width, height, rgb = frame(ppm)
            if (width, height) != size:
                return False
            actual = bytearray()
            for y in range(y0, y0 + 16):
                for x in range(x0, x0 + len(expected)//(16*3)):
                    px, py = pixel(x, y)
                    i = (py*width + px)*3
                    actual.extend(rgb[i:i+3])
            return actual == expected

        def menu(ppm):
            return logical_line(ppm, 30, 40, welcome)

        wait(guest, 'logical-start', menu)
        ui.key('esc')
        wait(guest, 'logical-dismiss', lambda ppm: not menu(ppm))
        # DispTest requests FULLSCREEN_ACQUIRE_NATIVE. Its 272x50 panel
        # is centered in the current 800x480 desktop, with an 8x3 inset.
        run('disptest')
        placement = HW['glyph_line']('Image Size and Placement', b'\xff'*3, b'\0'*3)
        wait(guest, 'logical-fullscreen', lambda ppm:
             logical_line(ppm, (800-272)//2 + 8, (480-50)//2 + 3, placement))
        ui.key('esc')
        expect('logical-after-fullscreen', wide)
        # On either invalid axis the other (valid) change must also be rejected.
        run('cropflat logical xs799 ys600')
        expect('logical-small', wide)
        run('cropflat logical xs900 ys3073')
        expect('logical-large', wide)
        run('cropflat logical xs801')
        expect('logical-width', (0, 154, 2048, 2048*480//801))
        run('cropflat logical ys640')
        expect('logical-height', (63, 0, 1536*801//640, 1536))
        run('cropflat logical auto')
        expect('logical-restored', (0, 0, *size))
    print(f'PASS: {guest.name} CropFlat physical and logical sizes, tablet, taskbar and restore')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-cropflat-', dir='/tmp') as tmp, ThreadPoolExecutor(2) as pool:
        cases = [pool.submit(check, Path(tmp)/name, args.bin_dir.resolve(), name == 'virtio')
                 for name in ('virtio', 'gop')]
        for case in cases:
            case.result()
