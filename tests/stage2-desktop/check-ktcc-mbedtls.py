#!/usr/bin/env python3
"""Run the K64 KTCC port of kos_mbedtls with and without the CPU generator."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE=Path(__file__).resolve().parent
suite=runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT,SDK=suite['ROOT'],suite['SDK']


def check(work,bin_dir,enabled):
    files=suite['fixture_manifest'](suite['builder'],ROOT/'user/desktop-manifest.json')
    lib=SDK+'LIB/LIBMBEDTLS.A'
    dest=SDK+'MBEDTLS/'
    extra={lib:files[lib],'/test.c':HERE/'ktcc-mbedtls.c',
           '/gen.bin':files[dest+'GEN_ENTROPY.BIN'],'/demo.bin':files[dest+'TLSLOOP.BIN'],
           '/random.c':files[dest+'GEN_RANDOM_CTR_DRBG.C'],
           '/random.bin':files[dest+'GEN_RANDOM_CTR_DRBG.BIN'],
           '/tlsloop.c':files[dest+'TLSLOOP.C'],'/gen_entropy.c':files[dest+'GEN_ENTROPY.C']}
    commands=['/test.c -lmbedtls -o /test.bin']
    if enabled:
        commands+=['/tlsloop.c -lmbedtls -o /client.bin','/gen_entropy.c -lmbedtls -o /generate.bin',
                   '!/gen.bin /rng','!/test.bin','!/demo.bin','!/client.bin','!/generate.bin /out',
                   '-Werror /random.c -lmbedtls -o /fresh.bin','!/fresh.bin /fresh.dat',
                   '!/random.bin /sample.dat','!/random.bin','!/fresh.bin /absent/out.dat']
    else:
        commands+=['!/test.bin unsupported','!/demo.bin','!/gen.bin /rng','!/random.bin /sample.dat']
    cpu='qemu64,+popcnt,'+('+rdrand' if enabled else '-rdrand')
    results=suite['run_batch'](work,bin_dir,extra,commands,cpu=cpu,memory=256)
    for command,(rc,output) in zip(commands,results):
        print(cpu,command,rc,output[:160],flush=True)
    if enabled:
        assert [rc for rc,_ in results]==[0]*11+[1,1]
        assert b'usage:' in results[11][1] and b'failed to open' in results[12][1]
        fs=suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
        assert fs.read('/FRESH.BIN') == Path(extra['/random.bin']).read_bytes()
        for i,path in ((9,'/FRESH.DAT'),(10,'/SAMPLE.DAT')):
            assert b'100.0% done' in results[i][1], results[i][1][-200:]
            assert len(fs.read(path)) == 768*1024, path
        assert results[4][1].splitlines()==[b'Entropy OK',b'Self tests OK',b'Certificates OK',b'File OK']
        for i in (5,6):
            assert results[i][1].splitlines()==[b'TLSv1.2',b'TLS-PSK-WITH-AES-128-GCM-SHA256',
                                               b'Hello from client',b'Hello from server',b'Closed']
        for i in (3,7):
            assert b'100.0% done' in results[i][1]
    else:
        assert [rc for rc,_ in results]==[0,0,1,1,1]
        assert b'mbedtls_ctr_drbg_seed' in results[4][1]
        assert results[1][1].strip()==b'Unsupported CPU handled'
        assert b'mbedtls_ctr_drbg_seed' in results[2][1] and b'mbedtls_entropy_func' in results[3][1]
    print('PASS',cpu,'KTCC Mbed TLS')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args=parser.parse_args()
    for enabled in (True,False):
        with tempfile.TemporaryDirectory(prefix='k64-mbed.',dir='/tmp') as tmp:
            check(Path(tmp),args.bin_dir.resolve(),enabled)
