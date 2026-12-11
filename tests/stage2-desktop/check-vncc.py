#!/usr/bin/env python3
"""Drive the native VNC Viewer against a local RFB peer."""
import argparse
from pathlib import Path
import random
import runpy
import socket
import struct
import threading
import time
import zlib

helpers = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
runtime = helpers['runtime']
X, Y = 192, 168


def recv(conn, length):
    data = bytearray()
    while len(data) < length:
        part = conn.recv(length - len(data))
        if not part:
            raise EOFError(f'wanted {length} bytes, received {len(data)}')
        data.extend(part)
    return bytes(data)


def split_send(conn, data):
    for i in range(0, len(data), 1531):
        conn.sendall(data[i:i + 1531])
        time.sleep(.005)


def rect(x, y, w, h, encoding):
    return struct.pack('!HHHHi', x, y, w, h, encoding)


def update(*rectangles):
    return struct.pack('!BBH', 0, 0, len(rectangles)) + b''.join(rectangles)


def pixel(rgb):
    return rgb.to_bytes(4, 'little')


def next_request(conn):
    while True:
        opcode = recv(conn, 1)[0]
        body = recv(conn, {3: 9, 4: 7, 5: 5}[opcode])
        if opcode == 3:
            return body


def zrle(compressor, x, y, w, h, tiles):
    data = compressor.compress(tiles) + compressor.flush(zlib.Z_SYNC_FLUSH)
    return rect(x, y, w, h, 16) + struct.pack('!I', len(data)) + data


def zrle_tiles():
    return random.Random(6143).randbytes(64 * 48 * 3)


def cursor_rectangle():
    width, height = 80, 70
    hotspot_x, hotspot_y = 77, 65
    mask_stride = (width + 7) // 8
    mask = bytearray(mask_stride * height)
    for x in (74, 76, 78):
        mask[63 * mask_stride + x // 8] |= 128 >> (x % 8)
    colors = pixel(0xFFA14C) * (width * height)
    return rect(hotspot_x, hotspot_y, width, height, -239) + colors + mask


def rfb_session(conn, version, cursor_verified, cursor_hidden, zrle_verified, send_invalid):
    authenticated = version == 8
    revision = f'RFB 003.{version:03}\n'.encode('ascii')
    conn.sendall(revision[:5])
    time.sleep(.05)
    conn.sendall(revision[5:])
    assert recv(conn, 12) == revision
    if authenticated:
        conn.sendall(b'\x02\x01\x02')
        assert recv(conn, 1) == b'\x02'
        conn.sendall(bytes(range(16)))
        assert recv(conn, 16).hex() == '51a89fa0013d72c655019513af52c20c'
        conn.sendall(bytes(4))
    elif version == 7:
        conn.sendall(b'\x01\x01')
        assert recv(conn, 1) == b'\x01'
    else:
        conn.sendall(struct.pack('!I', 1))
    assert recv(conn, 1) == b'\x01'
    name = b'Local RFB'
    server_format = bytes.fromhex('2018000100ff00ff00ff100800000000')
    split_send(conn, struct.pack('!HH', 64, 48) + server_format + struct.pack('!I', len(name)) + name)
    assert recv(conn, 20) == b'\0' * 4 + server_format
    assert recv(conn, 32) == struct.pack('!BBHiiiiiii', 2, 0, 7, 1, 16, 15, 2, 0, -223, -239)
    assert recv(conn, 10) == struct.pack('!BBHHHH', 3, 0, 0, 0, 64, 48)
    raw = rect(0, 0, 64, 48, 0) + pixel(0x241726) * (64 * 48)
    rre = (rect(0, 0, 20, 20, 2) + struct.pack('!I', 1) + pixel(0x550000)
           + pixel(0x24A571) + struct.pack('!HHHH', 1, 1, 10, 10))
    copy = rect(30, 20, 20, 20, 1) + struct.pack('!HH', 0, 0)
    trle = (rect(20, 0, 44, 20, 15)
            + bytes([2]) + pixel(0x113355)[:3] + pixel(0x886644)[:3] + bytes([128, 0]) * 16
            + bytes([127]) + bytes([255, 255]) * 16
            + bytes([129, 128, 191])
            + bytes([128]) + pixel(0x123456)[:3] + bytes([63])
            + bytes([1]) + pixel(0x654321)[:3]
            + bytes([0]) + pixel(0x334455)[:3] * 48)
    rectangles = (raw, rre, copy, trle)
    if authenticated:
        rectangles += (cursor_rectangle(),)
    split_send(conn, update(*rectangles))
    expected = {bytes([mask]) + struct.pack('!HH', 3, 4) for mask in (0, 1, 4, 8, 16)}
    expected.update(bytes([down, 0, 0]) + struct.pack('!I', ord('a')) for down in (0, 1))
    if authenticated:
        wheel_masks = []
        while expected:
            opcode = recv(conn, 1)[0]
            data = recv(conn, {3: 9, 4: 7, 5: 5}[opcode])
            if opcode == 5 and data[0] & 24:
                wheel_masks.append(data[0])
            if opcode in (4, 5):
                expected.discard(data)
        assert wheel_masks == [16, 8], wheel_masks
        if not cursor_verified.wait(15):
            raise TimeoutError('cursor image was not verified')
        conn.sendall(update(rect(0, 0, 0, 0, -239)))
        assert next_request(conn) == struct.pack('!BHHHH', 1, 0, 0, 64, 48)
        if not cursor_hidden.wait(15):
            raise TimeoutError('empty cursor shape was not verified')
        compressor = zlib.compressobj()
        tile = b'\x00' + zrle_tiles()
        first = zrle(compressor, 0, 0, 64, 48, tile)
        second = zrle(compressor, 0, 0, 64, 48, tile)
        last = zrle(compressor, 0, 0, 1, 1, b'\x01' + pixel(0xCC00FF)[:3])
        assert len(first) > 8192 and len(second) < 256
        # TCP delivers the first rectangle across its receive window. The next
        # rectangle references the decompression history from the first one.
        split_send(conn, update(first, second, last))
        assert next_request(conn) == struct.pack('!BHHHH', 1, 0, 0, 64, 48)
        if not zrle_verified.wait(15):
            raise TimeoutError('persistent ZRLE tiles were not shown')
        conn.sendall(update(rect(0, 0, 80, 40, -223)))
        assert next_request(conn) == struct.pack('!BHHHH', 0, 0, 0, 80, 40)
        split_send(conn, update(rect(0, 0, 80, 40, 0) + pixel(0x3040CB) * 3200))
        assert next_request(conn) == struct.pack('!BHHHH', 1, 0, 0, 80, 40)
    if not send_invalid.wait(15):
        raise TimeoutError('frame was not verified by the desktop checker')
    if version == 7:
        conn.sendall(update(rect(0, 0, 16, 16, 15) + bytes([129, 0])))
    elif version == 3:
        # Decode one valid tile, followed by extra bytes in the same zlib chunk.
        compressor = zlib.compressobj()
        conn.sendall(update(zrle(compressor, 0, 0, 1, 1, b'\x01\x00\x00\x00\xff')))
    else:
        conn.sendall(update(rect(63, 47, 81, 2, 0)))
    while conn.recv(1024):
        pass


def check(art):
    desk = helpers['Desktop'](art)
    serial = art / 'serial.log'
    desk.wait('desktop boot', lambda _: serial.exists() and b'K64-FOUNDATION-OK' in serial.read_bytes())
    for x, y in ((32, 754), (100, 544), (300, 648), (500, 622)):
        desk.click(x, y)

    def text(x, y, label):
        pixels = runtime['glyph_line'](label, bytes.fromhex('e9edf2'), bytes.fromhex('182532'))
        n = len(label) * 24

        def visible(frame):
            start = 3 * ((Y + y) * 1024 + X + x)
            return all(frame[start + i * 3072:start + i * 3072 + n] == pixels[i * n:(i + 1) * n]
                       for i in range(16))

        return visible

    def type_text(value):
        for ch in value:
            desk.key({':': 'shift-semicolon', '.': 'dot'}.get(ch, ch))

    endpoint = ''
    for version in (8, 7, 3):
        desk.wait('VNC connection prompt', text(8, 110, 'Enter to connect, Esc to close'))
        results = []
        frame_verified = threading.Event()
        zrle_verified = threading.Event()
        cursor_verified = threading.Event()
        cursor_hidden = threading.Event()
        with socket.socket() as server:
            server.bind(('127.0.0.1', 0))
            server.listen()
            server.settimeout(20)

            def peer():
                try:
                    with server.accept()[0] as conn:
                        conn.settimeout(15)
                        rfb_session(conn, version, cursor_verified, cursor_hidden, zrle_verified, frame_verified)
                    results.append(None)
                except (AssertionError, EOFError, OSError, KeyError) as exc:
                    results.append(exc)

            worker = threading.Thread(target=peer, daemon=True)
            worker.start()
            for _ in endpoint:
                desk.key('backspace')
            endpoint = '10.0.2.2:' + str(server.getsockname()[1])
            type_text(endpoint)
            desk.key('ret')
            if version == 8:
                desk.wait('password prompt', text(8, 54, 'VNC password'))
                type_text('test')
                desk.wait('masked password', text(8, 80, '****'))
                desk.key('ret')
            viewport = (X + 288, Y + 186)
            sample = {(2, 2): 0x24A571, (32, 22): 0x24A571, (63, 47): 0x241726,
                      (20, 0): 0x886644, (21, 0): 0x113355, (36, 0): 0x886644, (54, 0): 0x113355,
                      (20, 16): 0x123456, (36, 16): 0x654321, (53, 16): 0x334455}
            probes = [(viewport[0] + x, viewport[1] + y) for x, y in sample]
            colors = tuple(tuple(v.to_bytes(3, 'big')) for v in sample.values())
            desk.wait('Raw, RRE, CopyRect and TRLE', lambda f: helpers['pixels'](f, probes) == colors)
            if version == 8:
                desk.click(viewport[0] + 3, viewport[1] + 4)
                for motion in ('mouse_button 2', 'mouse_button 0', 'mouse_move 0 0 -1', 'mouse_move 0 0 1'):
                    runtime['monitor'](art, motion)
                    time.sleep(.2)
                desk.key('a')
                cursor_points = [(viewport[0] + x, viewport[1] + y) for x, y in ((0, 2), (1, 2), (3, 4))]
                desk.wait('cursor hotspot and transparent mask', lambda f: helpers['pixels'](f, cursor_points)
                          == ((255, 161, 76), (36, 165, 113), (36, 165, 113)))
                cursor_verified.set()
                desk.wait('empty cursor hides pointer and restores pixels', lambda f: helpers['pixels'](f, cursor_points)
                          == ((85, 0, 0), (36, 165, 113), (36, 165, 113)))
                cursor_hidden.set()
                desk.move(720, 480)
                desk.wait('normal pointer outside remote framebuffer', lambda f: helpers['pixels'](f, [(720, 480)])
                          == ((0, 0, 0),))
                tile = zrle_tiles()
                coords = [(0, 0), (11, 24), (63, 47)]
                samples = ((204, 0, 255),) + tuple(
                    tuple(tile[3 * (y * 64 + x):3 * (y * 64 + x) + 3][::-1])
                    for x, y in coords[1:])
                points = [(viewport[0] + x, viewport[1] + y) for x, y in coords]
                desk.wait('persistent ZRLE tiles', lambda f: helpers['pixels'](f, points) == samples)
                zrle_verified.set()
                desk.wait('resized server framebuffer', lambda f: helpers['pixels'](f, [(500, 380)])
                          == ((48, 64, 203),))
            frame_verified.set()
            desk.wait('invalid update rejected', text(8, 54, 'Unsupported or invalid framebuffer data'))
            worker.join(16)
            assert results == [None], results
    print('PASS: VNC menu, RFB 3.8 DES and 3.7/3.3 None, Raw/RRE/CopyRect/TRLE/ZRLE, keyboard, mouse, cursor shape and reset, resize, malformed updates, reconnect')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    check(parser.parse_args().art)
