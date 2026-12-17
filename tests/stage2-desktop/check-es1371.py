#!/usr/bin/env python3
"""Exercise AudioPCI converter and codec initialization against a port model."""
import argparse
import ctypes
import mmap
from pathlib import Path
import platform
import struct
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
AUDIO = ROOT / 'kernel/drivers/audio'
# The model logs every register write. Force the DAC2 integer read to return
# a nonzero low byte, which must survive the update. Simulate the separate
# codec interlock's zero-to-safe transition on its first two reads.
MODEL = """
use64
org 0x100400000
invoke:
        app_enter
        mov     r15,rdi
        cmp     byte [r15+17],0
        jne     .play
        mov     ecx,esi
        call    es1371_codec_init
        jmp     .out
.play:
        call    es137x_start
        test    eax,eax
        jnz     .out
        mov     qword [r15+48],13
        call    es137x_stop
.out:
        app_leave
        ret

es137x_id equ r15
es137x_control equ r15+4
es137x_status equ r15+32
es137x_ring equ r15+40
es137x_owner equ r15+48
FS_EIO = -9

macro es_out offset
        local overflow
        mov     edx,[r15+8]
        cmp     edx,480
        jae     overflow
        mov     dword [r15+rdx*8+64],offset
        mov     [r15+rdx*8+68],eax
        inc     dword [r15+8]
        if offset = ES_SRC
                mov     [r15+12],eax
                mov     byte [r15+16],0
        end if
overflow:
end macro

macro es_in offset
        local done, normal, stuck
        if offset = ES_SRC
                mov     eax,[r15+12]
                cmp     byte [r15+24],2
                je      stuck
                test    eax,0x10000
                jz      normal
                test    eax,0xfe000000
                jz      @f
                cmp     byte [r15+24],1
                je      stuck
                or      eax,0xa5
                jmp     done
        @@:
                inc     byte [r15+16]
                cmp     byte [r15+16],1
                je      normal
                cmp     byte [r15+24],3
                jne     done
        normal:
                and     eax,0x780000
                jmp     done
        stuck:
                mov     eax,0x800000
        done:
        else if offset = ES_STATUS
                inc     dword [r15+60]
                xor     eax,eax
        else if offset = ES_CODEC
                mov     eax,0x80001234
                cmp     byte [r15+24],4
                jne     @f
                mov     eax,0x80000000
        @@:
        else
                xor     eax,eax
        end if
end macro

pcm_io_delay:
        add     [r15+28],eax
        clc
        ret
"""


def source():
    api = (ROOT / 'kernel/app/api.inc').read_text()
    macros = api[api.index('macro app_enter'):api.index('end macro', api.index('macro app_leave')) + 9]
    driver = (AUDIO / 'es137x.inc').read_text()
    registers = driver.split('macro es_in')[0]
    playback = driver[driver.index('es137x_start:'):driver.index('es137x_write:')]
    codec = (AUDIO / 'es137x-codec.inc').read_text()
    return '\n'.join((macros, MODEL, registers, playback, codec.split('es1370_codec_init:')[0],
                      codec[codec.index('es1371_codec_init:'):]))


def probe(binary):
    image = binary.read_bytes()
    with mmap.mmap(-1, len(image), flags=mmap.MAP_PRIVATE | mmap.MAP_ANON,
                   prot=mmap.PROT_READ | mmap.PROT_WRITE) as mem:
        mem[:] = image
        base = ctypes.addressof(ctypes.c_char.from_buffer(mem))
        libc = ctypes.CDLL(None, use_errno=True)
        if libc.mprotect(ctypes.c_void_p(base), len(image), mmap.PROT_READ | mmap.PROT_EXEC):
            raise OSError(ctypes.get_errno(), 'mprotect AudioPCI probe')
        invoke = ctypes.CFUNCTYPE(ctypes.c_int, ctypes.c_void_p, ctypes.c_uint)(base)

        def run(chip, rev, reset, fault=0):
            data = ctypes.create_string_buffer(4096)
            struct.pack_into('<I', data, 0, chip)
            struct.pack_into('<I', data, 24, fault)
            result = invoke(data, rev)
            assert result == int(bool(fault)), (chip, rev, fault, result)
            count, = struct.unpack_from('<I', data, 8)
            assert count < 480
            writes = list(struct.iter_unpack('<II', data.raw[64:64 + count * 8]))
            assert struct.unpack_from('<I', data, 28)[0] == (42000 if reset else 2000)
            assert [(o, v) for o, v in writes if o == 4] == ([(4, 1 << 29)] if reset else [])
            if not fault:
                status = (1 << 29) if reset else 0
                # Reuse the chip setup, including the real RESET# shadow.
                data[17] = 1
                struct.pack_into('<I', data, 40, 0x1008000)
                for failed in (0, 0, 1):
                    struct.pack_into('<I', data, 8, 0)
                    struct.pack_into('<I', data, 60, 0)
                    data[24] = failed
                    assert invoke(data, rev) == (-9 if failed else 0)
                    size, = struct.unpack_from('<I', data, 8)
                    events = list(struct.iter_unpack('<II', data.raw[64:64 + size * 8]))
                    assert events[0] == (0, 0)
                    assert events[-3:] == [(0, 0), (0x20, 0), (4, status)]
                    assert struct.unpack_from('<Q', data, 48)[0] == 0
                    assert struct.unpack_from('<I', data, 60)[0] == (1 if failed else 2)
                    if failed:
                        assert (0, 0x20) not in events and not any(o == 0x38 for o, _ in events)
                    else:
                        assert [v for o, v in events if o == 16] == [
                            0x100000, 0xea110000, 0xea100000, 0xeb1040a5, 0xef100000, 0]
                        assert events[-10:-3] == [(12, 12), (0x38, 0x1008000), (0x3c, 4095),
                                                  (0x28, 4095), (0x20, 0x10000c), (4, status), (0, 32)]
            return [v for o, v in writes if o == 16], [v for o, v in writes if o == 20]

        for chip, rev, reset in [(0x13711274, 6, False), (0x13711274, 7, True),
                                 (0x13711274, 8, True), (0x13711274, 9, False),
                                 (0x58801274, 1, True), (0x89381102, 1, False)]:
            src, codec = run(chip, rev, reset)
            assert src[0] == 0x400000
            assert src[1:129] == [(i << 25) | 0x1400000 for i in range(128)]
            freeze = src.index(0x500000)
            assert src[freeze:freeze+7] == [
                0x500000, 0xea510000, 0xea500000, 0xeb5040a5, 0xef500000, 0x400000, 0]
            assert all(v in src[129:freeze] for v in (0xf7400000, 0xe7400000, 0xfd401000, 0xff401000))
            extra = 1 << 26 if chip == 0x89381102 else 0
            assert codec == [v | extra for v in (0, 0x260000, 0x20000, 0x180808, 0xfc0000, 0xfe0000)]
        src, codec = run(0x13711274, 7, True, 1)
        assert src[-3:] == [0xea510000, 0xea500000, 0x400000] and not codec
        assert run(0x58801274, 1, True, 2) == ([], [])
        src, codec = run(0x89381102, 1, False, 3)
        assert src[-1] == 0 and not codec
        run(0x13711274, 6, False, 4)
    print('PASS ES1371/1373, CT5880, EV1938 reset gates, DAC2 SRC interlock, AC97, stream restart, timeout cleanup')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('assembler', type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-es1371.') as tmp:
        src, binary = Path(tmp) / 'probe.asm', Path(tmp) / 'probe.bin'
        src.write_text(source())
        subprocess.run([args.assembler.resolve(), "-iInclude 'fasm2.inc'", src, binary],
                       cwd=ROOT, check=True)
        if platform.machine() == 'x86_64':
            probe(binary)
        elif platform.system() == 'Darwin':
            # Rosetta must run the code, even when the test runner is ARM.
            subprocess.run(['arch', '-x86_64', '/usr/bin/python3', '-c',
                            'import runpy,sys,pathlib; runpy.run_path(sys.argv[1])["probe"](pathlib.Path(sys.argv[2]))',
                            __file__, binary], check=True)
        else:
            raise RuntimeError('this probe requires an x86-64 host or Rosetta')
