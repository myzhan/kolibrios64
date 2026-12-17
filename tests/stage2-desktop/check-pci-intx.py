#!/usr/bin/env python3
"""Run the native MSI/INTx and Intel PRO/100 and Gigabit, Realtek/nForce/Atheros/RDC/PCnet/Tulip/SiS/Myson/Rhine paths with register-backed I/O doubles."""
import argparse
from pathlib import Path
import platform
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
ASM = """use64
org 0x100400000
include 'user/common/acpi-info.inc'
INPUT_IOAPIC_PA = 0xfec00000
NET_CARD_RTL8139 = 2
NET_CARD_I82576 = 11
NET_CARD_FORCEDETH = 34
NET_CARD_AR81XX = 35
NET_CARD_R6040 = 16
NET_CARD_PCNET = 5
NET_CARD_I8255X = 6
NET_CARD_SIS900 = 18
NET_CARD_MTD80X = 17
NET_CARD_RHINE = 15
virtual at rbp+0x2570
rhine_causes dw ?
end virtual
macro rhine_read offset, accumulator
        if offset = RHINE_ISR
                mov accumulator,word [status]
        else
                mov accumulator,word [imr]
        end if
end macro
macro rhine_write offset, accumulator
        if offset = RHINE_ISR
                mov dx,accumulator
                not dx
                and word [status],dx
        else
                mov word [imr],accumulator
        end if
end macro
virtual at rbp+0x2578
mtd_causes dd ?
end virtual
macro mtd_read offset
        if offset = MTD_ISR
                mov eax,[status]
        else
                mov eax,[imr]
        end if
end macro
macro mtd_write offset
        if offset = MTD_ISR
                mov edx,eax
                not edx
                and [status],edx
        else
                mov [imr],eax
        end if
end macro
virtual at rbp+0x2580
sis900_causes dd ?
sis900_ier dd ?
end virtual
macro sis900_read offset
        if offset = SIS_ISR
                xor eax,eax
                xchg eax,[status]
        else if offset = SIS_IER
                mov eax,[sis900_ier]
        else
                mov eax,[imr]
        end if
end macro
macro sis900_write offset
        if offset = SIS_IER
                mov [sis900_ier],eax
        else
                mov [imr],eax
        end if
end macro
virtual at rbp+0x2590
tulip_ops rq 4
end virtual
macro tulip_read csr
        if csr = 5
                mov eax,[status]
        else
                mov eax,[imr]
        end if
end macro
macro tulip_write csr,value
        mov eax,value
        if csr = 5
                mov edx,eax
                not edx
                and [status],edx
        else
                mov [imr],eax
        end if
end macro
virtual at rbp+0x25d8
r6040_next_media dq ?
end virtual
macro r6040_read offset
        if offset = R6040_ISR
                xor eax,eax
                xchg ax,word [status]
        else
                mov ax,word [imr]
        end if
end macro
macro r6040_write offset
        mov word [imr],ax
end macro
include 'kernel/drivers/net/ar81xx-regs.inc'
virtual at rbp+0x25e0
alx_link_due dq ?
end virtual
virtual at rbp
irq_bsp_apic_id dd ?
input_ioapic_max dq ?
acpi_info_count dd ?
acpi_info_records rb 48
gsi dd ?
direct dd ?
command dd ?
status dd ?
imr dd ?
mode dd ?
pumps dd ?
selector dd ?
rte rd 256
net_driver_kind dd ?
net_iobase dw ?
rtl_desc_regs dq ?
net_irq_regs dq ?
pci_intx_function dd ?
pci_intx_count dq ?
pci_intx_index dd ?
pci_intx_saved_low dd ?
pci_intx_saved_high dd ?
pci_intx_pending db ?
net_ops dq ?
ops rq 4
intel_net_ops rq 4
pci_msi_count dq ?
pci_msi_function dd ?
pci_msi_cap dd ?
pci_msi_header dd ?
pci_msi_old_low dd ?
pci_msi_old_high dd ?
pci_msi_old_data dd ?
pci_msi_old_mask dd ?
pci_msi_data_reg dd ?
pci_msi_pending db ?
end virtual
virtual at rbp+0x2600
pci_msix_saved rd 12
pci_msix_cap dd ?
pci_msix_header dd ?
pci_msix_function dd ?
pci_msix_pending dd ?
pci_msix_seen dd ?
igb_saved_gpie dd ?
igb_saved_ivar dd ?
igb_saved_misc dd ?
end virtual
        push rbp
        push rbx
        sub rsp,40
        mov rbp,rdi
        mov ebx,0x80021800
        test esi,esi
        jnz .irq
        mov word [net_iobase],0x3000
        mov qword [rtl_desc_regs],0xffffffffffffc000
        lea rax,[tulip_ops]
        cmp dword [net_driver_kind],7
        je .ops
        lea rax,[ops]
        cmp dword [net_driver_kind],4
        je .intel
        cmp dword [net_driver_kind],11
        jne .ops
.intel:
        lea rax,[intel_net_ops]
.ops:
        mov [net_ops],rax
        lea rax,[pump]
        mov [ops+16],rax
        mov [tulip_ops+16],rax
        mov [intel_net_ops+16],rax
        call net_irq_start
        jmp .out
.irq:
        cmp esi,5
        jb .msi
        lea eax,[rsi+PCI_MSIX_FIRST-5]
        call pci_msix_irq
        jmp .out
.msi:
        cmp esi,3
        jne .stop
        call pci_msi_irq
        jmp .out
.stop:
        cmp esi,4
        jne .legacy
        call net_irq_stop
        jmp .out
.legacy:
        cmp esi,1
        jne .pump
        call pci_intx_irq
        jmp .out
.pump:
        call net_irq_pump
.out:
        mov eax,[pci_intx_index]
        movzx edx,byte [pci_intx_pending]
        shl edx,16
        or eax,edx
        cmp dword [pci_msix_function],0
        je .single
        mov eax,[pci_msix_pending]
        or eax,0x80000
        jmp .return
.single:
        cmp dword [pci_msi_function],0
        je .return
        or eax,0x20000
        cmp byte [pci_msi_pending],0
        je .return
        or eax,0x40000
.return:
        add rsp,40
        pop rbx
        pop rbp
        ret
pump:
        inc dword [pumps]
        cmp dword [mode],7
        jne .done
        or dword [status],4
.done:
        ret
vmm_map_mmio:
        mov rax,0x180004000
        cmp rdx,rax
        jne fault
        xor eax,eax
        cmp dword [mode],19
        sete al
        ret
vmm_unmap_page:
        xor eax,eax
        ret
pci_find_capability:
        cmp r8d,0x11
        jne .single
        cmp byte [rbp+0x570],0x11
        jne .mock
        lea ecx,[rbx+0x70]
        mov eax,[rbp+0x570]
        clc
        ret
.single:
        cmp r8d,5
        jne .mock
        cmp byte [rbp+0x540],5
        jne .mock
        lea ecx,[rbx+0x40]
        mov eax,[rbp+0x540]
        clc
        ret
.mock:
        cmp [mode],r8d
        mov eax,0x80010000
        je .enabled
        stc
        ret
.enabled:
        clc
        ret
pci_cfg_read:
        cmp cl,0x1c
        je .cfg
        cmp cl,0x20
        je .cfg
        cmp cl,0x40
        jb .basic
.cfg:
        movzx eax,cl
        mov eax,[rbp+rax+0x500]
        ret
.basic:
        mov eax,[command]
        cmp cl,4
        je .out
        mov eax,0x10b
.out:
        ret
pci_cfg_write:
        cmp cl,0x40
        jb .basic
        cmp cl,byte [mode]
        je .out
        movzx eax,cl
        mov [rbp+rax+0x500],edx
        ret
.basic:
        cmp dword [mode],2
        je .out
        mov [command],edx
.out:
        ret
platform_pci_intx:
        cmp ecx,0x218
        jne fault
        cmp edx,1
        jne fault
        mov edx,[direct]
        mov eax,[gsi]
        ret
input_ioapic_read:
        mov eax,[rte+rcx*4]
        ret
input_ioapic_write:
        inc dword [selector]
        cmp dword [mode],3
        jne .low
        test cl,1
        jnz .out
.low:
        cmp dword [mode],4
        jne .store
        cmp edx,PCI_INTX_LOW
        je .out
.store:
        mov [rte+rcx*4],edx
.out:
        ret
fault:  ud2
macro rtl_read reg
        local done
        mov eax,[imr]
        cmp dl,0x3c
        je done
        cmp dl,0x3e
        jne fault
        mov eax,[status]
done:
end macro
macro rtl_write reg
        local ack,done
        cmp dl,0x3e
        je ack
        cmp dl,0x3c
        jne fault
        cmp dword [mode],6
        je done
        mov word [imr],ax
        jmp done
ack:
        not ax
        and word [status],ax
done:
end macro
include 'kernel/drivers/platform/pci-intx.inc'
include 'kernel/drivers/platform/pci-msi.inc'
"""
DRIVER = r"""
#include <stdint.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct {
    uint32_t bsp,max,pad,count,records[12];
    uint32_t gsi,direct,command,status,imr,mode,pumps,writes,rte[256],kind;
    uint8_t data[156];
    uint32_t cfg[64],nic[2048],extended[128],table[1024];
} State;
extern unsigned step(State *,unsigned);
enum { IDX=0x10+19*2, LIVE=0xa02d, MASKED=LIVE|0x10000 };
static State initial(void) {
    State s={.bsp=3,.max=24,.count=1,.gsi=19,.direct=1,.command=0x405};
    s.records[0]=4;
    s.records[2]=0xc01;
    s.records[3]=0xfec00000;
    s.rte[IDX]=0x10000;
    s.rte[IDX+1]=0x02000000;
    return s;
}
static void restored(State *s) {
    assert(s->rte[IDX]==0x10000 && s->rte[IDX+1]==0x02000000);
    assert(s->command==0x405 && !s->imr);
}
int main(void) {
    State s;
    for(int msi=0;msi<=1;msi++) {
        s=initial();
        s.kind=15;
        if(msi) s.cfg[16]=5;
        unsigned via=msi?0x20000:IDX;
        assert(step(&s,0)==via && s.imr==0x7e7f);
        s.status=0x41400000|0xc023;
        step(&s,msi?3:1);
        assert(step(&s,2)==via && s.pumps==1 && s.status==0x41408000);
        assert(s.nic[0x1f70/4]==0x4023);
        assert(!step(&s,4));
        restored(&s);
        s=initial();
        s.kind=17;
        if(msi) s.cfg[16]=5;
        unsigned mtd=msi?0x20000:IDX;
        assert(step(&s,0)==mtd && s.imr==0xe66c);
        s.status=0x1802c;
        step(&s,msi?3:1);
        assert(step(&s,2)==mtd && s.pumps==1 && s.status==0x10000);
        assert(s.nic[0x1f78/4]==0x802c);
        assert(!step(&s,4));
        restored(&s);
        s=initial();
        s.kind=18;
        if(msi) s.cfg[16]=5;
        unsigned sis=msi?0x20000:IDX;
        assert(step(&s,0)==sis && s.imr==0x00f18471 && s.nic[0x1f84/4]==1);
        s.status=0x01010041;
        step(&s,msi?3:1);
        assert(step(&s,2)==sis && s.pumps==1 && !s.status);
        assert(s.nic[0x1f80/4]==0x10041);
        assert(!step(&s,4) && !s.nic[0x1f84/4]);
        restored(&s);
        s=initial();
        s.kind=6;
        s.status=0xa0; /* stale configure completion */
        s.imr=1;
        if(msi) s.cfg[16]=5;
        unsigned pro=msi?0x20000:IDX;
        assert(step(&s,0)==pro && !s.imr && !s.status);
        for(unsigned bits=0x10;bits<=0x80;bits<<=1) {
            s.status=bits|2;
            step(&s,msi?3:1);
            assert(step(&s,2)==pro && s.status==2 && !s.imr);
        }
        assert(s.pumps==4);
        s.status=0xff;
        step(&s,msi?3:1);
        assert(!step(&s,2) && s.status==0xff && s.imr==1);
        assert(s.command==0x405 && s.rte[IDX]==0x10000);
        s=initial();
        s.kind=7;
        if(msi) s.cfg[16]=5;
        unsigned tulip=msi?0x20000:IDX;
        assert(step(&s,0)==tulip && s.imr==0x1ebef);
        s.status=0xa0011051; /* RX/TX completion plus unrelated link and state bits */
        step(&s,msi?3:1);
        assert(step(&s,2)==tulip && s.pumps==1 && s.status==0xa0001010);
        s.status|=0x8080; /* buffer unavailable */
        step(&s,msi?3:1);
        assert(step(&s,2)==tulip && s.pumps==2 && s.status==0xa0001010);
        step(&s,msi?3:1);
        assert(step(&s,2)==(msi?tulip:0) && s.pumps==3 && s.status==0xa0001010);
        if(msi) assert(!step(&s,4));
        restored(&s);
        s=initial();
        s.kind=5;
        s.status=0x33; /* RXON, TXON, STRT, INIT */
        if(msi) s.cfg[16]=5;
        unsigned pcnet=msi?0x20000:IDX;
        assert(step(&s,0)==pcnet && s.status==0x73);
        for(unsigned event=0x200;event<=0x400;event<<=1) {
            s.status|=event;
            step(&s,msi?3:1);
            assert(step(&s,2)==pcnet && s.status==0x73);
        }
        assert(s.pumps==2);
        assert(!step(&s,4) && s.status==0x33);
        restored(&s);
        s=initial();
        s.kind=16;
        if(msi) s.cfg[16]=5;
        unsigned rdc=msi?0x20000:IDX;
        assert(step(&s,0)==rdc && s.imr==0x217);
        s.status=0x17;
        s.nic[0x1fd8/4]=99;
        step(&s,msi?3:1);
        assert(step(&s,2)==rdc && s.pumps==1 && !s.status);
        assert(s.nic[0x1fd8/4]==99);
        s.status=0x200;
        step(&s,msi?3:1);
        assert(step(&s,2)==rdc && s.pumps==2 && !s.status);
        assert(!s.nic[0x1fd8/4]);
        s.status=0xffff;
        step(&s,msi?3:1);
        assert(!step(&s,2) && !s.imr);
        restored(&s);
        s=initial();
        s.kind=35;
        if(msi) s.cfg[16]=5;
        unsigned route=msi?0x20000:IDX;
        assert(step(&s,0)==route && s.nic[0x1604/4]==0x04019600);
        s.nic[0x1600/4]=0x19000;
        s.nic[0x1fe0/4]=0x12345;
        step(&s,msi?3:1);
        assert(step(&s,2)==route && s.pumps==1 && !s.nic[0x1fe0/4]);
        assert(!s.nic[0x1600/4]);
        assert(!step(&s,4));
        assert(s.nic[0x1600/4]==0x80000000 && !s.nic[0x1604/4]);
        restored(&s);
    }
    for(int msi=0;msi<=1;msi++) {
        s=initial();
        s.kind=34;
        if(msi) s.cfg[16]=5;
        unsigned route=msi?0x20000:IDX;
        assert(step(&s,0)==route && s.nic[1]==0x19f);
        s.nic[0]=0x1ff;
        step(&s,msi?3:1);
        assert(step(&s,2)==route && s.pumps==1 && s.nic[0]==0x60);
        step(&s,msi?3:1);
        assert(step(&s,2)==(msi?route:0) && s.pumps==2);
        if(msi) assert(!step(&s,4));
        assert(!s.nic[1]);
        restored(&s);
    }
    for(int kind=2;kind<=9;kind+=7) {
        s=initial();
        s.kind=kind;
        assert(step(&s,0)==IDX);
        assert(s.rte[IDX]==LIVE && s.rte[IDX+1]==0x03000000);
        assert(s.command==5 && s.imr==15);
        assert(step(&s,2)==IDX && s.pumps==1);
        s.status=1;
        assert(step(&s,1)==(IDX|0x10000) && s.rte[IDX]==MASKED);
        s.mode=7;
        assert(step(&s,2)==IDX && s.pumps==2 && s.status==4 && s.rte[IDX]==LIVE);
        s.mode=0;
        step(&s,1);
        assert(step(&s,2)==IDX && s.pumps==3 && !s.status);
        step(&s,1);
        assert(step(&s,2)==0 && s.pumps==4);
        restored(&s);
    }
    for(int i=2;i<=6;i++) {
        s=initial();
        s.mode=i;
        assert(!step(&s,0));
        restored(&s);
    }
    for(int i=0;i<10;i++) {
        s=initial();
        switch(i) {
            case 0:s.direct=0;break;
            case 1:s.gsi=4;break;
            case 2:s.gsi=24;break;
            case 3:s.count=0;break;
            case 4:s.rte[IDX]=0x31;break;
            case 5:s.rte[IDX]|=0x4000;break;
            case 6:s.bsp=255;break;
            case 7:s.records[3]=0xfec01000;break;
            case 8:s.mode=17;break;
            case 9:s.records[4]=1;break;
        }
        assert(!step(&s,0) && !s.writes && !s.imr);
    }
    for(unsigned wide=0;wide<=1;wide++) for(unsigned mask=0;mask<=1;mask++) {
        s=initial();
        s.kind=wide?4:9;
        uint32_t *m=s.cfg+16;
        m[0]=5|(wide<<23)|(mask<<24)|(0x24<<16);
        m[1]=0xfee10000;
        m[2]=0xabcd;
        m[3]=0xf;
        m[4]=0x55;
        State original=s;
        assert(step(&s,0)==0x20000);
        assert(m[0]==(5|(wide<<23)|(mask<<24)|(5<<16)));
        assert(!s.writes && s.command==0x405 && m[1]==0xfee03000);
        assert(m[2+wide]==0x2e && (!wide || m[2]==0));
        if(mask) assert(!(m[3+wide]&1));
        if(wide) assert(s.nic[0xd0/4]==0xd5);
        else assert(s.imr==15);
        assert(step(&s,3)==0x60000);
        if(wide) s.nic[0xc0/4]=0x80000080;
        else s.status=1;
        assert(step(&s,2)==0x20000 && s.pumps==1);
        assert(step(&s,4)==0);
        assert(!memcmp(original.cfg,s.cfg,sizeof s.cfg));
        if(wide) assert(s.nic[0xd8/4]==UINT32_MAX);
    }
    for(unsigned offset=0x40;offset<=0x50;offset+=4) {
        s=initial();
        s.cfg[16]=0x01800005;
        s.cfg[18]=5;
        s.cfg[20]=1;
        s.mode=offset;
        State original=s;
        assert(step(&s,0)==IDX);
        assert(!memcmp(original.cfg,s.cfg,sizeof s.cfg));
    }
    s=initial();
    s.kind=4;
    assert(step(&s,0)==IDX && s.nic[0xd0/4]==0xd5);
    s.nic[0xc0/4]=4;
    step(&s,1);
    assert(step(&s,2)==IDX && s.pumps==1 && s.rte[IDX]==LIVE);
    s.nic[0xc0/4]=0;
    step(&s,1);
    assert(step(&s,2)==0 && s.nic[0xd8/4]==UINT32_MAX);
    restored(&s);
    s=initial();
    s.kind=11;
    assert(step(&s,0)==IDX);
    s=initial();
    s.kind=11;
    s.cfg[7]=0x80004004;
    s.cfg[8]=1;
    s.cfg[28]=0x00180011;
    s.cfg[29]=3;
    s.cfg[30]=0x2003;
    s.cfg[16]=5;
    for(unsigned i=0;i<25;i++) s.table[i*4+3]=1;
    State igb=s;
    assert(step(&s,0)==0x80000 && !s.writes);
    assert(s.cfg[28]==0x80180011 && s.cfg[16]==5);
    assert(s.nic[0x1700/4]==0x8180 && s.nic[0x1740/4]==0x8200 && s.nic[0x1524/4]==7);
    for(unsigned i=0;i<3;i++) {
        assert(s.table[4*i]==0xfee03000 && !s.table[4*i+1]);
        assert(s.table[4*i+2]==0x30+i && !s.table[4*i+3]);
        assert(step(&s,i+5)==(0x80000u|((2u<<i)-1)));
    }
    assert(step(&s,2)==0x80000 && s.pumps==1 && s.nic[0x1580/4]==7);
    assert(step(&s,6)==0x80002 && step(&s,2)==0x80000 && s.nic[0x1580/4]==2);
    assert(step(&s,4)==0);
    assert(!memcmp(igb.cfg,s.cfg,sizeof s.cfg) && !memcmp(igb.table,s.table,sizeof s.table));
    assert(!s.nic[0x1514/4] && !s.nic[0x1700/4] && !s.nic[0x1740/4]);
    for(unsigned i=0;i<6;i++) {
        s=igb;
        switch(i) {
            case 0:s.cfg[29]=2;break;
            case 1:s.cfg[30]=0x1003;break;
            case 2:s.cfg[7]|=0x1000;break;
            case 3:s.mode=19;break;
            case 4:s.mode=0x70;break;
            case 5:s.cfg[28]=0x10011;break;
        }
        assert(step(&s,0)==0x20000);
        assert(!memcmp(s.table,igb.table,sizeof s.table));
    }
    s=initial();
    s.cfg[16]=0x00004405;
    assert(step(&s,0)==IDX && s.cfg[17]==0);
    puts("PASS Intel 82576 MSI-X, Intel PRO/100 and Gigabit, Realtek/nForce/Atheros/RDC/PCnet/Tulip/SiS/Myson/Rhine MSI and INTx, 32/64-bit message layout, masking and rollback");
}
"""


def check(assembler):
    api = (ROOT/'kernel/app/api.inc').read_text()
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp)
        src, blob = path/'intx.asm', path/'intx.bin'
        irq = (ROOT/'kernel/drivers/net/pci-irq.inc').read_text()
        irq = irq.replace('mov     r12,I8254X_VA', 'lea     r12,[rbp+0x600]')
        irq = irq.replace('mov     r12,ALX_BASE','lea     r12,[rbp+0x600]')
        alx = (ROOT/'kernel/drivers/net/ar81xx.inc').read_text()
        irq += '\n' + alx[alx.index('alx_irq_enable:'):alx.index('alx_media:')].replace(
            'mov     rdi,ALX_BASE','lea     rdi,[rbp+0x600]')
        irq += "alx_read: xor eax,eax\nalx_mdio: clc\n ret\n"
        irq = irq.replace('mov     r12,NVNET_BASE', 'lea     r12,[rbp+0x600]')
        irq = irq.replace('mov     [rdx],eax              ; acknowledge',
                          'not     eax\n        and     [rdx],eax ; acknowledge')
        rdc = (ROOT/'kernel/drivers/net/r6040.inc').read_text()
        irq += '\n' + rdc[rdc.index('R6040_ISR ='):rdc.index('macro r6040_read')]
        irq += rdc[rdc.index('R6040_IRQ_EVENTS ='):rdc.index('r6040_init:')]
        pcnet = (ROOT/'kernel/drivers/net/pcnet.inc').read_text()
        irq += '\n' + pcnet[pcnet.index('PCNET_INTEN  ='):pcnet.index('pcnet_init:')]
        irq += """
pcnet_csr_read:
        movzx eax,word [status]
        ret
pcnet_csr_write:
        test ax,0x803f
        jnz .bad
        mov edx,eax
        and edx,0x7f00
        or edx,0x40
        not edx
        and [status],edx
        mov edx,eax
        and edx,0x40
        or [status],edx
        ret
.bad:
        ud2
"""
        tulip = (ROOT/'kernel/drivers/net/dec21x4x.inc').read_text()
        irq += '\n' + tulip[tulip.index('TULIP_IRQ_EVENTS ='):tulip.index('tulip_init:')]
        pro = (ROOT/'kernel/drivers/net/i8255x.inc').read_text()
        pro = pro[pro.index('EEPRO_IRQ_EVENTS ='):pro.index('eepro_reset:')]
        pro = pro.replace('nic_port 3', 'lea rdx,[imr]').replace('nic_port 1','lea rdx,[status]')
        pro = pro.replace('in      al,dx','mov al,[rdx]')
        pro = pro.replace('out     dx,al\n.out:', 'mov cl,al\n        not cl\n        and [rdx],cl\n.out:')
        irq += '\n' + pro.replace('out     dx,al','mov [rdx],al')
        sis = (ROOT/'kernel/drivers/net/sis900.inc').read_text()
        irq += '\n' + sis[sis.index('SIS_ISR         ='):sis.index('macro sis900_read')]
        irq += sis[sis.index('SIS_IRQ_EVENTS ='):sis.index('sis900_init:')]
        mtd = (ROOT/'kernel/drivers/net/mtd80x.inc').read_text()
        irq += '\n' + mtd[mtd.index('MTD_ISR        ='):mtd.index('macro mtd_read')]
        irq += mtd[mtd.index('MTD_IRQ_EVENTS ='):mtd.index('mtd_init:')]
        via = (ROOT/'kernel/drivers/net/rhine.inc').read_text()
        irq += '\n' + via[via.index('RHINE_ISR ='):via.index('macro rhine_read')]
        irq += via[via.index('RHINE_LINK_CHANGE ='):via.index('rhine_init:')]
        msix = (ROOT/'kernel/drivers/platform/pci-msix.inc').read_text()
        for reg in ('r14','rdi','rcx'):
            msix = msix.replace(f'mov     {reg},PCI_MSIX_VA',f'lea     {reg},[rbp+0x2800]')
        igb = (ROOT/'kernel/drivers/net/i82576-irq.inc').read_text()
        src.write_text(api[api.index('macro app_enter'):] + ASM + msix + igb + irq)
        subprocess.run([assembler.resolve(), "-iInclude 'fasm2.inc'", src, blob], cwd=ROOT, check=True)
        mac = platform.system() == 'Darwin'
        stub, driver, exe = path/'intx.S', path/'main.c', path/'check'
        name = '_step' if mac else 'step'
        stub.write_text(f'.text\n.globl {name}\n{name}:\n.incbin "{blob}"\n')
        driver.write_text(DRIVER)
        subprocess.run(['clang', *(['-arch', 'x86_64'] if mac else []), stub, driver, '-o', exe], check=True)
        subprocess.run([exe], cwd=path, timeout=5, check=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('assembler', type=Path)
    check(parser.parse_args().assembler)
