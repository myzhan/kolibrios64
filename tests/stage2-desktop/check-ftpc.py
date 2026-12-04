#!/usr/bin/env python3
"""Drive FTPC from the stock menu against a loopback-only FTP server."""
import argparse
from contextlib import closing
from pathlib import Path
import runpy
import socket
import threading

h = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
fat = runpy.run_path(str(h['ROOT']/'tests/stage2-fs/fat32_model.py'))['Fat32']
font = (h['ROOT']/'user/charsets/fonts/cp866-8x16.raw').read_bytes()
payload = bytes(range(256))*28 + b'\0end'
login = (320, 324)
main = (35, 44)


def rendered(frame, pos, x, y, text, color, background):
    ink, blank = (v.to_bytes(3, 'big') for v in (color, background))
    # The stock list rows have 15 visible scanlines; the font is 16 high.
    rows=15 if pos==main and 105<=y<316 else 16
    for row in range(rows):
        expected = b''.join(ink if font[ch*16+row] & (128>>bit) else blank
                            for ch in text.encode() for bit in range(8))
        i = 3*(1024*(pos[1]+y+row)+pos[0]+x)
        if frame[i:i+len(expected)] != expected:
            return False
    return True


def listener():
    server = socket.socket()
    server.bind(('127.0.0.1',0))
    server.listen()
    server.settimeout(20)
    return server


def serve(server, uploads, errors):
    data = None
    failed = False
    directory = '/'
    extra = set()
    try:
        conn, _ = server.accept()
        with conn, conn.makefile('rb') as commands:
            conn.settimeout(25)
            conn.sendall(b'220-Local test\r\nMore info\r\n220 Ready\r\n')
            for command in commands:
                verb, _, arg = command.rstrip(b'\r\n').partition(b' ')
                if verb == b'USER' and arg == b'anonymous': msg = b'331 Password'
                elif verb == b'PASS': msg = b'230 Logged in'
                elif verb == b'TYPE' and arg == b'I': msg = b'200 Binary'
                elif verb == b'CWD':
                    directory = arg.decode()
                    msg = b'250 Changed'
                elif verb == b'PWD': msg = b'257 "'+directory.encode()+b'"'
                elif verb == b'MKD':
                    assert arg == b'tmpdir'
                    extra.add(arg)
                    msg = b'257 Created'
                elif verb == b'RMD':
                    extra.remove(arg)
                    msg = b'250 Removed'
                elif verb in (b'EPSV', b'PASV'):
                    if verb == b'EPSV' and directory == '/archive':
                        conn.sendall(b'502 EPSV unavailable\r\n')
                        continue
                    if data: data.close()
                    data = listener()
                    port = data.getsockname()[1]
                    msg = (f'229 Entering (|||{port}|)' if verb == b'EPSV' else
                           f'227 Entering (192,0,2,1,{port//256},{port%256})').encode()
                elif verb in (b'MLSD',b'LIST',b'NLST',b'RETR',b'STOR'):
                    with closing(data.accept()[0]) as stream:
                        data.close()
                        data = None
                        if verb == b'MLSD' and directory == '/archive':
                            conn.sendall(b'502 Use LIST\r\n')
                            continue
                        conn.sendall(b'150 Data\r\n')
                        if verb == b'MLSD':
                            # A coalesced control reply can precede the separate data EOF.
                            stream.sendall(b'type=file;size=7172; BLOB.BIN\r\ntype=dir; archive\r\n')
                            for name in sorted(extra): stream.sendall(b'type=dir; '+name+b'\r\n')
                        elif verb == b'NLST': stream.sendall(b'BLOB.BIN\r\narchive\r\n')
                        elif verb == b'LIST':
                            stream.sendall(b'-rw-r--r-- 1 user group 12 Dec 01 16:00 file with spaces\r\n')
                        elif verb == b'RETR':
                            assert arg == b'BLOB.BIN',arg
                            stream.sendall(payload if not failed else b'incomplete')
                            failed = not failed
                            if not failed:
                                conn.sendall(b'426 Transfer aborted\r\n')
                                continue
                        else:
                            assert arg == b'BLOB.BIN',arg
                            block = bytearray()
                            while part := stream.recv(733):
                                block.extend(part)
                            uploads.append(bytes(block))
                    msg = b'226 Complete'
                else: raise ValueError((verb,arg))
                conn.sendall(msg+b'\r\n')
    except Exception as error:
        errors.append(error)
    finally:
        if data: data.close()


def check(art,disk):
    desktop = h['Desktop'](art)
    def label(pos,x,y,s,c,b):
        desktop.wait(s,lambda f:rendered(f,pos,x,y,s,c,b),timeout=15)
    def status(s): label(main,185,323,s,0x333333,0xe6e6e6)
    def text(s):
        for ch in s: desktop.key({'.':'dot'}.get(ch,ch))
    for x,y in [(32,754),(100,544),(300,648),(500,466)]:
        desktop.click(x,y)
    label(login,3,7,'Username:',0x333333,0xe6e6e6)
    with closing(listener()) as server:
        uploads, errors = [], []
        worker = threading.Thread(target=serve,args=(server,uploads,errors),daemon=True)
        worker.start()
        desktop.click(410,394); desktop.key('delete'); text('10.0.2.2')
        desktop.key('tab'); desktop.key('delete'); text(str(server.getsockname()[1]))
        desktop.key('ret')
        status('Ready')
        desktop.click(505,134); text('tmpdir'); desktop.key('ret')
        label(main,421,136,'tmpdir',0x292929,0xffffff)
        desktop.key('down'); desktop.key('down')
        desktop.click(765,105)
        status('Remove selected remote entry?')
        desktop.key('esc')
        desktop.click(765,105); desktop.key('ret'); status('Ready')
        desktop.click(505,74); text('archive'); desktop.key('ret'); status('Ready')
        label(main,421,106,'archive',0x292929,0xb4d8ff)
        desktop.click(505,74); desktop.key('delete'); desktop.key('ret'); status('Ready')
        desktop.click(718,105)
        label(main,54,515,'226 Complete',0x333333,0xffffff)
        desktop.click(125,382)
        desktop.key('ret')
        status('Transfer complete.')
        assert fat(disk.read_bytes()).read('/BLOB.BIN') == payload
        desktop.key('down'); desktop.key('ret')
        label(main,413,82,'/archive',0x333333,0xffffff)
        label(main,421,121,'file with spaces',0x292929,0xffffff)
        desktop.key('backspace'); status('Ready')
        desktop.key('tab')
        volume=fat(disk.read_bytes())
        entries=[e for e in volume.root() if not e.attr & 8]
        index=next(i for i,e in enumerate(entries) if e.name=='BLOB.BIN')
        for _ in range(index): desktop.key('down')
        desktop.key('ret')
        status('Replace destination file?')
        desktop.key('ret')
        status('Transfer complete.')
        assert uploads==[payload],uploads
        desktop.key('tab'); desktop.key('ret'); status('Replace destination file?')
        desktop.key('ret')
        label(login,3,185,'Transfer failed.',0x992222,0xe6e6e6)
        assert fat(disk.read_bytes()).read('/BLOB.BIN') == payload
        worker.join(3)
        assert not errors,errors
    print('PASS: original FTP menu/login, split control and data streams, MLSD, PASV/LIST fallback, '
          'directory navigation, binary download and upload, overwrite confirmation and aborted transfer rollback')


if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('art',type=Path); ap.add_argument('disk',type=Path)
    args=ap.parse_args(); check(args.art,args.disk)
