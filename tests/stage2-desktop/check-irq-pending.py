#!/usr/bin/env python3
"""Exercise timer requests queued before two LAPIC self-test transitions."""

import argparse
from pathlib import Path
import runpy
import tempfile
import time

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
RAMDISK = HW['REPO'] / 'build/fs-v1/disk-desktop.img'
SELFTEST = 'irq/selftest.inc'
MASKED_WINDOW = '        ; ---------------- leg 4: masked window, then resume ----------------\n'
MISSING_EOI = '        ; ---------------- leg 5: no EOI blocks the second tick ----------------\n'


def latch_request(stage, anchor, failure):
    # IF is still clear. Arm the real LAPIC timer and confirm its vector is
    # pending before masking it, which leaves a request from the prior phase.
    code = f"""        lapic_write rsi, IRQ_LAPIC_LVT_TIMER, IRQ_VEC_TIMER or IRQ_LVT_PERIODIC
        lapic_write rsi, IRQ_LAPIC_INIT_COUNT, r14d
        mov     r9d, IRQ_WAIT_SPIN
.fixture_{stage}_wait:
        lapic_read eax,rsi,IRQ_LAPIC_IRR + ((IRQ_VEC_TIMER shr 5) * 16)
        test    eax,1 shl (IRQ_VEC_TIMER and 31)
        jnz     .fixture_{stage}_seen
        pause
        dec     r9d
        jnz     .fixture_{stage}_wait
        jmp     {failure}
.fixture_{stage}_seen:
        lapic_write rsi, IRQ_LAPIC_LVT_TIMER, IRQ_LVT_PERIODIC or IRQ_LVT_MASK
        lea     rcx,[.fixture_{stage}_message]
        mov     edx,IRQ_PUTS_MAX
        call    cpu_com1_puts
        mov     rsi,IRQ_LAPIC_VA
        jmp     .fixture_{stage}_done
.fixture_{stage}_message db 'K64-IRQ-TEST-PENDING {stage}',13,10,0
.fixture_{stage}_done:
"""
    return SELFTEST, anchor, code + anchor


def boot(art, bin_dir, *, x2apic):
    serial = art / 'serial.log'
    with HW['machine'](art, bin_dir, RAMDISK, machine='q35', x2apic=x2apic,
                       serial=f'file:{serial}'):
        deadline = time.monotonic() + 25
        messages = []
        while time.monotonic() < deadline:
            if serial.exists():
                messages = serial.read_text().splitlines()
                if 'K64-FOUNDATION-OK' in messages or 'K64-CPU-PANIC' in messages:
                    return messages
            time.sleep(.1)
        raise ValueError(f'boot did not finish: {messages[-15:]}')


def check(art, bin_dir, *, x2apic=False):
    fixture = HW['fixture_kernel'](art / 'fixture', bin_dir, [
        # Check the interrupted RFLAGS before the wait helper's CLI can
        # hide an open window. Both periodic legs must close on IRETQ.
        (SELFTEST, '.reached:\n        cli', '''.reached:
        cmp     qword [irq_test_stop_at],0
        je      .fixture_closed
        pushfq
        pop     rax
        cli
        test    eax,IRQ_RFLAGS_IF
        jnz     .timeout
.fixture_closed:
        cli'''),
        latch_request('mask', MASKED_WINDOW, 'irq_st_fail_mask'),
        latch_request('no_eoi', MISSING_EOI, 'irq_st_fail_noeoi'),
    ])
    name = 'x2apic' if x2apic else 'xapic'
    messages = boot(art / name, fixture, x2apic=x2apic)
    expected = {'K64-IRQ-TEST-PENDING mask', 'K64-IRQ-TEST-PENDING no_eoi',
                'K64-IRQ-OK', 'K64-FOUNDATION-OK'}
    if not expected.issubset(messages):
        raise ValueError(f'{name}: missing {expected.difference(messages)}, got {messages[-15:]}')
    print(f'PASS: {name} closes exact-count windows on IRETQ and drains pending timer requests')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    parser.add_argument('--x2apic', action='store_true',
                        help='enable x2APIC with a QEMU build that supports it')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-irq-pending.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve(), x2apic=options.x2apic)
