#!/usr/bin/env python3
"""Host probe for the kernel EHCI QH/qTD builder and BOT transfer paths."""
import argparse
import ctypes
import mmap
from pathlib import Path
import platform
import struct
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
USB = ROOT / 'kernel/drivers/usb'
DMA = 0x12800000
DATA1 = 1 << 31

# Keep code and data in one flat binary to preserve RIP-relative references.
# The first page is executable, all DMA and fixture pages are writable.
ENTRY = """
org 0x100400000
dd invoke-$$, ehci_hosts-$$, ehci_bot+usb12_toggle-$$, ehci_hosts+ehci_failed-$$, fixture-$$
invoke:
        input_enter
        lea rbp,[ehci_bot]
        mov dword [rbp+usb_bot_pipes+USB_BULK_DCI],4       ; OUT 2
        mov dword [rbp+usb_bot_pipes+USB_BULK_PIPE_SIZE+USB_BULK_DCI],7 ; IN 3
        mov dword [rbp+usb_bot_interface],5
        lea rax,[ehci_hosts]
        mov [rbp+usb12_host],rax
        mov dword [rax+ehci_dma],0x12800000
        mov dword [rbp+usb12_addr],9
        cmp edi,1
        je .bulk
        cmp edi,2
        je .clear
        cmp edi,3
        je .reset
        call ehci_control
        jmp .done
.bulk:
        mov rcx,rsi
        call ehci_bulk
        jmp .done
.clear:
        call usb12_clear_halt
        jmp .done
.reset:
        call usb12_reset_recovery
.done:
        mov [returned_residue],ecx
        input_leave
        ret

; Record the queue as submitted. Return the simulated controller's
; residual byte count, next toggle, and completion code.
ehci_execute:
        lea rax,[r15+ehci_qh]
        sub rdi,rax
        mov [last_td],edi
        mov eax,[r15+ehci_qh+24]
        mov [initial_toggle],eax
        mov eax,[completion_token]
        mov [r15+ehci_qh+24],eax
        mov ecx,[submission_count]
        cmp ecx,3
        jae .overflow
        lea rax,[requests]
        mov rdx,[r15+ehci_setup]
        mov [rax+rcx*8],rdx
        inc dword [submission_count]
        mov ecx,[residue]
        mov eax,[result]
        ret
.overflow:
        mov eax,-99
        ret
"""

FIXTURE = """
fixture:
result           dd 0
residue          dd 0
completion_token dd 0
submission_count dd 0
returned_residue dd 0
last_td          dd 0
initial_toggle   dd 0
requests         dq 3 dup 0
"""


def source():
    api = (ROOT / 'kernel/input/api.inc').read_text()
    macros = api[api.index('macro input_enter'):api.index('end macro', api.index('macro input_leave')) + len('end macro')]
    bot = (USB / 'mass-storage-bot.inc').read_text()
    transfer = (USB / 'ehci-transfer.inc').read_text()
    # Replace only the MMIO polling routine. Use the actual kernel layouts,
    # calling convention and all callers, including reset recovery.
    return '\n'.join([
        'use64', 'EHCI_HOST_LIMIT = 2', 'EHCI_PORT_LIMIT = 32', macros,
        (USB / 'xhci-bulk.inc').read_text().split('xhci_bulk_find:')[0],
        (USB / 'xhci-control.inc').read_text().split('xhci_get_descriptor:')[0],
        bot[bot.index('virtual at 0\nusb_bot_rings'):bot.index('USB_BOT_GET_MAX_LUN')],
        ENTRY, (USB / 'usb12-bot.inc').read_text().split('usb12_enumerate:')[0],
        'ohci_control: ud2', 'uhci_control: ud2', transfer[:transfer.index('ehci_execute:')],
        transfer[transfer.index('ehci_control:'):],
        'assert $-$$ <= 4096', (USB / 'ehci-data.inc').read_text(), FIXTURE,
    ])


def probe(binary):
    image = binary.read_bytes()
    entry, qh, toggle, failed, fixture = struct.unpack_from('<5I', image)
    assert qh == 4096 and entry < qh
    mem = mmap.mmap(-1, len(image), flags=mmap.MAP_PRIVATE | mmap.MAP_ANON,
                    prot=mmap.PROT_READ | mmap.PROT_WRITE)
    mem[:len(image)] = image
    base = ctypes.addressof(ctypes.c_char.from_buffer(mem))
    libc = ctypes.CDLL(None, use_errno=True)
    if libc.mprotect(ctypes.c_void_p(base), qh, mmap.PROT_READ | mmap.PROT_EXEC):
        raise OSError(ctypes.get_errno(), 'mprotect EHCI probe code')
    invoke = ctypes.CFUNCTYPE(ctypes.c_int, ctypes.c_uint, ctypes.c_void_p,
                              ctypes.c_uint, ctypes.c_uint64, ctypes.c_uint)(base + entry)
    data = ctypes.create_string_buffer(4096)
    buf = qh + 4096

    def run(kind, setup=0, length=0, direction=0, result=0, residue=0, token=0,
            expected=0, calls=1, start_toggle=0):
        # Poison stale descriptors to ensure the builder clears unused fields.
        mem[qh:qh+320] = b'\xaa' * 320
        struct.pack_into('<iIII', mem, fixture, result, residue, token, 0)
        status = invoke(kind, data, length, setup, direction)
        count, remaining, last, initial = struct.unpack_from('<4I', mem, fixture + 12)
        assert (status, count) == (expected, calls), (kind, status, count)
        if calls:
            assert last == (192 if kind == 1 else 256), last
            assert initial == start_toggle, (kind, initial, start_toggle)
        if kind == 1 and not status:
            assert remaining == residue

    def descriptor(offset, *words):
        got = struct.unpack_from('<16I', mem, qh + offset)
        assert got == words + (0,) * (16 - len(words)), (offset, got, words)

    def toggles():
        return struct.unpack_from('<II', mem, toggle)

    def requests(count):
        return struct.unpack_from(f'<{count}Q', mem, fixture + 28)

    # GET_DESCRIPTOR including the short-packet alternate path to status.
    setup = 0x0012000001000680
    run(0, setup)
    assert requests(1) == (setup,)
    descriptor(0, DMA | 2, 0x4040e009, 1 << 30, 0, DMA + 128, 1)
    descriptor(128, DMA + 192, 1, 0x80e80, DMA + 320)
    descriptor(192, DMA + 256, DMA + 256, 0x80120d80, DMA + 4096)
    descriptor(256, 1, 1, 0x80000c80)
    run(0, setup, residue=1, expected=-1)
    run(0, 0x00000900)  # SET_CONFIGURATION has no data stage
    descriptor(128, DMA + 256, 1, 0x80e80, DMA + 320)
    descriptor(192)
    descriptor(256, 1, 1, 0x80000d80)
    run(0, 4096 << 48 | 0x680)
    descriptor(192, DMA + 256, DMA + 256, 0x90000d80, DMA + 4096)
    run(0, 4097 << 48 | 0x680, expected=-1, calls=0)

    # OUT and IN have independent DATA toggles. A short IN must not
    # overwrite the caller's buffer past its actual received length.
    pattern = bytes(range(256)) * 16
    data.raw = pattern
    run(1, length=4096, token=DATA1 | 0x100)
    descriptor(0, DMA | 2, 0x4200a209, 1 << 30, 0, DMA + 192, 1, DATA1 | 0x100)
    descriptor(192, 1, 1, 0x10000c80, DMA + 4096)
    assert mem[buf:buf+4096] == pattern and toggles() == (DATA1, 0)
    data.raw = b'\xa5' * 4096
    run(1, direction=1, length=512, residue=13, token=DATA1)
    descriptor(0, DMA | 2, 0x4200a309, 1 << 30, 0, DMA + 192, 1, DATA1)
    descriptor(192, 1, 1, 0x02000d80, DMA + 4096)
    assert data.raw == pattern[:499] + b'\xa5' * (4096 - 499)
    assert toggles() == (DATA1, DATA1)
    before = data.raw
    run(1, direction=1, length=512, result=-2, expected=-2, start_toggle=DATA1)
    assert data.raw == before and toggles() == (DATA1, DATA1)
    run(1, direction=1, length=12, residue=13, expected=-1, start_toggle=DATA1)
    assert toggles() == (DATA1, DATA1)
    run(1, length=4097, expected=-1, calls=0)
    assert data.raw == before
    run(1, length=31, residue=5, start_toggle=DATA1)
    assert toggles() == (0, DATA1)

    # Endpoint CLEAR_FEATURE must reset only the addressed direction,
    # and only after success. BOT recovery resets interface 5 first.
    clear_in, clear_out = 0x8300000102, 0x0200000102
    run(1, length=31, token=DATA1)
    run(2, 1, result=-2, expected=-2)
    assert requests(1) == (clear_in,) and toggles() == (DATA1, DATA1)
    run(2, 1)
    assert requests(1) == (clear_in,) and toggles() == (DATA1, 0)
    run(1, direction=1, length=13, token=DATA1)
    run(3, result=-2, expected=-2)
    assert requests(1) == (0x050000ff21,) and toggles() == (DATA1, DATA1)
    run(3, calls=3)
    assert requests(3) == (0x050000ff21, clear_in, clear_out)
    assert toggles() == (0, 0)
    mem[failed] = 1
    run(0, setup, expected=-1, calls=0)
    run(1, length=512, expected=-1, calls=0)
    mem.close()
    print('PASS: EHCI control, bulk QH/qTDs, residuals, toggles, STALL, clear halt and BOT reset')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('assembler', type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ehci-host.') as tmp:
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
