#!/usr/bin/env python3
"""Run the packaged and guest-built K64 ssl_client1 against a private local TLS peer."""
import argparse
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
import runpy
import ssl
import subprocess
import tempfile
import threading

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']
BODY = b'KTCC response\x00binary payload\r\n'


class Peer(BaseHTTPRequestHandler):
    def log_message(self, *args):
        pass

    def do_GET(self):
        self.server.requests.append((self.path, self.headers.get('Host'),
                                     self.headers.get('Connection'), self.connection.version()))
        self.send_response(200)
        self.send_header('Content-Length', str(len(BODY)))
        self.end_headers()
        self.wfile.write(BODY)


def peer_context(work):
    # The one-use certificate is a local test trust anchor. Only its public
    # half goes on the guest disk. The host listener binds to loopback.
    subprocess.run(['openssl', 'req', '-x509', '-newkey', 'rsa:2048', '-nodes',
                    '-days', '2', '-subj', '/CN=10.0.2.2',
                    '-addext', 'subjectAltName=DNS:10.0.2.2,IP:10.0.2.2',
                    '-keyout', 'peer.key', '-out', 'ca.pem'],
                   cwd=work, check=True, stderr=subprocess.PIPE)
    context = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
    context.load_cert_chain(work/'ca.pem', work/'peer.key')
    return context


def run(work, bin_dir, server):
    port = server.server_port
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p:files[p] for p in (SDK+'LIB/LIBMBEDTLS.A', SDK+'LIB/LIBNETWORK.A',
                                 '/LIB/NETWORK.K64')}
    extra.update({'/CA.PEM':work/'ca.pem','/OTHER.PEM':work/'other/ca.pem', '/TLS.C':files[SDK+'MBEDTLS/SSL_CLIENT1.C'],
                  '/TRUST/LOCAL CA.PEM':work/'ca.pem', '/SSL.BIN':files[SDK+'MBEDTLS/SSL_CLIENT1.BIN']})
    commands = ['-Werror -c /tls.c -o /tls.o',
                '/tls.o -lmbedtls -lnetwork -o /client.bin',
                f'!/ssl.bin /ca.pem 10.0.2.2 /hello%20world {port}',
                '!/client.bin', f'!/ssl.bin /missing.pem 10.0.2.2 /absent {port}',
                '!/client.bin /ca.pem 10.0.2.2 /bad 70000',
                f'!/client.bin /other.pem 10.0.2.2 /untrusted {port}',
                f'!/client.bin /trust 10.0.2.2 /directory {port}']
    streams = [b'', b'', b'', f'10.0.2.2\n/input\n{port}\n'.encode(), b'', b'', b'', b'']
    results = suite['run_batch'](work,bin_dir,extra,commands,cpu='qemu64,+popcnt,+rdrand',
                                 memory=256, network=True, stdin=streams)
    for cmd,(rc,out),expected in zip(commands,results,[0,0,0,0,1,1,1,0],strict=True):
        print(cmd,rc,out[-160:],flush=True)
        assert rc == expected, (cmd,rc,out[-1100:])
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    assert fs.read('/CLIENT.BIN') == fs.read('/SSL.BIN')
    for rc,out in results[2:4]+results[7:]:
        assert BODY in out and b'HTTP/1.0 200 OK' in out, out[-512:]
        assert b'Verifying peer X.509 certificate... ok' in out
    assert b'failed to load CA file /missing.pem' in results[4][1]
    assert b'Invalid host, path or port' in results[5][1]
    assert b'mbedtls_ssl_handshake returned' in results[6][1] and b'HTTP/1.0' not in results[6][1]
    assert server.requests == [(path,f'10.0.2.2:{port}','close','TLSv1.2')
                               for path in ('/hello%20world','/input','/directory')], server.requests
    print('PASS KTCC ssl_client1 native and guest builds, local verified TLS, binary HTTP and prompts')


def check(work,bin_dir):
    (work/'other').mkdir()
    peer_context(work/'other')
    context = peer_context(work)
    with ThreadingHTTPServer(('127.0.0.1',0),Peer) as server:
        server.requests = []
        server.socket = context.wrap_socket(server.socket,server_side=True)
        worker = threading.Thread(target=server.serve_forever,daemon=True)
        worker.start()
        try:
            run(work,bin_dir,server)
        finally:
            server.shutdown()
            worker.join()


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-tls-client.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
