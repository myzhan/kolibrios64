#!/usr/bin/env python3
"""Exercise the original Telnet prompt against a local scripted TCP peer."""
import argparse
from pathlib import Path
import runpy
import socket
import threading
import time

h = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
font = (h['ROOT'] / 'user/charsets/fonts/cp866-8x16.raw').read_bytes()
X, Y = 192, 168


def text_at(frame, x, y, text, color=0xaaaaaa):
    ink = color.to_bytes(3, 'big')
    for row in range(16):
        line = b''.join(ink if font[ch*16+row] & (128 >> bit) else bytes(3)
                        for ch in text.encode('ascii') for bit in range(8))
        i = 3*((Y+16*y+row)*1024+X+8*x)
        if frame[i:i+len(line)] != line:
            return False
    return True


def check(art):
    d = h['Desktop'](art)
    for x,y in [(32,754),(100,544),(300,648),(500,544)]:
        d.click(x,y)
    d.wait('original Telnet console',lambda f:text_at(f,0,0,'Telnet for KolibriOS'))
    def type_text(text):
        for ch in text:
            d.key({':':'shift-semicolon','.':'dot'}.get(ch,ch))
    type_text('host:99999')
    d.key('ret')
    d.wait('invalid port',lambda f:text_at(f,0,10,'Invalid hostname.'))
    result = []
    with socket.socket() as server:
        server.bind(('127.0.0.1',0))
        server.listen()
        server.settimeout(12)
        def peer():
            try:
                with server.accept()[0] as conn:
                    conn.settimeout(10)
                    for part in [b'\xff',b'\xfb\x01\xff\xfd',b'\x03\xff\xfb\x18',
                                 b'\xff\xfa\x18HIDDEN\xff',b'\xf0\x1b[2J\x1b[2;',
                                 b'4H\x1b[31mREMOTE\x1b[0m']:
                        conn.sendall(part)
                        time.sleep(.03)
                    wire = b''
                    while b'hi\r\n' not in wire:
                        chunk = conn.recv(1024)
                        if not chunk:
                            break
                        wire += chunk
                    result.append(wire)
                    conn.sendall(b'\r\nACK\r\n')
            except OSError as error:
                result.append(error)
        thread = threading.Thread(target=peer,daemon=True)
        thread.start()
        type_text('10.0.2.2:'+str(server.getsockname()[1]))
        d.key('ret')
        d.wait('fragmented options, positioned red text',lambda f:text_at(f,3,1,'REMOTE',0xaa0000))
        type_text('hi')
        d.key('ret')
        d.wait('peer EOF and new prompt',lambda f:any(text_at(f,0,y,'Remote host closed the connection.')
                                                      for y in range(25)))
        thread.join(3)
        assert len(result)==1 and isinstance(result[0],bytes),result
        assert result[0]==b'\xff\xfd\x01\xff\xfb\x03\xff\xfe\x18hi\r\n',result
    d.key('ret')
    print('PASS: menu, host/port check, TCP, split IAC/SB, ECHO and SGA negotiation, ANSI cursor/colour, keyboard, EOF')


if __name__ == '__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art',type=Path)
    check(parser.parse_args().art)
