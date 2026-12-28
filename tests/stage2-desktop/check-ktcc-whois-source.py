#!/usr/bin/env python3
"""Build the original KTCC WHOIS source, then exercise it on an isolated NIC."""
import argparse
import os
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
network = runpy.run_path(str(HERE/'check-ktcc-network.py'))
ROOT, builder, ktcc = (network[k] for k in ('ROOT', 'builder', 'ktcc'))
REFERENCE = Path(os.environ.get('K64_KTCC_REFERENCE', ROOT.parent/'kolibrios/programs/develop/ktcc'))


def clients(link, art):
    peer = network['Peer'](link)
    ui, run, line, _ = ktcc['compiler_session'](art)

    def finish(*messages):
        line('[Program exited] Status 0')
        for message in messages:
            line(message)
        ui.key('esc')

    run('tcc -Werror /ref.c -o /ref.bin -lnetwork')
    finish('TCC: /ref.bin')
    # This early return never enters the upstream undersized allocation.
    run('term --exec /ref.bin fixture.test -f /absent/out')
    finish("Error writing to file: '/absent/out' !")
    print('PASS unmodified WHOIS global stdout initializer, link and file-open error')

    run('tcc -Werror /w.c -o /w.bin -lnetwork')
    finish('TCC: /w.bin')

    def exchange(host, query, *parts):
        peer.dns(host)
        peer.exchange(43, query+b'\r\n', parts)

    run('term --exec /w.bin fixture.test -f /result')
    exchange(b'whois.iana.org', b'test', b'whois.reg', b'istry.test\n')
    exchange(b'whois.registry.test', b'fixture.test', b'whois.registrar.test\n')
    exchange(b'whois.registrar.test', b'fixture.test', b'Domain: FIXTURE.', b'TEST\n')
    finish()
    result = ktcc['Fat32']((art/'disk.img').read_bytes()).read('/RESULT')
    expected = b''
    for label, host, query in [(b'',b'whois.iana.org', b'test'),
                               (b'TLD',b'whois.registry.test',b'fixture.test'),
                               (b'Registrar',b'whois.registrar.test',b'fixture.test')]:
        if label:
            expected += b'\n'+label+b' Whois server is : '+host
        expected += b'\nResolving: '+host+b' ...\nFound ip: 10.0.2.2 \n'
        expected += b'\nQuerying for: '+query+b' ...\nDone\n'
        if not label:
            expected += b'\n\nResponse is:\n\nwhois.registry.test\n'
    expected += b'\nDomain: FIXTURE.TEST\n'
    assert result == expected, (result, expected)
    print('PASS WHOIS with terminator space, three queries and exact FAT32 output')

    run('term --exec /w.bin fixture.test')
    exchange(b'whois.iana.org', b'test', b'whois.registry.test\n')
    exchange(b'whois.registry.test', b'fixture.test', b'Domain: FIXTURE.TEST\n')
    finish('Domain: FIXTURE.TEST')
    print('PASS WHOIS with terminator space, default stdout and no registrar')


def check(work, bin_dir):
    files = network['fixture_manifest'](builder, ROOT/'user/desktop-manifest.json')
    required = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN',
                '/LIB/NETWORK.K64', '/KOLIBRIOS/DEVELOP/TCC/LIB/LIBNETWORK.A')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or p in required}
    original = REFERENCE/'libc.obj/samples/whois.c'
    data = original.read_bytes()
    assert b'FILE* out = stdout;' in data
    # str_replace copies a NUL after c payload bytes. Never change the
    # reference checkout or the shipped client for this fixture.
    assert data.count(b'new_subject = malloc(c);') == 1
    (work/'w.c').write_bytes(data.replace(b'new_subject = malloc(c);', b'new_subject = malloc(c + 1);'))
    manifest.update({'/REF.C': original, '/W.C': work/'w.c'})
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    network['net']['check'](work, bin_dir, existing_disk=disk, peer_check=clients)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-whois-src.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
