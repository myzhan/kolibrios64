#!/usr/bin/env python3
"""Exercise APM via System Panel on actual emulated IDE and SATA disks."""
import argparse
from pathlib import Path
import re
import runpy
import shutil
import tempfile

here = Path(__file__).resolve().parent
hw = runpy.run_path(str(here/'check-hardware-boot.py'))
desktop = runpy.run_path(str(here/'demo-session.py'))
root = hw['REPO']


def check(art, bin_dir, faults=False):
    if faults:
        # Change the media generation at the confirmation boundary for IDLE,
        # force the IDE disk read-only for STANDBY, and have QEMU reject a
        # SATA command after the real FLUSH. Keep the intended opcode in BL
        # so the transport takes its normal power-command recovery path.
        guard = '        cmp     r13,[fs_media_generation]'
        writable = '        cmp     byte [blk_readonly],0'
        fis = '        mov     byte [r15 + AHCI_DMA_TABLE + 2], bl'
        bin_dir = hw['fixture_kernel'](art/'fixture',bin_dir,[
            ('app/disk.inc',guard,"""        cmp     r12d,ATA_DIAG_IDLE
        jne     .same_generation
        inc     qword [fs_media_generation]
.same_generation:
"""+guard),
            ('drivers/block/ata-power.inc',writable,"""        cmp     qword [blk_backend],ata_read
        jne     .check_readonly
        mov     byte [blk_readonly],1
.check_readonly:
"""+writable),
            ('drivers/block/ahci.inc',fis,fis+"""
        cmp     bl,ATA_STANDBY_NOW
        jne     .normal_fis
        mov     byte [r15+AHCI_DMA_TABLE+2],0
.normal_fis:"""),
        ])
    source = root/'build/fs-v1/disk-desktop.img'
    disks = (art/'sata.img', art/'ide.img')
    for disk in disks:
        shutil.copyfile(source,disk)
    drives = tuple(f'if=none,id=d{i},format=raw,file={disk}' for i,disk in enumerate(disks))
    devices = ('ich9-ahci,id=sata', 'ide-hd,bus=sata.0,drive=d0,model=APM-SATA',
               'ide-hd,bus=ide.0,unit=1,drive=d1,model=APM-IDE')
    serial = art/'serial.log'
    trace = art/'qemu.log'

    def commands():
        return re.findall(r'ide_bus_exec_cmd[^\n]*state (0x[0-9a-f]+).*cmd[ =]0x(e[0157])\b',trace.read_text().lower())

    with hw['machine'](art,bin_dir,source,memory=256,serial=f'file:{serial}',
                       devices=devices,drives=drives,trace=('ide_bus_exec_cmd',)):
        hw['wait_frame'](art,'boot',lambda _: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
        d = desktop['Desktop'](art)
        d.click(990,161)
        d.click(990,161)
        hw['text'](art,'panel',172,264,'Configuration','121212','f0f0f0')
        d.click(630,387)
        d.move(932,660)

        def status(name,value):
            hw['text'](art,name,112,292,value,'142537','ffffff')

        hw['text'](art,'no-battery',192,172,'not present','142537','ffffff')
        tested=set()
        for i,bus in enumerate(('SATA AHCI','PCI IDE'),1):
            if i==2:
                d.key('2')
            hw['text'](art,f'disk-{i}',112,229,bus,'142537','ffffff')
            hw['text'](art,f'mode-{i}',220,229,'Active or idle','347636','ffffff')
            before = len(commands())
            d.key('f2')
            status(f'confirm-{i}','Put the selected disk in standby?')
            d.key('esc')
            hw['wait_frame'](art,f'cancel-{i}',lambda f:
                             hw['crop'](f,112,292,264,16)==b'\xff'*(264*16*3))
            assert all(cmd=='e5' for _,cmd in commands()[before:])
            d.click(160,265)
            status(f'retry-{i}','Put the selected disk in standby?')
            d.key('ret')
            if faults:
                status(f'failed-{i}','Power command failed or disk is read-only.')
                hw['text'](art,f'recovered-{i}',220,229,'Active or idle','347636','ffffff')
                d.key('f3')
                status(f'idle-{i}','Return the selected disk to idle?')
                d.key('ret')
                status(f'stale-{i}','Media changed. Select the disk again.')
                sequence = [c for _,c in commands()[before:]]
                assert [c for c in sequence if c!='e5']==(['e7'] if i==1 else []),sequence
                assert sequence[-1]=='e5',sequence
                continue
            status(f'standby-{i}','Standby command completed.')
            d.key('f3')
            status(f'idle-{i}','Return the selected disk to idle?')
            d.click(160,265)
            status(f'complete-{i}','Idle command completed.')
            events = commands()[before:]
            states = {state for state,_ in events}
            assert len(states)==1 and not tested.intersection(states),events
            tested.update(states)
            sequence = [cmd for _,cmd in events]
            print(bus,sequence)
            assert [c for c in sequence if c!='e5']==['e7','e0','e1'],sequence
            assert sequence[-1]=='e5',sequence
        d.key('esc')
    for disk in disks:
        assert disk.read_bytes()==source.read_bytes(),disk
    if faults:
        print('PASS APM stale selection, read-only IDE and rejected AHCI command recovery')
        return
    print('PASS APM query, cancellation, flush, standby and idle on AHCI and PCI IDE')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    parser.add_argument('--faults',action='store_true')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-apm.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve(),args.faults)
