"""Exercise Atheros L1C and ALX through a PCI + DMA fixture."""
import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
net = runpy.run_path(str(HERE/'check-rhine.py'))
hardware = net['hardware']


def variant(work, bin_dir, disk, modern):
    driver = 'drivers/net/ar81xx.inc'
    chip = 0x1091 if modern else 0x2062
    peer = (HERE/'nic-model-peer.inc').read_text()
    model = (HERE/'ar81xx-model.inc').read_text()
    seed = '''
        mov     word [ar_model_phy+36],0x80
        mov     word [ar_model_phy+2],0x24
        mov     word [ar_model_phy+4],0x004d
if AR_MODEL_MODERN
        mov     word [ar_model_phy+34],0xa800
        mov     dword [ar_model_regs+0x204],0x200
        mov     byte [alx_revision],16
else
        mov     word [ar_model_phy+34],0x6800
        mov     dword [ar_model_regs+0x1488],0x34125678
        mov     dword [ar_model_regs+0x148c],0x0200
        mov     byte [alx_revision],0
end if'''
    reset = '        or      dword [rdi+ALX_MASTER],ALX_MASTER_DMA_MAC_RST or ALX_MASTER_OOB_DIS'
    irq = 'drivers/net/pci-irq.inc'
    edits = [
        # The backing BAR is an e1000. Model the interrupt source at
        # the MSI boundary, leaving routing to check-pci-intx.py.
        (irq,'        call    pci_msi_enable',
             '        mov     [pci_msi_function],ebx\n        mov     eax,1'),
        ('drivers/net/ethernet.inc','        cmp     eax, 0x10008086',f'''        cmp     eax,0x100e8086
        jne     @f
        mov     eax,0x{chip:04x}1969
@@:
        cmp     eax, 0x10008086'''),
        (driver,'ALX_BASE = I8254X_VA',f'''ALX_BASE = ar_model_regs
AR_MODEL_MODERN = {modern}'''),
        (driver,'\nalx_init:', '\n'+peer+'\n'+model+'\nalx_init:'),
        (driver,'        mov     [alx_revision],al',seed),
        (driver,'        call    net_receive','        call    ar_model_receive'),
        (driver,'        mov     [rdi+ALX_RFD_PIDX],r12w',
         '        mov     [rdi+ALX_RFD_PIDX],r12w\n        inc     dword [ar_model_published]'),
        (driver,'        mov     [rdi+ALX_MDIO],eax','        call    ar_model_mdio'),
        (driver,'        or      [rdi+rsi],r12d','        call    ar_model_load'),
        (driver,reset,reset+'\n        call    ar_model_reset'),
        (driver,'mov     dword [rdi+ALX_ISR],-1','mov     dword [rdi+ALX_ISR],0'),
        ('drivers/net/ethernet-data.inc','alx_dead:         db 0','''alx_dead:         db 0
align 8
ar_model_regs:    db 8192 dup 0
ar_model_phy:     dw 32 dup 0
ar_model_until:   dq 0
ar_model_tx:      dd 0
ar_model_rx:      dd 0
ar_model_count:   dd 0
ar_model_published: dd 0
ar_model_inject:  db 0
align 4
ar_model_resets:  dd 0
ar_model_echoes:  dd 0
ar_model_error:   db 0
ar_model_stall:   db 0
ar_model_seed:    db 0'''),
        ('desktop/desktop.inc','        call    net_pump',
         '        call    net_pump\n        call    ar_model_tick'),
    ]
    images = hardware['fixture_kernel'](work/'fixture',bin_dir,edits)
    # e1000 provides a memory BAR large enough for both pages.
    net['run_probe'](work,images,disk,f'AR81xx {chip:04x}',device='e1000')
def check(bin_dir):
    with tempfile.TemporaryDirectory(prefix='k64-ar81xx.',dir='/tmp') as directory:
        work = Path(directory)
        disk = net['probe_disk'](work,'NET_CARD_AR81XX')
        with ThreadPoolExecutor(max_workers=2) as workers:
            jobs = [workers.submit(variant,work/str(v),bin_dir,disk,v) for v in (0,1)]
            for job in jobs:
                job.result()


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,required=True)
    check(parser.parse_args().bin_dir.resolve())
