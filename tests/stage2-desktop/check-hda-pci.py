#!/usr/bin/env python3
"""Exercise the native HDA PCI profiles and failed-probe rollback with byte I/O."""
import argparse
import ctypes
import mmap
from pathlib import Path
import platform
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]

# SysV arguments: PCI ID, config space, setup snapshot, class/revision, success.
# Clobber ECX as the real PCI accessors do. Verify the access width and BDF.
ENTRY = """
use64
org 0x100400000
invoke:
        app_enter
        mov     eax,ecx
        mov     r12,rsi
        mov     r13,rdx
        mov     r14d,r8d
        mov     esi,edi
        call    hda_pci_match
        mov     eax,-1
        jc      .out
        mov     eax,esi
        mov     ebx,0x8000f800
        lea     r15,[rsp+38]
        mov     word [r15],0
        call    hda_pci_profile
        lea     rdi,[rsp+32]
        mov     rbp,0x123456000
        call    hda_pci_wake
        jc      .wake_error
        call    hda_pci_apply
        mov     rbp,rsi
        mov     rdi,r13
        mov     rsi,r12
        mov     ecx,32
        rep     movsq
        ; Simulate unrelated hardware changes between setup and failure.
        xor     byte [r12+0x44],0x80
        xor     byte [r12+0x79],0x40
        xor     byte [r12+0x4e],0x10
        xor     byte [r12+0x42],0x20
        xor     byte [r12+0x48],0x04
        lea     rdi,[rsp+32]
        mov     rsi,rbp
        test    r14d,r14d
        jz      .rollback
        call    hda_pci_finish
        jmp     .count
.rollback:
        call    hda_pci_restore
        call    hda_pci_sleep
.count:
        movsx   eax,word [r15]
.out:
        app_leave
        ret
.wake_error:
        call    hda_pci_sleep
        mov     eax,-2
        jmp     .out
pcm_io_delay:
        cmp     eax,10000
        jne     .bad
        cmp     byte [r12+0x90],0
        jne     .bad
        clc
        ret
.bad:
        stc
        ret
pci_cfg_read:
        movzx   eax,cl
        mov     eax,[r12+rax]
        ret
validate:
        sub     ecx,ebx
        cmp     ecx,255
        ja      .bad
        cmp     r8d,1
        je      .ok
.bad:
        mov     word [r15],-100
        xor     ecx,ecx
.ok:
        ret
pci_cfg_read_sized:
        call    validate
        movzx   eax,byte [r12+rcx]
        and     ecx,3
        ret
pci_cfg_write_sized:
        call    validate
        mov     byte [r12+rcx],r9b
        inc     word [r15]
        and     ecx,3
        ret
"""


def source():
    api = (ROOT / 'kernel/app/api.inc').read_text()
    macros = api[api.index('macro app_enter'):api.index('end macro', api.index('macro app_leave')) + 9]
    caps = (ROOT / 'kernel/drivers/bus/pci-capabilities.inc').read_text()
    return macros + '\n' + ENTRY + caps + '\n' + (ROOT / 'kernel/drivers/audio/hda-pci.inc').read_text()


def probe(binary):
    image = binary.read_bytes()
    with mmap.mmap(-1, len(image), flags=mmap.MAP_PRIVATE | mmap.MAP_ANON,
                   prot=mmap.PROT_READ | mmap.PROT_WRITE) as mem:
        mem[:] = image
        base = ctypes.addressof(ctypes.c_char.from_buffer(mem))
        libc = ctypes.CDLL(None, use_errno=True)
        if libc.mprotect(ctypes.c_void_p(base), len(image), mmap.PROT_READ | mmap.PROT_EXEC):
            raise OSError(ctypes.get_errno(), 'mprotect HDA probe')
        invoke = ctypes.CFUNCTYPE(ctypes.c_int, ctypes.c_uint, ctypes.c_void_p, ctypes.c_void_p,
                                  ctypes.c_uint, ctypes.c_uint)(base)
        tc = {0x44: (7, 0)}
        intel = {**tc, 0x79: (8, 0)}
        cnp = {**intel, 0x48: (0x40, 0)}
        nvidia = {**tc, 0x4e: (15, 15), 0x4d: (1, 1), 0x4c: (1, 1)}
        ati = {**tc, 0x42: (7, 2)}
        for ids, profile in [
            ((0x080a8086, 0x1c208086, 0x5a988086), intel),
            ((0xa3488086, 0x9dc88086), cnp),
            ((0x026c10de, 0x0ac210de, 0x0e0c10de), nvidia),
            ((0x437b1002, 0x43831002), ati),
            ((0x26688086, 0x793b1002, 0x197715ad), tc),
            ((0x437b8086, 0xffff10de, 0xffffffff), {}),
        ]:
            for device in ids:
                for seed in (0, 0xff, 0x55):
                    original = bytearray([seed] * 256)
                    cfg = (ctypes.c_ubyte * 256).from_buffer_copy(original)
                    applied = (ctypes.c_ubyte * 256)()
                    writes = invoke(device, cfg, applied, 0x04030001, 0)
                    expected = original.copy()
                    for offset, (mask, value) in profile.items():
                        expected[offset] = (seed & ~mask) | value
                    assert bytes(applied) == expected, hex(device)
                    assert writes == 2 * sum(x != seed for x in expected), (hex(device), writes)
                    for offset, bit in ((0x44, 0x80), (0x79, 0x40), (0x4e, 0x10),
                                        (0x42, 0x20), (0x48, 4)):
                        original[offset] ^= bit
                    assert bytes(cfg) == original, hex(device)
        for device, cls in ((0x26688086, 0x040100), (0xa3481234, 0x040100),
                            (0xa3488086, 0x040101), (0x9dc88086, 0x030000)):
            cfg = (ctypes.c_ubyte * 256)()
            assert invoke(device, cfg, applied, cls << 8, 0) == -1 and not any(cfg)
        for device in (0xa3488086, 0x9dc88086):
            for cls in (0x040100, 0x040380, 0x040300):
                for outcome in ('success', 'rollback', 'timeout', 'lost-bar'):
                    cfg = (ctypes.c_ubyte * 256)()
                    cfg[6], cfg[0x34], cfg[0x50] = 0x10, 0x50, 1
                    cfg[0x54], cfg[0x55] = 0x83, 0x81
                    cfg[0x44], cfg[0x48], cfg[0x79] = 7, 0x42, 8
                    cfg[0x90] = outcome == 'timeout'
                    if outcome != 'lost-bar':
                        cfg[0x10:0x18] = (0x123456004).to_bytes(8, 'little')
                    original = bytes(cfg)
                    ok = outcome == 'success'
                    writes = invoke(device, cfg, applied, (cls << 8) | 0x11, ok)
                    if outcome in ('timeout', 'lost-bar'):
                        assert writes == -2 and bytes(cfg) == original, outcome
                        continue
                    assert writes == (5 if ok else 8), (outcome, writes)
                    assert (applied[0x54], applied[0x55], applied[0x48]) == (0x80, 0x81, 2)
                    assert cfg[0x48] == 0x46 and cfg[0x55] == 0x81
                    assert cfg[0x54] == (0x80 if ok else 0x83)
                    assert cfg[0x44] == (0x80 if ok else 0x87)
                    assert cfg[0x79] == (0x40 if ok else 0x48)
    print('PASS HDA PCI profiles, Cannon Point class, D0, BAR, clock gating and masked rollback')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('assembler', type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-hda-pci.') as tmp:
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
