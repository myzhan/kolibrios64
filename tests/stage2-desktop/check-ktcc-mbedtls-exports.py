#!/usr/bin/env python3
"""Compare kos_mbedtls C declarations, ELF references and actual SDK calls."""
import argparse
import csv
from io import StringIO
from pathlib import Path
import re
import runpy
import socketserver
import threading
import tempfile

HERE = Path(__file__).resolve().parent
sdk = runpy.run_path(str(HERE/'check-ktcc-sdk-exports.py'))
suite, ROOT, LIB = sdk['suite'], sdk['ROOT'], sdk['SDK']+'LIB/'
inspect = runpy.run_path(str(HERE/'check-ar.py'))['inspect']
symbols = runpy.run_path(str(HERE/'check-ktcc-options.py'))['symbols']
HEADERS = """aes arc4 asn1 asn1write base64 bignum blowfish camellia ccm certs chacha20
chachapoly cipher ctr_drbg debug des dhm ecdh ecdsa ecp entropy entropy_poll error gcm
hkdf hmac_drbg md md5 net_sockets oid padlock pem pk pkcs12 pkcs5 platform platform_util
poly1305 ripemd160 rsa rsa_internal sha1 sha256 sha512 ssl ssl_cache ssl_ciphersuites
ssl_cookie ssl_internal ssl_ticket version x509 x509_crl x509_crt x509_csr xtea""".split()


def generate(work, names):
    includes = ''.join(f'#include <mbedtls/{h}.h>\n' for h in HEADERS)
    # Use declarations from the installed headers, with no invented externs.
    refs = ',\n'.join(f'(const void *)&{name}' for name in sorted(names))
    (work/'decl.c').write_text(includes+'''
static const void *volatile entries[] = {
'''+refs+'''
};
int main(void)
{
    for (unsigned i=0;i<sizeof(entries)/sizeof(*entries);i++)
        if (!entries[i]) return 1;
    return 0;
}
''')
    tests = sorted(n for n in names if n.endswith('_self_test'))
    assert len(tests) == 25
    (work/'self.c').write_text(includes+'#include "trace.h"\nint main(void) {\n'+
        ''.join(f'    if (CALL({n})(0)) return {i};\n' for i,n in enumerate(tests,1))+
        '    return 0;\n}\n')
    (work/'trace.h').write_text(r'''#include <stdio.h>
#define CALL(fn) (puts("\nCALL " #fn), fn)
#define DATA(sym) (puts("\nDATA " #sym), &(sym))
''')
    samples = ('platform','asn1','cert','tls','digest','cipher','stream','files',
               'numbers','random','debug','x509')
    return {'decl':work/'decl.c', 'self':work/'self.c',
            **{s:HERE/f'sdk-{s}.c' for s in samples},
            'net':HERE/'ktcc-mbedtls-net.c'}


class Peer(socketserver.StreamRequestHandler):
    def handle(self):
        self.connection.settimeout(10)
        if self.rfile.read(7) == b'request':
            self.wfile.write(b'split ')
            self.wfile.write(b'answer')


def report(expected,objects,provider,clients,write_map):
    # Record successful, directly referenced calls only. In particular, a
    # built-in self test is not evidence for a client's use of its callees.
    out = StringIO()
    rows = csv.writer(out,lineterminator='\n')
    rows.writerow(['original export','archive member','kind','guest evidence','direct clients'])
    for name in sorted(expected):
        covered = clients[name]
        kind = 'data' if name in objects else 'function'
        result = ('read' if name in objects else 'called') if covered else 'address only'
        rows.writerow([name,provider[name],kind,result,' '.join(sorted(covered))])
    path = ROOT/'docs/KTCC-MBEDTLS-EXPORTS.csv'
    if write_map:
        path.write_text(out.getvalue())
    elif out.getvalue()!=path.read_text():
        raise AssertionError('Review differences in the guest export map and rerun with --write-map')


def check(work,bin_dir,write_map=False):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    expected = set(sdk['names'](sdk['ORIGINAL']/'mbedtls.def'))
    archive = LIB+'LIBMBEDTLS.A'
    entries, index = inspect(Path(files[archive]).read_bytes())
    members = {key:symbols(data) for key,data in entries}
    provider = dict(index)
    assert len(expected)==748 and expected <= provider.keys(), expected-provider.keys()
    for name in expected:
        binding, section, _, _ = members[provider[name]][name]
        assert binding in (1,2) and section, name
    clients = generate(work, expected)
    evidence = {name:[] for name in expected}
    objects = {'mbedtls_test_cas_pem','mbedtls_test_cas_pem_len'}
    # Keep the local certificate and key agreement round trips in a separate offline boot.
    # Each batch has its own guest time budget and independently read ELF files.
    check_clients(work,bin_dir,files,clients,expected,objects,evidence,work/'trace.h')
    offline = work/'offline'
    offline.mkdir()
    fixtures = {s:HERE/f'sdk-{s}.c' for s in ('public','writer','signature','agreement','rsa')}
    check_clients(offline,bin_dir,files,fixtures,expected,objects,evidence,work/'trace.h')
    observed = {name for name,owners in evidence.items() if owners}
    assert objects <= observed and len(observed) == 680, len(observed)
    report(expected,objects,provider,evidence,write_map)
    print('PASS kos_mbedtls',len(observed),'observed,',len(expected-observed),'remaining')


def check_clients(work,bin_dir,files,clients,expected,objects,evidence,trace):
    archive = LIB+'LIBMBEDTLS.A'
    extra = {archive:files[archive], '/TRACE.H':trace}
    def run(port=None):
        commands = []
        for name,source in clients.items():
            extra['/'+name.upper()+'.C'] = source
            flags, libs, args = ('', '', '')
            if name == 'net':
                flags, libs, args = ' -DTRACE_PEER', ' -lnetwork', f' {port}'
            commands += [f'-Werror{flags} -c /{name}.c -o /{name}.o',
                         f'/{name}.o -lmbedtls{libs} -o /{name}.bin', f'!/{name}.bin{args}']
        # Fresh RSA key generation has variable runtime under TCG.
        return commands, suite['run_batch'](work,bin_dir,extra,commands,memory=256,
                                             cpu='qemu64,+popcnt,+rdrand',network=port is not None,
                                             command_timeout=300 if 'rsa' in clients else 180)
    if 'net' in clients:
        netlib = LIB+'LIBNETWORK.A'
        extra.update({netlib:files[netlib],'/LIB/NETWORK.K64':files['/LIB/NETWORK.K64']})
        with socketserver.ThreadingTCPServer(('127.0.0.1',0), Peer) as peer:
            thread = threading.Thread(target=peer.serve_forever,daemon=True)
            thread.start()
            try:
                commands,results = run(peer.server_address[1])
            finally:
                peer.shutdown()
                thread.join()
    else:
        commands,results = run()
    failures = [(cmd,rc,out[-430:]) for cmd,(rc,out) in zip(commands,results,strict=True) if rc]
    assert not failures, failures
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    for (name,src),(_,out) in zip(clients.items(),results[2::3],strict=True):
        imports = {n for n,(_,sec,_,_) in symbols(fs.read('/'+name.upper()+'.O')).items() if not sec}
        if name=='decl':
            assert expected <= imports, expected-imports
            print('PASS',len(expected),'typed references from installed headers and ELF providers')
            continue
        lines = out.decode(errors='replace').splitlines()
        calls = {line[5:] for line in lines if line.startswith('CALL ')}
        data = {line[5:] for line in lines if line.startswith('DATA ')}
        targets = set(re.findall(r'\b(?:CALL|DATA|POLL)\((mbedtls_\w+)\)',src.read_text()))
        assert calls and calls <= expected-objects and data <= objects, (name,calls-expected,data-objects)
        assert (calls|data) == targets, (name,targets^(calls|data))
        assert targets <= imports, (name,targets-imports)
        print('PASS',name,len(calls),'calls,',len(data),'data')
        for target in targets:
            evidence[target].append(src.name)


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    parser.add_argument('--write-map',action='store_true',
                        help='refresh docs/KTCC-MBEDTLS-EXPORTS.csv after successful guest checks')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-mbed-sdk.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve(),args.write_map)
