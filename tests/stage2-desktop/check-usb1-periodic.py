#!/usr/bin/env python3
"""Run the real USB 1.x periodic builders and OHCI completion walker in RAM."""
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
DMA = 0x30800000


def source():
    api = (ROOT / 'kernel/input/api.inc').read_text()
    macros = api[api.index('macro input_enter'):api.index('end macro', api.index('macro input_leave')) + 9]
    return '\n'.join([
        'use64', macros, 'UHCI_HOST_LIMIT=1', 'OHCI_HOST_LIMIT=1', 'UHCI_PORT_LIMIT=1',
        'OHCI_PORT_LIMIT=1', 'USB_BOT_DEVICE_BYTES=16',
        (USB/'ohci.inc').read_text().split("include 'ohci-transfer.inc'")[0],
        """
        dd initialize-$$,drain-$$,uhci_hosts-$$,ohci_hosts-$$,registers-$$
        dd uhci_periodic,ohci_periodic,uhci_qh,ohci_td,ohci_failed
        dd USB1_INTR_BYTES,USB1_INTR_TD,OHCI_INTR_DONE,USB1_PERIOD_SLOTS
initialize:
        input_enter
        lea r13,[uhci_hosts]
        lea rbp,[ohci_hosts]
        mov [r13+uhci_dma],edi
        mov [rbp+ohci_dma],edi
        lea rax,[registers]
        mov [rbp+ohci_regs],rax
        call uhci_periodic_init
        call ohci_periodic_init
        input_leave
        ret
drain:
        lea rsi,[ohci_hosts]
        jmp ohci_drain_done
        """,
        (USB/'usb1-keyboard.inc').read_text().split('usb1_keyboard_bind:')[0],
        (USB/'ohci-periodic.inc').read_text().split('ohci_keyboard_arm:')[0],
        'assert $-$$ <= 4096', (USB/'uhci-data.inc').read_text(),
        (USB/'ohci-data.inc').read_text(), 'registers: db 256 dup 0'])


def probe(binary):
    image = binary.read_bytes()
    (init, drain, uh, oh, regs, uq, oq, async_qh, sync, failed, stride, td,
     done, slots) = struct.unpack_from('<14I', image)
    with mmap.mmap(-1, len(image), flags=mmap.MAP_PRIVATE | mmap.MAP_ANON,
                   prot=mmap.PROT_READ | mmap.PROT_WRITE) as mem:
        mem[:] = image
        base = ctypes.addressof(ctypes.c_char.from_buffer(mem))
        assert uh == 4096
        if ctypes.CDLL(None, use_errno=True).mprotect(ctypes.c_void_p(base), uh,
                                                       mmap.PROT_READ | mmap.PROT_EXEC):
            raise OSError(ctypes.get_errno(), 'mprotect USB probe')
        ctypes.CFUNCTYPE(None, ctypes.c_uint)(base+init)(DMA)
        reap = ctypes.CFUNCTYPE(ctypes.c_int)(base+drain)

        def read(at):
            return struct.unpack_from('<I', mem, at)[0]

        def write(at, value):
            struct.pack_into('<I', mem, at, value)

        for host, queue, frames in ((uh, uq, 1024), (oh, oq, 32)):
            visits = [0]*6
            for frame in range(frames):
                ptr = read(host+4*frame)
                end = DMA+async_qh+2 if host == uh else 0
                seen = set()
                while ptr != end:
                    offset = ptr-DMA-(2 if host == uh else 0)
                    index, extra = divmod(offset-queue, stride)
                    assert extra == 0 and 0 <= index < 6*slots and index not in seen
                    seen.add(index)
                    visits[index//slots] += 1
                    if host == uh:
                        assert read(host+offset+4) == 1
                        ptr = read(host+offset)
                    else:
                        assert read(host+offset) == 0x4000
                        ptr = read(host+offset+12)
            assert visits == [frames*slots//(1 << level) for level in range(6)]

        # Simulate one interrupt completion on either side of the shared
        # asynchronous TD. Then check periodic-only and invalid completions.
        first, last = oq+td, oq+td+(6*slots-1)*stride
        for chain, expected in [([first,sync,last],1), ([last,first],0), ([sync],1)]:
            write(regs+12, 2)
            write(oh+132, DMA+chain[0]+1)
            for i, offset in enumerate(chain):
                write(oh+offset+8, DMA+chain[i+1] if i+1<len(chain) else 0)
            assert reap() == expected and read(oh+132) == 0
            for offset in (first,last):
                assert mem[oh+offset-td+done] == int(offset in chain)
                mem[oh+offset-td+done] = 0
        for head, link in ((first, first), (sync, sync), (last+stride, 0), (first+16, 0)):
            mem[oh+failed] = 0
            write(regs+4, 0xb4)
            write(oh+132, DMA+head)
            if link:
                write(oh+head+8, DMA+link)
            assert reap() == -1 and mem[oh+failed] == 1 and read(regs+4) == 0
    print('PASS UHCI/OHCI frame intervals, mixed DoneHead, invalid and cyclic completions')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('assembler', type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-usb1-') as tmp:
        src, binary = Path(tmp)/'probe.asm', Path(tmp)/'probe.bin'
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
