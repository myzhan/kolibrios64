#!/usr/bin/env python3
"""Build kos_mbedtls with the KolibriOS64 TinyCC target and its own archive writer."""
import argparse
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import tempfile

ROOT=Path(__file__).resolve().parents[1]
APP=ROOT/'user/ktcc'
PORT=APP/'mbedtls'


def adapt(upstream,stage):
    headers=stage/'include/mbedtls'
    shutil.copytree(upstream/'include/mbedtls',headers)
    config=headers/'config.h'
    text=config.read_text()
    # K64 exposes POSIX directory streams and 64-bit seek, stat and file IO.
    # Enable the original file APIs and use the SDK path limit in directory scans.
    assert text.count('//#define MBEDTLS_FS_IO\n')==1
    text=text.replace('//#define MBEDTLS_FS_IO\n',
                      '#define MBEDTLS_FS_IO\n#define MBEDTLS_X509_MAX_FILE_PATH_LEN 4096\n')
    # Portable C paths, with the same MPI limb ABI for library and clients.
    for key in ['HAVE_ASM','AESNI_C','PADLOCK_C','NO_DEFAULT_ENTROPY_SOURCES']:
        line='#define MBEDTLS_'+key+'\n'
        assert text.count(line)==1,key
        text=text.replace(line,'')
    text=text.replace('#define MBEDTLS_CONFIG_H\n','''#define MBEDTLS_CONFIG_H
/* KolibriOS64 TinyCC, portable C with 32-bit MPI limbs. */
#define MBEDTLS_HAVE_INT32
#define MBEDTLS_ENTROPY_HARDWARE_ALT
''')
    assert '#define MBEDTLS_ENTROPY_HARDWARE_ALT\n' in text
    config.write_text(text)
    # The loader exports mbedtls_init. K64 supplies the same entry in
    # kolibri.c and keeps the three legacy PadLock names on portable builds.
    platform=headers/'platform.h'
    setup='int mbedtls_platform_setup( mbedtls_platform_context *ctx );'
    assert platform.read_text().count(setup)==1
    platform.write_text(platform.read_text().replace(setup, setup+'\nint mbedtls_init( void );'))
    padlock=headers/'padlock.h'
    text=padlock.read_text()
    first=text.index('/* Some versions of ASan')
    last=text.index('#include <stdint.h>', first)
    text=text[:first]+"""/* K64 declares the portable entry points without enabling i386 assembly. */
"""+text[last:]
    text=text.replace('#endif /* HAVE_X86  */\n','').replace('((int32_t) (x)', '((uintptr_t) (x)')
    padlock.write_text(text)
    source=stage/'library'
    source.mkdir()
    files=re.findall(r'^\s*"([a-z0-9_]+\.c)",?\s*$',(upstream/'library/Tupfile.lua').read_text(),re.M)
    for name in files:
        if name=='entropy_poll.c':
            continue  # replaced by kolibri.c, including all seven original callbacks
        data=(upstream/'library'/name).read_bytes()
        if name=='entropy.c':
            first=data.index(b'    /* add KolibriOS entropy sources */')
            last=data.index(b'#if defined(MBEDTLS_TEST_NULL_ENTROPY)',first)
            data=data[:first]+b'    /* K64 uses the hardware callback below. */\n'+data[last:]
        if name=='asn1write.c':
            # Upstream 2.16.6 stores only the low byte of a C int. Emit
            # the minimal signed big-endian representation backwards.
            function=data.index(b'int mbedtls_asn1_write_int(')
            first=data.index(b'    if( *p - start < 1 )',function)
            last=data.index(b'    MBEDTLS_ASN1_CHK_ADD',first)
            assert b'*--(*p) = val;' in data[first:last]
            data=data[:first]+b'''    unsigned int bits = (unsigned int) val;
    unsigned int rest = val < 0 ? ~bits : bits;
    do
    {
        if( *p - start < 1 )
            return( MBEDTLS_ERR_ASN1_BUF_TOO_SMALL );

        *--(*p) = (unsigned char) bits;
        len++;
        if( rest < 0x80 )
            break;
        bits >>= 8;
        rest >>= 8;
    }
    while( 1 );

'''+data[last:]
        if name=='net_sockets.c':
            data=data.replace(b'        close( ctx->fd );\n        ret =',b'        close( ctx->fd );\n        ctx->fd = -1;\n        ret =')
        (source/name).write_bytes(data)
    shutil.copyfile(PORT/'library/kolibri.c',source/'kolibri.c')
    shutil.copyfile(upstream/'gpl-2.0.txt',stage/'COPYING')
    return source


def publish(path,data,check):
    if check:
        if not path.is_file() or path.read_bytes()!=data:
            raise SystemExit('stale generated file '+str(path))
    else:
        path.parent.mkdir(exist_ok=True,parents=True)
        path.write_bytes(data)


def build(args,stage):
    upstream=args.source/'programs/develop/libraries/kos_mbedtls'
    source=adapt(upstream,stage)
    host=args.host
    if not host:
        host=stage/'host'
        subprocess.run([os.sys.executable,'-B',ROOT/'tools/gen-ktcc.py','--source',args.source,
                        '--host-only',host],check=True)
    subprocess.run([args.clang,'-DK64_HOST','-std=c11','-O2',APP/'tiny_libmaker.c',
                    '-o',stage/'libmaker'],check=True)
    shutil.copytree(APP/'include',stage/'sdk')
    objects=[]
    errors=[]
    for path in sorted(source.glob('*.c')):
        obj=path.stem[:13]+'.o'
        assert obj not in objects,obj
        command=f'-Iinclude -Isdk -c library/{path.name} -o {obj}'
        result=subprocess.run([host,command],cwd=stage,capture_output=True)
        if result.returncode:
            errors.append(path.name)
            print(path.name,(result.stdout+result.stderr).decode(errors='replace')[:500])
        else:
            if result.stderr:
                print(result.stderr.decode(errors='replace')[:500])
            objects.append(obj)
    if errors:
        raise SystemExit('failed to compile '+', '.join(errors))
    subprocess.run([stage/'libmaker','rcs','libmbedtls.a',*objects],cwd=stage,check=True)
    data=(stage/'libmbedtls.a').read_bytes()
    assert data.startswith(b'!<arch>\n/ ')
    count=struct.unpack_from('>I',data,68)[0]
    names=set(data[72+4*count:].split(b'\0',count)[:count])
    original=args.source/'programs/develop/ktcc/bin/lib/mbedtls.def'
    expected={x.strip() for x in original.read_bytes().split(b'EXPORTS',1)[1].splitlines() if x.strip()}
    assert len(expected)==748 and expected<=names,sorted(expected-names)
    print('PASS',len(objects),'C units,',len(data),'archive bytes,',len(expected),'original exports')
    for folder in ('include/mbedtls','library'):
        for file in sorted((stage/folder).iterdir()):
            if file.name!='kolibri.c':
                publish(PORT/folder/file.name,file.read_bytes(),args.check)
    publish(PORT/'COPYING',(stage/'COPYING').read_bytes(),args.check)
    generate_inc(APP/'lib/libmbedtls.inc',data,args.check)
    for name in ('gen_entropy.c','gen_random_ctr_drbg.c'):
        publish(PORT/name,(upstream/'programs/random'/name).read_bytes(),args.check)
    # Keep the original 32-bit loader client for source comparison. The
    # adapted C client links both native archives and reads a PEM trust file.
    publish(PORT/'upstream/ssl_client1.c',(upstream/'programs/ssl/ssl_client1.c').read_bytes(),args.check)
    for name in ('network','socket'):
        shutil.copyfile(APP/(name+'.c'),stage/(name+'.c'))
        subprocess.run([host,f'-Isdk -c {name}.c -o {name}.o'],cwd=stage,check=True)
    subprocess.run([stage/'libmaker','rcs','libnetwork.a','network.o','socket.o'],cwd=stage,check=True)
    build_clients(host,stage,args.check)


def build_clients(host,stage,check):
    # Link against the same archives and embedded CRT as a guest rebuild.
    for filename in ('gen_entropy','gen_random_ctr_drbg','tlsloop','ssl_client1'):
        shutil.copyfile(PORT/(filename+'.c'),stage/(filename+'.c'))
        libs='libmbedtls.a'+(' libnetwork.a' if filename=='ssl_client1' else '')
        command=f'-Werror -Iinclude -Isdk {filename}.c {libs} -o {filename}.bin'
        subprocess.run([host,command],cwd=stage,check=True)
        binary=(stage/(filename+'.bin')).read_bytes()
        assert binary.startswith(b'K64APP01')
        generate_inc(PORT/(filename+'.inc'),binary,check)


def generate_inc(path,data,check):
    lines=['; Generated by tools/gen-ktcc-mbedtls.py from kos_mbedtls 2.16.6']
    for pos in range(0,len(data),48):
        lines.append('db '+','.join(map(str,data[pos:pos+48])))
    publish(path, ('\n'.join(lines)+'\n').encode(),check)


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source',type=Path,default=ROOT.parent/'kolibrios')
    parser.add_argument('--host',type=Path,help='existing standalone gen-ktcc.py --host-only build')
    parser.add_argument('--clang',default=os.environ.get('CLANG','clang'))
    parser.add_argument('--check',action='store_true')
    args=parser.parse_args()
    args.source=args.source.resolve()
    if args.host:
        args.host=args.host.resolve()
    with tempfile.TemporaryDirectory(prefix='ktcc-mbedtls.') as tmp:
        build(args,Path(tmp))
