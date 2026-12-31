#!/usr/bin/env python3
"""Build Kobra from the original C in a guest, then run native IPC clients."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']
SDK = suite['SDK']
PROJECT = SDK+'KOBRA/'
RECIPE = SDK+'BUILD/KOBRA.RSP'
SERVICE = '/KOBRA/KOBRA.KEX'

# The existing native client covers process/thread multicast and TID reuse.
# A second KTCC-built client checks the name returned by G and exhausts the
# directory before leaving and re-registering in the same process.
CLIENT = r'''
#include <kolibri.h>
#include <sys/ksys.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct { unsigned mask; char name[128]; } Group;
typedef struct { volatile unsigned long seq; unsigned long pid[11]; Group groups[30]; } View;
static const View *view;
static const volatile unsigned long *thread_seq;
#define CHECK(condition) do { if (!(condition)) { printf("failed line %d\n", __LINE__); exit(2); } } while (0)

static void send_request(const void *msg, int size) {
    for (int i = 0; i < 250; i++) {
        long rc = k64_call(10, 6, view->pid[0], (long)msg, size);
        if (!rc) return;
        CHECK(rc == -12);
        k64_call(10, 4, 1, 0, 0);
    }
    exit(3);
}

static void barrier(void) {
    char reply[128];
    send_request("G", 1);
    CHECK(k64_call(15, 64, 250, 0, 0) == 64);
    CHECK(k64_call(10, 7, (long)reply, sizeof(reply), 0) == 11);
    CHECK(!memcmp(reply, "kobra_list", 11));
    CHECK(view->seq && !(view->seq & 1));
    CHECK(*thread_seq == view->seq);
}

int main(void) {
    char *named = NULL, *bad = NULL;
    view = k64_region_read(0x696c5f6172626f6bUL, 4096);
    CHECK(view && view->pid[0]);
    thread_seq = k64_region_read(0x32745f6172626f6bUL, 8192);
    CHECK(thread_seq);
    CHECK(_ksys_shm_open("kobra_list", 0, 4096, &named) == 4096 && named == (const char *)view);
    CHECK(_ksys_shm_open("kobra_list", 1, 4096, &bad) != 4096 && bad == NULL);
    send_request("R", 1);
    send_request("R", 1);
    send_request("J", 2);
    send_request("Jx\0bad", 7);
    send_request("Jmissing", 8);
    send_request("Jmain", 6);
    barrier();
    CHECK(view->pid[1] == k64_call(10, 1, 0, 0, 0));
    CHECK(view->groups[0].mask == 3 && !strcmp(view->groups[0].name, "main"));
    CHECK(!view->groups[1].mask);
    char name[128];
    memset(name, 'x', sizeof(name));
    name[0] = 'J';
    name[127] = 0;
    unsigned long before = view->seq;
    send_request(name, 128);
    send_request(name, 128);
    barrier();
    CHECK(view->seq == before+2); /* exactly one publication for two joins */
    for (int i = 2; i < 30; i++) {
        char group[8];
        sprintf(group, "Jg%d", i);
        send_request(group, strlen(group)+1);
    }
    send_request("Joverflow", 10);
    barrier();
    CHECK(!strcmp(view->groups[1].name, name+1));
    for (int i = 1; i < 30; i++) CHECK(view->groups[i].mask == 2);
    CHECK(!strcmp(view->groups[29].name, "g29"));
    name[0] = 'U';
    send_request(name, 128);
    send_request("Jreuse", 7);
    send_request("Sreuse", 7);
    /* Leave the process mailbox full while sending further multicasts. */
    char packet[] = "Sreuse\0!";
    for (int i = 0; i < 6; i++) {
        packet[7] = i;
        send_request(packet, 8);
    }
    for (int i = 0; i < 6; i++) {
        unsigned char data[128];
        CHECK(k64_call(15, 64, 250, 0, 0) == 64);
        CHECK(k64_call(10, 7, (long)data, 128, 0) == 9);
        CHECK(!memcmp(data, &view->pid[1], 8) && data[8] == i);
    }
    barrier();
    CHECK(!strcmp(view->groups[1].name, "reuse"));
    send_request("Umain", 6);
    send_request("Jdenied", 8);
    send_request("R", 1);
    barrier();
    CHECK(view->groups[0].mask == 3);
    for (int i = 1; i < 30; i++) CHECK(!view->groups[i].mask && !view->groups[i].name[0]);
    _ksys_shm_close("kobra_list");
    puts("directory and cleanup OK");
    return 0;
}
'''


def check(work, bin_dir, service=None, *, tinycc=False):
    manifest = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    files = {p.upper(): v for p, v in manifest.items()}
    extra = {RECIPE: files[RECIPE]}
    for base, names in [('upstream', ('kobra.c', 'kobra.h', 'gpl3.txt')),
                        ('k64', ('k64.c', 'defs.h', 'heap.h', 'ipc.h', 'malloc.h'))]:
        for name in names:
            key = PROJECT + ('K64/' if base == 'k64' else '') + name.upper()
            extra[key] = files[key]
            assert Path(files[key]).read_bytes() == (ROOT/'user/kobra'/base/name).read_bytes(), key
    deps = [key for key in extra if not key.endswith('.TXT')]

    # Point the probe at the original path. No installed binary is copied.
    extra['/KOBRA/GPL3.TXT'] = files[PROJECT+'GPL3.TXT']
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    src = (HERE/'kobra-probe.asm').read_text()
    assert src.count('/PROGRAMS/KOBRA.BIN') == 1
    src = src.replace('/PROGRAMS/KOBRA.BIN', SERVICE)
    src = src.replace('../../user/common/', str(ROOT/'user/common')+'/')
    (work/'probe.asm').write_text(src)
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", work/'probe.asm', work/'ktest.bin'],
                   env=dict(os.environ, INCLUDE=str(fork/'include')), cwd=work, check=True)
    extra['/KTEST.BIN'] = work/'ktest.bin'
    (work/'client.c').write_text(CLIENT)
    extra['/CLIENT.C'] = work/'client.c'
    commands = []
    compiler = 'KTCC'
    if service is not None:
        # The recipes suite has already built the daemon with TinyCC.
        compiler = 'TinyCC'
        extra[SERVICE] = service
    else:
        if tinycc:
            compiler = 'self-hosted TinyCC'
            build = SDK+'BUILD/TINYCC.RSP'
            extra.update({p: v for p, v in files.items()
                          if p.startswith(SDK+'TINYCC/') or p in (build, SDK+'LIB/LIBC.A')})
            commands += ['@'+build.lower()+' -o /seed', '!/seed @'+build.lower()+' -o /cc',
                         '!/cc -v']
            # The upstream driver lists only compilation units and headers.
            deps.remove(RECIPE)
        commands.append(('!/cc ' if tinycc else '')+'@'+RECIPE.lower()+' -MD -o '+SERVICE.lower())
    # Keep the C client on KTCC to test both compilers against one wire ABI.
    commands += ['-Werror /client.c -o /client', '!/ktest.bin', '!/client']
    results = suite['run_batch'](work, bin_dir, extra, commands, memory=384 if tinycc else 256)
    for command, (status, output) in zip(commands, results, strict=True):
        assert status == 0, (command, status, output[-900:])
    assert b'directory and cleanup OK' in results[-1][1], results[-1]
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    binary = fs.read(SERVICE)
    assert binary.startswith(b'K64APP01') and binary != Path(files[SERVICE]).read_bytes()
    assert not any(f.name.upper() == 'KOBRA.BIN' for f in fs.readdir('/PROGRAMS'))
    if service is not None:
        assert binary == Path(service).read_bytes()
    else:
        if tinycc:
            assert b'0.9.26 (x86-64' in results[2][1], results[2]
        else:
            deps.append(SDK+'INCLUDE/STDATOMIC.H')
        rule = fs.read('/KOBRA/KOBRA.D').upper()
        for key in deps:
            assert key.encode() in rule, (key, rule)
    if tinycc or service is not None:
        assert bytes.fromhex('f0 48 ff 00') in binary, 'missing lock incq (%rax)'
    print('PASS guest', compiler, '@kobra.rsp, original Kobra C at', SERVICE, len(binary), 'bytes')
    print('PASS process and thread multicast, FIFO retry, NUL payload, 120-byte boundary, dead TID cleanup')
    print('PASS read-only kobra_list, duplicate and malformed joins, 126-byte name, 30 groups, leave/reuse')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--tinycc', action='store_true', help='bootstrap TinyCC twice before building Kobra')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-kobra.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), tinycc=args.tinycc)
