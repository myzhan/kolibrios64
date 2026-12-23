#!/usr/bin/env python3
"""Exercise Liza with a loopback POP3 fixture and a private FAT32 disk."""
import argparse
import base64
from pathlib import Path
import runpy
import socketserver
import tempfile
import threading
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
tools = runpy.run_path(str(HERE/'check-cmm-tools.py'))
setup = tools['setup']
ROOT = tools['ROOT']
fat = runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))
HW = runpy.run_path(str(HERE/'check-hardware-boot.py'))

FIRST = (b'From: test@example.test\r\nSubject: =?UTF-8?Q?First_letter?=\r\n'
         b'Content-Transfer-Encoding: quoted-printable\r\n\r\nHello=20reader\r\n.dot\r\n')
SECOND = (b'Subject: =?UTF-8?B?U2Vjb25k?=\r\nContent-Type: multipart/mixed; boundary="part"\r\n\r\n'
          b'--part\r\nContent-Type: text/plain\r\nContent-Disposition: attachment\r\n\r\nskip\r\n'
          b'--part\r\nContent-Type: text/plain\r\nContent-Transfer-Encoding: base64\r\n\r\n'
          + base64.b64encode(b'New letter\r\n'+b'line\r\n'*9+b'Last page\r\n'+b'end\r\n'*9)
          + b'\r\n--part--\r\n')


class Peer(socketserver.StreamRequestHandler):
    def handle(self):
        self.request.settimeout(60)
        self.wfile.write(b'+OK ready\r\n')
        letters = [FIRST, SECOND] + [
            f'Subject: Extra {n}\r\n\r\nMessage {n}\r\n'.encode() for n in range(3,7)]
        sizes = [len(mail) for mail in letters]
        listing = b''.join(f'{i} {size}\r\n'.encode() for i,size in enumerate(sizes,1))
        replies = {b'USER reader': b'+OK', b'PASS fixture': b'+OK',
                   b'STAT': f'+OK {len(letters)} {sum(sizes)}'.encode(),
                   b'LIST': b'+OK\r\n'+listing+b'.', b'QUIT': b'+OK'}
        for number, mail in enumerate(letters, 1):
            replies[f'RETR {number}'.encode()] = b'+OK\r\n'+mail.replace(b'\n.', b'\n..')+b'.'
        while line := self.rfile.readline(512):
            command = line.rstrip(b'\r\n')
            self.server.commands.append(command.split()[0])
            self.wfile.write(replies.get(command, b'-ERR unexpected command')+b'\r')
            time.sleep(.03)
            self.wfile.write(b'\n')
            if command == b'QUIT':
                break


def check(work, bin_dir, peer):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    sample = work/'sample'
    sample.write_bytes(FIRST)
    manifest['/MAIL0001.EML'] = sample
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    art = work/'vm'
    serial = art/'serial.log'
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    with HW['machine'](art, bin_dir, serial=f'file:{serial}', memory=256, drives=(drive,),
                       netdevs=('user,id=knet,ipv6=off',),
                       devices=('virtio-blk-pci,drive=desktop','virtio-net-pci-non-transitional,netdev=knet')):
        ui = setup['DESKTOP']['Desktop'](art)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())

        def write(value):
            for ch in value:
                ui.key({'@':'shift-2','.':'dot',' ':'spc','/':'slash'}.get(ch,ch))

        def label(value, x=222, y=422, ink='202020', bg='ffffff'):
            tools['label'](ui,value,x,y,ink,bg)

        ui.click(32,754)
        ui.click(100,699)
        write('open /mail0001.eml')
        ui.key('ret')
        ui.move(900,640)
        label('Hello reader')
        label('.dot',y=438)
        label('First letter',276,398,bg='f4f5f6')
        ui.key('esc')
        ui.key('esc')
        print('PASS associated EML, quoted-printable, encoded subject')
        tools['launch'](ui,'liza')
        label('POP3 without TLS.',237,519,'923b16','f4f5f6')
        ui.click(450,421)
        label('Network settings',237,184,'193f60','f4f5f6')
        ui.key('spc')
        write('10.0.2.2')
        ui.key('tab')
        ui.key('ctrl-a')
        write(str(peer.server_address[1]))
        ui.key('ret')
        write('reader@example.test')
        ui.key('tab')
        write('fixture')
        ui.key('ret')
        ui.move(900,650)
        label('Ready',222,587,'193f60','f4f5f6')
        label('Hello reader')
        label('.dot',y=438)
        ui.key('f5')
        ui.wait('refresh',lambda _:peer.commands.count(b'RETR')==2)
        label('Ready',222,587,'193f60','f4f5f6')
        ui.key('down')
        label('New letter')
        label('Second',276,398,bg='f4f5f6')
        ui.key('pgdn')
        label('Last page')
        # Shrink the list to four rows. The enlarged preview can show
        # fourteen lines, so the previous last-page offset clamps to six.
        ui.drag((510,347),(510,275))
        ui.move(900,650)
        label('Second',276,326,bg='f4f5f6')
        label('Last page',y=414)
        ui.key('pgup')
        label('New letter',y=350)
        ui.drag((803,375),(803,550))
        ui.move(900,650)
        label('Last page',y=414)
        # Inspect the end of the inbox without downloading or selecting.
        ui.drag((803,225),(803,267))
        ui.move(900,650)
        label('(no subject)',273,202,'000000')
        label('Second',276,326,bg='f4f5f6')
        label('Last page',y=414)
        assert peer.commands.count(b'RETR') == 3, peer.commands
        # Restore the divider. All six messages fit again.
        ui.drag((510,275),(510,347))
        ui.move(900,650)
        label('Second',273,220,'000000','eeeeee')
        label('Second',276,398,bg='f4f5f6')
        ui.key('f2')

        def saved(_):
            try:
                fs = fat['Fat32'](disk.read_bytes(),long_names=True)
                return fs.read('/MAIL0002.EML') == SECOND and fs.read('/MAIL0001.EML') == FIRST
            except fat['Fat32Error']:
                return False
        ui.wait('save without overwrite',saved)
        print('PASS POP3 login, refresh, dot unstuffing, multipart, split panes, independent scrolling and exact EML save')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp, socketserver.ThreadingTCPServer(('127.0.0.1',0), Peer) as server:
        server.commands = []
        threading.Thread(target=server.serve_forever,daemon=True).start()
        try:
            check(Path(tmp),args.bin_dir.resolve(),server)
        finally:
            server.shutdown()
            print('POP3 commands',server.commands)
