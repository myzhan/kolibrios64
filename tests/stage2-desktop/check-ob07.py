#!/usr/bin/env python3
"""Compile and run Oberon-07 programs and bootstrap the K64 compiler twice."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import sys
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
SDK = '/KOLIBRIOS/DEVELOP/OBERON07/'
SEED = '/PROGRAMS/OB07.BIN'
SOURCE = SDK+'source/Compiler.ob07'
HELLO = SDK+'samples/Hello.ob07'
MEMORY = SDK+'samples/Memory.ob07'
# Oberon emits the output basename for diagnostics. Separate directories
# let both stages use the same basename while the previous compiler runs.
FIRST, SECOND = '/stage1/compiler.bin', '/stage2/compiler.bin'


def compile_args(source, output):
    return f'{source} kos64exe -out {output} -stk 4'


# Return the one-based number of a failed command. Keep compiler
# diagnostics and the samples visible together on the final screen.
JOBS = (
    (SEED, compile_args(HELLO, '/a.bin'), 0),
    ('/a.bin', 'seed', 0),
    (SDK+'COMPILER.KEX', compile_args(SOURCE, FIRST), 0),
    (FIRST, compile_args(SOURCE, SECOND), 0),
    (SECOND, compile_args(HELLO, '/stage2/a.bin'), 0),
    (SECOND, compile_args(MEMORY, '/mem.bin'), 0),
    (SECOND, compile_args(SDK+'samples/Units.ob07', '/units.bin'), 0),
    (SECOND, compile_args(SDK+'samples/More.ob07', '/more.bin'), 0),
    (SECOND, compile_args(SDK+'FB2/Book.ob07', '/book.bin')+' -upper', 0),
    (SECOND, compile_args('/ObFile.ob07', '/obfile.bin'), 0),
    (SECOND, compile_args('/Broken.ob07', '/stage2/a.bin'), 1),
    ('/stage2/a.bin', '"two words" "" tail', 0),
    ('/mem.bin', '', 0),
    ('/units.bin', '', 0),
    ('/more.bin', '', 0),
    ('/obfile.bin', '', 0),
)


def assemble(work):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    fasm = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    runtime = ROOT / 'user/common/console.inc'
    lines = [f"""use64
org 0x100400000
        db 'K64APP01'
        dd 24, start-0x100400000
        dq 0
include '{runtime}'
start:
        xor r12d,r12d
"""]
    for i, (exe, args, status) in enumerate(JOBS):
        lines.append(f"""        jmp next{i}
exe{i}  db '{exe}',0
args{i} db '{args}',0
next{i}:
        inc r12d
        lea rsi,[exe{i}]
        lea rdx,[args{i}]
        mov edi,PROC_SPAWN_FOREGROUND
        mov eax,SYS_PROCESS
        syscall
        test rax,rax
        js fail
        mov rsi,rax
        mov edi,PROC_WAIT_BLOCK
        mov eax,SYS_PROCESS
        syscall
        test rax,rax
        jnz fail
        cmp rdx,{status}
        jne fail
""")
    lines.append("""        xor edi,edi
        jmp done
fail:
        mov edi,r12d
done:
        xor eax,eax
        syscall
""")
    src = work/'batch.asm'
    out = work/'batch.bin'
    src.write_text(''.join(lines))
    subprocess.run([fasm, "-iInclude 'fasm2.inc'", src, out], check=True,
                   env=dict(os.environ, INCLUDE=str(fork/'include')))
    return out


def wait_result(ui):
    # Fail immediately on a nonzero batch exit without waiting for the
    # timeout reserved for two full compiler builds under TCG.
    runtime = setup['RUNTIME']
    labels = [runtime['glyph_line'](f'[Program exited] Status {status:<2}',
                                     bytes.fromhex('e9edf2'), bytes.fromhex('10171f'))
              for status in range(len(JOBS)+1)]
    size = len(labels[0])//16

    def result(frame):
        for x, y in ((204, 234), (332, 354), (332, 350)):
            for row in range(17):
                start = ((y+16*row)*1024+x)*3
                if frame[start:start+size] != labels[0][:size]:
                    continue
                text = b''.join(frame[i:i+size] for i in range(start, start+3072*16, 3072))
                if text in labels:
                    status = labels.index(text)
                    if status:
                        raise AssertionError(f'Oberon step {status} failed {JOBS[status-1]}')
                    return True
        return False

    ui.wait('Oberon self-hosting compiler', result, timeout=210)


def check(work, bin_dir):
    subprocess.run([sys.executable, '-B', ROOT/'tools/gen-fb2-sdk.py', '--check'], check=True)
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', SEED,
                                      SDK+'COMPILER.KEX')}
    manifest.update((p, f) for p, f in files.items() if p.upper().startswith(
        (SDK+'SOURCE', SDK+'LIB', SDK+'SAMPLES', SDK+'FB2')))
    manifest['/BATCH.BIN'] = assemble(work)
    damaged = work/'Broken.ob07'
    damaged.write_text('MODULE Broken;\nBEGIN Unknown := 1\nEND Broken.\n')
    manifest['/BROKEN.OB07'] = damaged
    manifest['/OBFILE.OB07'] = HERE/'ob07-file.ob07'
    for stage in ('STAGE1', 'STAGE2'):
        manifest['/'+stage+'/KEEP'] = damaged
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work/'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk, timeout=6)
        run('term --exec /batch.bin')
        wait_result(ui)
        line('  error  (48) (2:7) undeclared identifier')
        line('  file:  /Broken.ob07')
        line('Hello from Oberon-07!')
        line('0 = /stage2/a.bin')
        line('1 = two words')
        line('2 = ')
        line('3 = tail')
        line('Oberon heap sum = 8390656')
        line('123 2.00')
        line('Calendar and vector OK')
        line('File i386 records OK')
    fs = ktcc['Fat32'](disk.read_bytes(), long_names=True)

    def image(name):
        data = fs.read(name)
        assert struct.unpack_from('<8sIIQ', data) == (b'K64APP01', 24, 32, 1), name
        offset, count = struct.unpack_from('<II', data, 24)
        assert 64 <= offset <= len(data) and offset % 16 == 0 and offset+count == len(data)
        return data

    first = image(FIRST)
    assert first == image(SECOND) == image(SEED) == image(SDK+'COMPILER.KEX')
    print('PASS two byte-identical guest builds of the Oberon-07 compiler', len(first))
    assert image('/A.BIN') == image('/STAGE2/A.BIN')
    assert fs.read('/BROKEN.OB07') == damaged.read_bytes()
    expected = struct.pack('<iBBiBBiBBiiB', 27,0,1,-129,128,0,-2147483648,255,1,2147483647,-1,165)
    assert fs.read('/OBFILE.DAT') == expected
    print('PASS Oberon-07 32-bit integer, byte and boolean file compatibility')
    image('/BOOK.BIN')
    print('PASS guest compiler builds the FB2 XML modules and Book client')
    for name in ('/MEM.BIN', '/UNITS.BIN', '/MORE.BIN', '/OBFILE.BIN'):
        image(name)
    assert all(e.name.upper() != 'OB07UNIT' for e in fs.root())
    print('PASS typed files, math, calendar and vector modules')
    print('PASS sample rebuild, diagnostic position, output preservation, arguments and heap reuse')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ob07.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
