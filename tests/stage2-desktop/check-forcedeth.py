"""Exercise nForce descriptor formats and both factory MAC layouts on a PCI + DMA fixture."""
import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
net = runpy.run_path(str(HERE/'check-rhine.py'))
hardware = net['hardware']


def variant(work, bin_dir, disk, chip):
    driver = 'drivers/net/forcedeth.inc'
    version = 1 if chip in (0x01c3, 0x0066, 0x00d6) else 2
    gigabit = chip in (0x0268, 0x0d7d)
    wire_order = chip in (0x03e5, 0x0d7d)
    peer = '\n'.join((HERE / name).read_text() for name in (
        'nic-model-peer.inc', 'nic-linked-burst.inc'))
    model = (HERE/'forcedeth-model.inc').read_text()
    seed = '''
if NV_MODEL_WIRE_ORDER
        mov     dword [nv_model_regs+0xa8],0x12340002
        mov     dword [nv_model_regs+0xac],0xffff7856 ; unused high bits
else
        mov     dword [nv_model_regs+0xa8],0x34125678
        mov     dword [nv_model_regs+0xac],0x0200
end if
        mov     dword [nv_model_regs+0x600],0x8f11
        mov     word [nv_model_phy+2],0x24
        mov     word [nv_model_phy+4],0x000f
        mov     word [nv_model_phy+6],0xc400
        mov     word [nv_model_phy+10],0x1e1
if NV_MODEL_V2
        mov     dword [nv_model_regs+0x130],0x80000000
end if
if NV_MODEL_GIGABIT
        mov     dword [nv_model_regs+0xc0],0x10000000
        mov     word [nv_model_phy+2],0x124
        mov     word [nv_model_phy+20],0x800
end if'''
    # QEMU PCI testdev has no nForce interrupt source. Keep the oldest
    # controller in polling mode and synthesize MSI for the others.
    route = ('        xor     eax,eax' if chip == 0x01c3 else
             '        mov     [pci_msi_function],ebx\n        mov     eax,1')
    irq = 'drivers/net/pci-irq.inc'
    edits = [
        (irq,'        call    pci_msi_enable',route),
        (irq,'        call    pci_intx_prepare','        xor     eax,eax'),
        (irq,'        mov     dword [rdx],0x1ff','        and     dword [rdx],not 0x1ff'),
        (irq,'        mov     [rdx],eax              ; acknowledge',
             '        not     eax\n        and     [rdx],eax              ; acknowledge'),
        ('drivers/net/ethernet.inc','        cmp     ax,0x10de',f'''        cmp     eax,0x00051b36
        jne     .other_nic
        mov     eax,0x{chip:04x}10de
        cmp     ax,0x10de'''),
        (driver,'NVNET_BASE = I8254X_VA',f'''NVNET_BASE = nv_model_regs
NV_MODEL_IRQ = {int(chip != 0x01c3)}
NV_MODEL_V2 = {version-1}
NV_MODEL_TX_FLAGS = {0x80010000 if chip == 0x01c3 else 0x81010000 if version == 1 else 0xa0800000}
NV_MODEL_WIRE_ORDER = {int(wire_order)}
NV_MODEL_GIGABIT = {int(gigabit)}
NV_MODEL_POWER = {0x8001 if chip == 0x0268 else 0x8000}
NV_MODEL_VALID = {0x20000000 if version==2 else 0x10000}'''),
        (driver,'mov     rcx,NVNET_BASE\n        call    vmm_map_mmio',
                'mov     rcx,I8254X_VA\n        call    vmm_map_mmio'),
        (driver,'mov     rcx,NVNET_BASE\n        call    vmm_unmap_page',
                'mov     rcx,I8254X_VA\n        call    vmm_unmap_page'),
        (driver,'\nnvnet_init:', '\n'+peer+'\n'+model+'\nnvnet_init:'),
        (driver,'        mov     [nvnet_pci],ebx','        mov     [nvnet_pci],ebx'+seed),
        (driver,'        cmp     al,0xa3','        mov     al,0xa3\n        cmp     al,0xa3'),
        (driver,'        mov     [r10+0x190],eax','        call    nv_model_mdio'),
        (driver,'        mov     [rdi+0x110],eax',
                '        inc     dword [nv_model_changes]\n        mov     [rdi+0x110],eax'),
        (driver,'        mov     dword [nvnet_rx],0',
                '        call    nv_model_reset\n        mov     dword [nvnet_rx],0'),
        ('drivers/net/ethernet-data.inc','nvnet_dead:       db 0','''nvnet_dead:       db 0
align 8
nv_model_regs:    db 4096 dup 0
nv_model_phy:     dw 32 dup 0
nv_model_until:   dq 0
nv_model_tx:      dd 0
nv_model_rx:      dd 0
nv_model_resets:  dd 0
nv_model_changes: dd 0
nv_model_echoes:  dd 0
nv_model_error:   db 0
nv_model_seed:    db 0'''),
        ('desktop/desktop.inc','        call    net_pump',
         '        call    net_pump\n        call    nv_model_tick'),
    ]
    images = hardware['fixture_kernel'](work/'fixture',bin_dir,edits)
    net['run_probe'](work,images,disk,f'nForce {chip:04x} descriptor v{version}')


def check(bin_dir):
    with tempfile.TemporaryDirectory(prefix='k64-forcedeth.',dir='/tmp') as directory:
        work = Path(directory)
        disk = net['probe_disk'](work,'NET_CARD_FORCEDETH')
        with ThreadPoolExecutor(max_workers=2) as workers:
            jobs = [workers.submit(variant, work / f'{chip:04x}', bin_dir, disk, chip)
                    for chip in (0x01c3, 0x0066, 0x0268, 0x03e5, 0x0d7d)]
            for job in jobs:
                job.result()


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,required=True)
    check(parser.parse_args().bin_dir.resolve())
