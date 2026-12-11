#!/usr/bin/env python3
"""Verify the IRC desktop client against a private local TCP peer."""

import argparse
from pathlib import Path
import re
import runpy
import socket
import threading
import time

desktop = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
CLIENT_X, CLIENT_Y = 132, 149
BACK, PANEL, ACTIVE, TEXT, TITLE = '182532', '263b4c', '365672', 'e9edf2', 'ade8f4'


def check(art):
    ui = desktop['Desktop'](art)
    glyphs = desktop['runtime']['glyph_line']
    unicode_font = (desktop['ROOT'] / 'user/charsets/fonts/Unicode-8x16.raw').read_bytes()

    def has_text(frame, value, x, y, ink, background):
        fg, bg = bytes.fromhex(ink), bytes.fromhex(background)
        if value.isascii():
            expected = glyphs(value, fg, bg)
        else:
            cells = [
                glyphs(ch, fg, bg) if ch.isascii() else b''.join(
                    fg if unicode_font[ord(ch) * 16 + row] & (1 << bit) else bg
                    for row in range(16) for bit in range(8))
                for ch in value
            ]
            expected = b''.join(cell[row*24:(row+1)*24] for row in range(16) for cell in cells)
        width = len(value) * 8 * 3
        start = 3 * (1024 * (CLIENT_Y + y) + CLIENT_X + x)
        return all(frame[start + r*3072:start + r*3072 + width] == expected[r*width:(r+1)*width]
                   for r in range(16))

    def text(value, x, y, ink=TEXT, background=BACK):
        ui.wait(value, lambda frame: has_text(frame, value, x, y, ink, background))

    def log(value, ink=TEXT):
        ui.wait(value, lambda frame: any(has_text(frame, value, 8, 49 + r*16, ink, BACK)
                                        for r in range(20)))

    def enter(value):
        mapping = {'/': 'slash', ':': 'shift-semicolon', '.': 'dot', '#': 'shift-3', ' ': 'spc'}
        for ch in value:
            ui.key(mapping.get(ch, ch))
        ui.key('ret')

    ui.click(32, 754)
    ui.click(100, 544)
    ui.click(300, 648)
    ui.click(500, 440)
    log('IRC for KolibriOS', 'acbccd')
    errors = []
    with socket.socket() as listener:
        listener.bind(('127.0.0.1', 0))
        listener.listen()
        listener.settimeout(18)

        def server():
            try:
                with listener.accept()[0] as conn, conn.makefile('rb') as stream:
                    conn.settimeout(24)

                    def expect(wire):
                        got = stream.readline()
                        assert got == wire + b'\r\n', (got, wire)

                    expect(b'NICK tester')
                    expect(b'USER tester 0 * :KolibriOS')
                    conn.sendall(b'PI')
                    time.sleep(.08)
                    conn.sendall(b'NG :opaque keepalive\r\n')
                    expect(b'PONG :opaque keepalive')
                    conn.sendall(b':local 001 tester :Welcome tester\r\n')
                    expect(b'JOIN #port')
                    conn.sendall(b':tester!a@b JOIN :#port\r\n'
                                 b':local 332 tester #port :Native port topic\r\n'
                                 b':local 353 tester = #port :@Peer tester\r\n'
                                 b':local 366 tester #port :End\r\n'
                                 b':Peer!c@d PRIVMSG #port :Channel hello\r\n')
                    expect(b'PRIVMSG #port :hello room')
                    expect(b'PRIVMSG #port :\x01ACTION waves\x01')
                    for encoding in ('cp866', 'cp1251', 'utf-8'):
                        expect(b'PRIVMSG #port :ready')
                        hello = ('Привет Ёж ' + encoding).encode(encoding)
                        conn.sendall(b':Peer!c@d PRIVMSG #port :' + hello + b'\r\nPING :' + hello + b'\r\n')
                        expect(b'PONG :' + hello)
                    expect(b'PRIVMSG Peer :hello peer')
                    conn.sendall(b':Peer!c@d NOTICE tester :\x01PING no reply\x01\r\n'
                                 b':Peer!c@d PRIVMSG tester :\x01PING no closing delimiter\r\n'
                                 b':Peer!c@d PRIVMSG #port :\x01PING room notice\x01\r\n'
                                 b':Peer!c@d PRIVMSG tester :\x01PING private token\x01\r\n')
                    expect(b'NOTICE Peer :\x01PING private token\x01')
                    conn.sendall(b':Peer!c@d PRIVMSG tester :\x01VERSION\x01\r\n'
                                 b':Peer!c@d PRIVMSG tester :\x01TIME\x01\r\n')
                    expect(b'NOTICE Peer :\x01VERSION IRCC for KolibriOS64\x01')
                    time_reply = stream.readline()
                    assert re.fullmatch(rb'NOTICE Peer :\x01TIME (?:[01][0-9]|2[0-3]):[0-5][0-9]:[0-5][0-9]\x01\r\n',
                                        time_reply), time_reply
                    conn.sendall(b':Peer!c@d PRIVMSG tester :Private answer\r\n'
                                 b':Peer!c@d NICK :Other\r\n')
                    expect(b'QUIT :done')
            except (AssertionError, OSError) as error:
                errors.append(error)

        task = threading.Thread(target=server, daemon=True)
        task.start()
        enter('/nick tester')
        enter('/server 10.0.2.2:' + str(listener.getsockname()[1]))
        log('Welcome tester', TITLE)
        enter('/join #port')
        text('Native port topic', 8, 29, TITLE)
        text('@Peer', 592, 49, TEXT, PANEL)
        log('<Peer> Channel hello')
        enter('hello room')
        log('<tester> hello room')
        enter('/me waves')
        log('* tester waves', TITLE)
        for encoding, label in (('cp866', 'CP866'), ('cp1251', 'CP1251'), ('utf8', 'UTF-8')):
            enter('/code ' + encoding)
            log('Code page: ' + label, 'acbccd')
            enter('ready')
            log('<Peer> Привет Ёж ' + ('utf-8' if encoding == 'utf8' else encoding))
        ui.click(CLIENT_X + 603, CLIENT_Y + 52)
        ui.move(952, 614)
        text('Peer', 258, 7, TEXT, ACTIVE)
        enter('hello peer')
        log('<Peer> Private answer')
        text('Other', 258, 7, TEXT, ACTIVE)
        enter('/quit done')
        task.join(4)
        assert not task.is_alive() and not errors, errors
    print('PASS: IRC registration, split PING/PONG, channel and private tabs, actions, CTCP, UTF-8/CP866/CP1251 and QUIT')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    check(parser.parse_args().art)
