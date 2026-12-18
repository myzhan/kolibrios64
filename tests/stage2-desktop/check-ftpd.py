#!/usr/bin/env python3
"""Exercise the native FTP daemon from independent TCP clients through QEMU."""
import argparse
from contextlib import ExitStack, closing
from ftplib import FTP, error_perm, parse229
from io import BytesIO
from pathlib import Path
import runpy
import secrets
import socket
import subprocess
import time
from types import SimpleNamespace

HERE = Path(__file__).resolve().parent
desktop = runpy.run_path(str(HERE/'demo-session.py'))
rendered = runpy.run_path(str(HERE/'check-ftpc.py'))['rendered']
root = desktop['ROOT']
runner = desktop['runtime']['runner']
builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
Fat32 = runpy.run_path(str(root/'tests/stage2-fs/fat32_model.py'))['Fat32']
PUBLIC = b'Public guest data.\n'
PRIVATE = b'Private guest data.\n'
# More than two TX rings, with a period that does not divide a page.
BULK = bytes(range(251)) * 1103 + b'final short block'
UPLOAD = bytes(range(256))*30 + b'\x00\xff\r\n'
ORIGINAL = b'published-before-interruption\x00'


def free_ports(span):
    for _ in range(50):
        with ExitStack() as stack:
            # Stay below the host's ephemeral TCP range: connections for
            # the monitor and VNC must not race with these forwarding binds.
            base = 22000+secrets.randbelow(8000)
            try:
                for port in range(base, base+span):
                    stack.enter_context(socket.socket()).bind(('127.0.0.1', port))
            except OSError:
                continue
            return base
    raise RuntimeError('could not reserve local FTP forwarding ports')


class ExtendedFTP(FTP):
    def makepasv(self):
        return parse229(self.sendcmd('EPSV'), (self.host, self.port))


class ActiveFTP(FTP):
    def makeport(self):
        listener = socket.socket()
        try:
            listener.bind(('127.0.0.1', 0))
            listener.settimeout(self.timeout)
            listener.listen(1)
            self.sendport('10.0.2.2', listener.getsockname()[1])
            return listener
        except BaseException:
            listener.close()
            raise


def rejected(ftp, command, expected):
    try:
        ftp.sendcmd(command)
    except error_perm as exc:
        assert str(exc).startswith(expected), exc
    else:
        raise AssertionError(f'{command} was accepted')


def fetch(ftp, path):
    out = BytesIO()
    ftp.retrbinary('RETR '+path, out.write)
    return out.getvalue()


def fixture(art, passive):
    manifest = builder['load_manifest'](root/'user/desktop-manifest.json')
    assets = {
        '/FTP/README.TXT': PUBLIC,
        '/FTP/BULK.BIN': BULK,
        '/INCOMING/PRIVATE.TXT': PRIVATE,
        '/INCOMING/KEEP.BIN': ORIGINAL,
        '/SETTINGS/FTPD.INI': (
            f'[ftpd]\nport=2121\nconn=3\nip=0.0.0.0\n[pasv]\nstart={passive}\nend={passive+7}\n'
        ).encode(),
        '/SETTINGS/FTPUSERS.INI': b'[anonymous]\npass=\nhome=/FTP\nmode=19\n'
                                  b'[writer]\npass=local-verification\nhome=/INCOMING\nmode=31\n',
    }
    for index, (path, value) in enumerate(assets.items()):
        target = art/f'asset{index}'
        target.write_bytes(value)
        manifest[path] = str(target)
    disk = art/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    return disk


def check(art, bin_dir):
    art.mkdir(parents=True, exist_ok=True)
    port = free_ports(9)
    passive = port+1
    disk = fixture(art, passive)
    esp = runner['make_esp'](str(art), str(bin_dir))
    options = SimpleNamespace(qemu='qemu-system-x86_64', mem=128, cpu='qemu64,+popcnt',
                              disk=str(disk), desktop=True, display='none', hold_power=True)
    args = runner['qemu_argv'](options, str(art), esp)
    forwarding = [f'hostfwd=tcp:127.0.0.1:{port}-:2121'] + [
        f'hostfwd=tcp:127.0.0.1:{p}-:{p}' for p in range(passive, passive+8)]
    args.extend(('-netdev', 'user,id=ftp,ipv6=off,'+','.join(forwarding),
                 '-device', 'virtio-net-pci-non-transitional,netdev=ftp'))
    with (art/'qemu.log').open('w') as logging:
        proc = subprocess.Popen(args, cwd=art, stdout=logging, stderr=subprocess.STDOUT)
        try:
            ui = desktop['Desktop'](art)
            def boot(_):
                if proc.poll() is not None:
                    raise RuntimeError((art/'qemu.log').read_text())
                return 'K64-FOUNDATION-OK' in (art/'serial.log').read_text()
            ui.wait('desktop', boot)
            ui.click(32,754)
            ui.click(100,544)
            ui.click(300,674)
            ui.click(500,726)
            def server_window(frame):
                return rendered(frame,(252,280),16,12,'KolibriOS FTP Server',0xe9edf2,0x182532)

            ui.move(940,665)
            ui.wait('server from the Network / Servers menu', server_window)

            def connect(cls=FTP):
                ftp = cls(timeout=10)
                ftp.connect('127.0.0.1',port)
                return ftp

            with closing(connect()) as anon, closing(connect(ExtendedFTP)) as writer:
                rejected(anon, 'PWD', '530')
                writer.sendcmd('USER writer')
                rejected(writer, 'PASS wrong', '530')
                writer.login('writer','local-verification')
                anon.login()
                assert anon.pwd() == writer.pwd() == '/'
                assert fetch(anon,'README.TXT') == PUBLIC
                assert fetch(anon,'BULK.BIN') == BULK
                assert fetch(writer,'PRIVATE.TXT') == PRIVATE
                for path in ('../../INCOMING/PRIVATE.TXT', '0:/INCOMING/PRIVATE.TXT'):
                    anon.sendcmd('PASV')
                    rejected(anon,'RETR '+path,'550')
                rejected(anon,'STOR WRITE.TXT','550')
                rejected(anon,'PORT 192,0,2,42,200,1','501')
                rejected(anon,'PORT 10,0,2,2,0,21','501')
                assert dict(writer.mlsd())['PRIVATE.TXT'] == {'type':'file', 'size':str(len(PRIVATE))}
                assert writer.mkd('new') == '/new'
                writer.cwd('new')
                assert writer.pwd() == '/new'
                writer.storbinary('STOR blob.bin', BytesIO(UPLOAD))
                assert fetch(writer,'blob.bin') == UPLOAD
                writer.delete('blob.bin')
                writer.cwd('..')
                writer.rmd('new')
                assert writer.pwd() == '/'
                anon.quit()

                with connect(ActiveFTP) as active:
                    active.login()
                    active.set_pasv(False)
                    assert fetch(active,'README.TXT') == PUBLIC
                    active.quit()

                # Each download makes the server close its data stream first.
                # Cross the live TCP table capacity and reuse passive ports
                # before the retained TIME_WAIT records can expire.
                for _ in range(24):
                    assert fetch(writer,'PRIVATE.TXT') == PRIVATE

                # Leave a staged overwrite unfinished, then close the app.
                writer.voidcmd('TYPE I')
                with writer.transfercmd('STOR KEEP.BIN') as output:
                    marker = b'ftp-staged-unpublished'*30
                    output.sendall(marker*5)
                    until = time.monotonic()+8
                    while time.monotonic()<until:
                        raw = disk.read_bytes()
                        if marker[:256] in raw:
                            assert Fat32(raw).read('/INCOMING/KEEP.BIN') == ORIGINAL
                            break
                        time.sleep(.1)
                    else:
                        raise AssertionError('the guest did not write any staged upload data')
                    ui.key('esc')
                    ui.wait('FTP server closed', lambda frame: not server_window(frame))
        finally:
            if proc.poll() is None:
                proc.terminate()
            proc.wait(timeout=15)
    volume = Fat32(disk.read_bytes(), long_names=True)
    assert volume.read('/INCOMING/KEEP.BIN') == ORIGINAL
    assert volume.read('/FTP/README.TXT') == PUBLIC
    assert volume.read('/INCOMING/PRIVATE.TXT') == PRIVATE
    print('PASS: menu FTP service, concurrent logins, isolated roots, PASV/EPSV/PORT, multi-ring download, repeated transfers, upload and canceled overwrite')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    parser.add_argument('--bin-dir', type=Path, required=True)
    parsed=parser.parse_args()
    check(parsed.art.resolve(),parsed.bin_dir.resolve())
