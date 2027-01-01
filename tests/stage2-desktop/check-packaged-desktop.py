#!/usr/bin/env python3
"""Drive the desktop through QEMU using the packaged release image."""
import argparse
from pathlib import Path
import runpy
import shutil
import subprocess
import sys
from types import SimpleNamespace

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
runner = runpy.run_path(str(ROOT / 'tools/run-qemu-debug.py'))


def check_compiler(art, commands):
    runtime = runpy.run_path(str(HERE / 'check-runtime.py'))
    runtime['wait_foundation'](art)
    asset = (ROOT / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    runtime['wait_classic_desktop'](art, 'runtime-initial.ppm', asset)
    ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
    ui, run, line, _ = ktcc['compiler_session'](art)
    for cmd, marker in commands:
        run(cmd)
        line(marker)
        line('[Program exited] Status 0')
        ui.key('esc')
        print('PASS', marker)


KTCC_MBEDTLS = (
    ('tcc /kolibrios/develop/tcc/mbedtls/gen_random_ctr_drbg.c -lmbedtls -o /r.bin',
     'TCC: /r.bin'),
    ('tcc /kolibrios/develop/tcc/mbedtls/ssl_client1.c -lmbedtls -lnetwork -o /s.bin',
     'TCC: /s.bin'),
    ('term --exec /kolibrios/develop/tcc/mbedtls/tlsloop.bin', 'Hello from client'),
    ('tcc /kolibrios/develop/tcc/mbedtls/tlsloop.c -lmbedtls -o /tls.bin', 'TCC: /tls.bin'),
    ('term --exec /tls.bin', 'Hello from server'))


# Check both installed entry points using the same release-image console
# session as KTCC. Object reports are compared in check-epep.py.
EPEP_HELP = 'Inspect i386 and AMD64 COFF, BigObj, PE32 and PE32+.'
EPEP_COMMANDS = (
    ('epep --help', EPEP_HELP),
    ('term --exec /sys/develop/epep --help', EPEP_HELP),
)

AVRA_COMMANDS = (
    ('avra --version', 'AVRA: advanced AVR macro assembler Version 1.3.0'),
    ('term --exec /sys/develop/avra --help', 'The AVR Studio object file is written to input.obj.'),
)

KTCC_MODULE = (
    ('tcc -shared -o /counter.k64 /kolibrios/develop/tcc/module/counter.c -lunicode',
     'TCC: /counter.k64'),
    ('tcc /kolibrios/develop/tcc/module/client.c /counter.def -o /counter.bin',
     'TCC: /counter.bin'),
    ('term --exec /counter.bin', 'Counted 7 Unicode characters'),
    ('tcc -run /kolibrios/develop/tcc/module/dynamic.c', 'Dynamic counter reloaded OK'),
    ('tcc /kolibrios/develop/tcc/libtcc_test.c -ltcc -o /libtest.bin', 'TCC: /libtest.bin'),
    ('term --exec /libtest.bin', 'add(32, 64) = 96'))

# Exercise the shipped unit search paths and the settings fallback on the
# actual RAM disk, without staging compiler files in a private test volume.
PASCAL = '/kolibrios/develop/xdpascal/'
X64 = 'term --exec '+PASCAL+'native/x64.kex '+PASCAL+'projects2025/'
PASCAL_PROGRAMS = (
    (X64+'ini_file_read.pas /ini.kex', 'Complete. Code size:'),
    ('term --exec /ini.kex', 'MouseSpeed = "4"'),
    (X64+'spiralmat.pas /matrix.kex', 'Complete. Code size:'),
    ('term --exec /matrix.kex', '  15  24  25  20   7'),
)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    parser.add_argument('--bin-dir', type=Path, required=True)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument('--keypanel', action='store_true', help='mix screen keyboard and USB input over an editor')
    mode.add_argument('--resize', action='store_true', help='exercise live VirtIO display resizing over RFB')
    mode.add_argument('--ktcc-module', action='store_true', help='launch EPEP and AVRA, then build and run the packaged C module sample')
    mode.add_argument('--ktcc-mbedtls', action='store_true', help='rebuild and run the packaged TLS demo')
    mode.add_argument('--pascal', action='store_true', help='compile and run the installed XD Pascal examples')
    parser.add_argument('--ramdisk', type=Path, help='use development files instead of a packaged disk')
    args = parser.parse_args()
    art = args.art_dir.resolve()
    art.mkdir(parents=True, exist_ok=True)
    for filename in ('serial.log', 'monitor.sock', 'vnc.sock'):
        (art / filename).unlink(missing_ok=True)
    if args.ramdisk:
        # Present staged files directly through QEMU's virtual FAT drive.
        esp = Path(runner['make_esp'](str(art), args.bin_dir))
        shutil.copyfile(args.ramdisk, esp/'EFI/RAMDISK.IMG')
        drive = f'file=fat:rw:{esp},format=raw'
    else:
        image = args.bin_dir.resolve() / 'KolibriOS64.img'
        drive = f'file={image},format=raw,snapshot=on'
    # A packaged EFI disk may be supplied without a separate RAM image.
    memory = runner['desktop_memory_mib'](args.ramdisk.stat().st_size) if args.ramdisk else 256
    config = SimpleNamespace(qemu='qemu-system-x86_64', mem=256 if args.resize else memory, cpu='qemu64,+popcnt',
                             desktop=True, display='none', disk=None)
    if args.ktcc_mbedtls:
        config.cpu += ',+rdrand'
    if args.ktcc_module or args.ktcc_mbedtls or args.pascal:
        config.smp = 2
        config.mem = 256
    command = runner['qemu_argv'](config, str(art), None, boot_drive=drive)
    script = 'check-keypanel.py' if args.keypanel else 'check-runtime.py'
    check = [sys.executable, '-u', str(HERE / script), str(art)]
    if args.resize:
        vnc = art/'vnc.sock'
        command.extend(('-vnc', f'unix:{vnc}'))
        check.extend(('--vnc-socket', str(vnc)))
    with (art / 'qemu.log').open('w') as log:
        machine = subprocess.Popen(command, cwd=art, stdout=log, stderr=subprocess.STDOUT)
        try:
            if args.ktcc_module:
                check_compiler(art, EPEP_COMMANDS + AVRA_COMMANDS + KTCC_MODULE)
            elif args.ktcc_mbedtls:
                check_compiler(art, KTCC_MBEDTLS)
            elif args.pascal:
                check_compiler(art, PASCAL_PROGRAMS)
            else:
                subprocess.run(check, check=True, timeout=180)
        finally:
            if machine.poll() is None:
                machine.terminate()
            machine.wait(timeout=10)


if __name__ == '__main__':
    main()
