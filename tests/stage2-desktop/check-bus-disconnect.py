#!/usr/bin/env python3
"""Start KBD in System Panel with a real and a simulated northbridge."""
import argparse
from pathlib import Path
import runpy
import tempfile

here = Path(__file__).resolve().parent
hw = runpy.run_path(str(here/'check-hardware-boot.py'))
ui = runpy.run_path(str(here/'demo-session.py'))
root = hw['REPO']
font = (root/'kernel/desktop/assets/classic-font.raw').read_bytes()


def notice(frame, value, y, color):
    points = [(850+6*i+x,y+j) for i in range(len(value)) for j in range(9) for x in range(5)]
    expected = tuple((color,)*3 if font[ord(char)*9+j]&(1<<x) else (34,)*3
                     for char in value for j in range(9) for x in range(5))
    return ui['pixels'](frame,points)==expected


def fixture(work, bin_dir):
    file = 'drivers/platform/bus-disconnect.inc'
    source = (root/'kernel'/file).read_text()
    # Substitute only the physical PCI accesses. Leave the actual model
    # lookup, class check, identity check, masking and read-back in place.
    model = source.replace('call    pci_', 'call    fixture_pci_') + """
fixture_pci_next_function:
        test    ecx,ecx
        jnz     .end
        mov     eax,0x30991106
        mov     edx,0x108
        mov     r8d,0x80010800
        ret
.end:
        xor     eax,eax
        ret
fixture_pci_cfg_read:
        mov     eax,0x06000000
        ret
fixture_pci_cfg_read_sized:
        movzx   ecx,cl
        lea     rax,[fixture_bridge]
        movzx   eax,byte [rax+rcx]
        ret
fixture_pci_cfg_write_sized:
        cmp     r8d,1
        jne     .bad
        movzx   ecx,cl
        lea     rax,[fixture_bridge]
        mov     [rax+rcx],r9b
        ; Enabled requires every one of the three VIA KT266 masks.
        cmp     ecx,0x70
        jne     .done
        test    r9b,8
        jz      .off
        cmp     byte [rax+0x92],0x81
        jne     .bad
        cmp     byte [rax+0x95],3
        jne     .bad
        cmp     r9b,9
        jne     .bad
        ret
.off:
        cmp     byte [rax+0x92],1
        jne     .bad
        cmp     byte [rax+0x95],1
        jne     .bad
        cmp     r9b,1
        jne     .bad
.done:
        ret
.bad:
        ud2
"""
    storage = 'dock_visible db 0'
    return hw['fixture_kernel'](work,bin_dir,[(file,source,model),
           ('desktop/dock-data.inc',storage,storage+'\nfixture_bridge db 256 dup 1')])


def check(work, bin_dir, simulated):
    art = work/('via' if simulated else 'stock')
    if simulated:
        bin_dir = fixture(work/'fixture',bin_dir)
    serial = art/'serial.log'
    with hw['machine'](art,bin_dir,root/'build/fs-v1/disk-desktop.img',memory=256,
                       serial=f'file:{serial}'):
        hw['wait_frame'](art,'boot',lambda _: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
        d = ui['Desktop'](art)
        d.click(990,161)
        d.click(990,161)
        hw['text'](art,'panel',172,264,'Configuration','121212','f0f0f0')
        d.click(715,387)
        d.move(943,666)
        if not simulated:
            d.wait('KBD notice',lambda f:notice(f,'KBD',27,255) and
                   notice(f,'Controller not found',39,208))
            return

        def state(name, label):
            hw['text'](art,name,240,163,label,'121212','f0f0f0')

        hw['text'](art,'model',240,134,'VIA KT266(A)/KT333','121212','f0f0f0')
        state('initial','Disabled')
        d.click(450,170)
        state('enabled','Enabled')
        d.key('f2')
        state('disabled','Disabled')
        d.key('esc')
        run = runpy.run_path(str(here/'check-ac97snd.py'))['run_command']
        run(d,'kbd boot')
        run(d,'kbd')
        state('boot-setting','Enabled')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    args=parser.parse_args()
    for simulated in (False,True):
        with tempfile.TemporaryDirectory(prefix='k64-bridge.',dir='/tmp') as tmp:
            check(Path(tmp),args.bin_dir.resolve(),simulated)
        print('PASS KBD', 'VIA register model and BOOT' if simulated else 'unmatched QEMU host bridge')
