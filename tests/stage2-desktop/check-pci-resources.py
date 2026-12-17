#!/usr/bin/env python3
"""Exercise native PCI resource decoding and PCIDEV formatting with mock configuration space."""
import argparse
import platform
from pathlib import Path
import struct
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
ASM = """use64
org 0x100400000
include 'user/common/pci.inc'
        push rbx
        push rbp
        push r12
        push r13
        push r14
        push r15
        movq xmm5,rsi
        mov r15,rsi
        push rdx
        mov ebx,0x80021900
        test ecx,ecx
        jnz .driver
        mov eax,[r15]
        call pci_resources
        call pci_resource_caps
        movzx r13d,byte [rdi+PCI_RES_COUNT]
.report:
        mov r12,rdi
        pop rdi
        mov r14,rdi
        test r13d,r13d
        jz .empty
.row:
        mov r10,r12
        call format_resource
        mov al,10
        stosb
        add r12,PCI_RES_SIZE
        dec r13d
        jnz .row
.empty:
        mov rax,rdi
        sub rax,r14
        jmp .return
.driver:
        cmp ecx,3
        jae .extended
        cmp ecx,1
        jne .virtio
        call net_pci_wake
        setc al
        pop rdi
        stosb
        mov eax,1
        jmp .return
.virtio:
        mov edx,ebx
        mov ecx,VIRTIO_PCI_CAP_NOTIFY
        call virtio_pci_capability
        pop rdi
        stosd
        test eax,eax
        jnz .failure
        mov rax,rdx
        stosq
        mov eax,r8d
        stosd
        mov eax,r9d
        stosd
        mov eax,20
        jmp .return
.failure:
        mov eax,4
        jmp .return
.extended:
        cmp ecx,6
        jb .mapping
        push rcx
        mov eax,[r15]
        call pci_resources
        pop rbx
        cmp ebx,9
        jb .function
        mov byte [rdi+PCI_RES_KIND],PCI_RES_CAP
        mov byte [rdi+PCI_CAP_OFFSET],0x60
        cmp ebx,11
        jb .msi
        mov dword [rdi+PCI_CAP_HEADER],0x80180011
        mov byte [rdi+PCI_RES_FLAGS],PCI_CAP_MSI_ARMED or PCI_CAP_HAS_DATA
        mov dword [rdi+PCI_CAP_DATA],3
        mov dword [rdi+PCI_CAP_EXTRA],0x2003
        sub ebx,11
        mov [rdi+PCI_CAP_VECTORS],ebx
        jmp .one
.msi:
        mov dword [rdi+PCI_CAP_HEADER],0x00810005
        mov byte [rdi+PCI_RES_FLAGS],PCI_CAP_MSI_ARMED
        cmp ebx,9
        je .one
        or byte [rdi+PCI_RES_FLAGS],PCI_CAP_MSI_SEEN
.one:
        mov r13d,1
        jmp .report
.function:
        mov byte [rdi+PCI_RES_FLAGS],PCI_FUNC_ARI or PCI_FUNC_PARENT or PCI_FUNC_GSI
        cmp ebx,7
        jb .no_irq
        or byte [rdi+PCI_RES_FLAGS],PCI_FUNC_INTX_ARMED
        cmp ebx,8
        jb .no_irq
        or byte [rdi+PCI_RES_FLAGS],PCI_FUNC_INTX_SEEN
.no_irq:
        mov word [rdi+PCI_RES_GSI],143
        mov byte [rdi+PCI_RES_IRQ+1],3
        mov word [rdi+PCI_RES_PARENT],0x143
        mov r13d,1
        jmp .report
.mapping:
        cmp ecx,5
        je .remap
        cmp ecx,4
        jne .snapshot
        mov r8d,0xe
        call pci_find_ext_capability
        pop rdi
        stosd
        mov eax,4
        jmp .return
.remap:
        mov ecx,0x219
        mov edx,0x100
        mov r8d,4
        xor r10d,r10d
        call pci_ecam_access
        mov [rdi],eax
        mov ecx,0x219
        mov edx,0x102
        mov r8d,2
        mov r9d,0x9876
        mov r10d,1
        call pci_ecam_access
        mov [rdi+4],eax
        mov ecx,0x220
        mov edx,0x100
        mov r8d,4
        xor r10d,r10d
        call pci_ecam_access
        mov [rdi+8],eax
        mov ecx,0x101
        call pci_ecam_map_function
        mov [rdi+12],eax
        mov rsi,rdi
        pop rdi
        mov ecx,32
        rep movsb
        mov eax,32
        jmp .return
.snapshot:
        push 0x219
        push rdi
        mov rcx,rsp
        call app_h_pci_ext_caps
        add rsp,16
        mov r13d,eax
        jmp .report
.return:
        pop r15
        pop r14
        pop r13
        pop r12
        pop rbp
        pop rbx
        ret
K64_RUNTIME = 1
APP_EINVAL = -3
CPU_FRAME_RSI = 0
CPU_FRAME_RDX = 8
APP_ENOTSUP = -6
APP_EIO = -9
macro blk_enter
        app_enter
end macro
macro blk_leave
        app_leave
end macro
virtual at rdi+24
pci_ecam_mapped_page dq ?
pci_ecam_mcfg_entries dq ?
pci_ecam_mcfg_end dq ?
end virtual
acpi_find_table:
        lea rsi,[mcfg]
        mov ecx,60
        clc
        ret
mcfg:
        db 44 dup 0
        dq 0xe0000000
        dw 0
        db 2,2
        dd 0
vmm_unmap_page:
        inc dword [rdi+20]
        xor eax,eax
        ret
vmm_map_mmio:
        inc dword [rdi+16]
        xor eax,eax
        ret
fsys_check_range:
        cmp edx,PCI_EXT_BATCH
        jne .invalid
        xor eax,eax
        ret
.invalid:
        ud2
fsys_copy_to_user:
        push rsi
        push rdi
        mov rdi,rcx
        mov rsi,rdx
        mov ecx,r8d
        rep movsb
        pop rdi
        pop rsi
        xor eax,eax
        ret
pci_cfg_read:
        movzx edx,cl
        movq rax,xmm5
        mov eax,[rax+rdx]
        ret
pci_cfg_write:
        movq rax,xmm5
        movzx ecx,cl
        mov [rax+rcx],edx
        ret
pit_poll_delay:
        clc
        ret
include 'kernel/drivers/bus/pci-capabilities.inc'
include 'kernel/drivers/bus/pci-resources.inc'
include 'user/common/decimal.inc'
include 'user/common/hardware-format.inc'
include 'user/pcidev/resources.inc'
"""
DRIVER = """
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
extern size_t collect(void *,void *,void *,int);
int main(int argc, char **argv) {
    static uint8_t state[960*24+1], cfg[4096], text[960*96];
    int mode=argc>1?atoi(argv[1]):0;
    unsigned bytes=mode>=3?4096:256;
    unsigned end=mode>=3?960*24:56*24;
    assert(fread(cfg,1,bytes,stdin)==bytes);
    state[end]=0xa5;
    size_t size=collect(state,cfg,text,mode);
    if(mode==1) fwrite(cfg,1,bytes,stdout);
    assert(state[end]==0xa5 && size<=sizeof text);
    return fwrite(text,1,size,stdout)!=size;
}
"""


def check(assembler):
    with tempfile.TemporaryDirectory() as tmp:
        path=Path(tmp)
        src, blob=path/'pci.asm',path/'pci.bin'
        virtio=(ROOT/'kernel/drivers/bus/virtio-pci.inc').read_text()
        wake=(ROOT/'kernel/drivers/net/ethernet.inc').read_text()
        api=(ROOT/'kernel/app/api.inc').read_text()
        handler=(ROOT/'kernel/app/pci.inc').read_text()
        handler=handler[handler.index('app_h_pci_ext_caps:'):].replace(
            'mov     rsi,PCI_ECAM_VA','movq    rsi,xmm5')
        handler=handler.replace('../drivers/bus/', 'kernel/drivers/bus/')
        ecam=(ROOT/'kernel/drivers/bus/pci-ecam.inc').read_text()
        ecam=ecam.replace('mov     rdx,PCI_ECAM_VA','movq    rdx,xmm5')
        src.write_text(api[api.index('macro app_enter'):]+ASM+ecam+handler+"\nMM_ENOTSUP = -1\n"+
                       virtio[:virtio.index("virtio_pci_map_registers:")]+
                       wake[wake.index("net_pci_wake:"):wake.index("net_no_ops:")])
        subprocess.run([assembler.resolve(),"-iInclude 'fasm2.inc'",src,blob],cwd=ROOT,check=True)
        mac=platform.system()=='Darwin'
        stub, driver, exe=path/'pci.S',path/'main.c',path/'check'
        name='_collect' if mac else 'collect'
        stub.write_text(f'.text\n.globl {name}\n{name}:\n.incbin "{blob}"\n')
        driver.write_text(DRIVER)
        subprocess.run(['clang',*(['-arch','x86_64'] if mac else []),stub,driver,'-o',exe],check=True)

        def rows(regs):
            cfg=bytearray(256)
            for offset,value in {0:0x56781234,0x3c:0x10b,**regs}.items():
                struct.pack_into('<I',cfg,offset,value)
            lines=subprocess.check_output([exe],input=cfg,timeout=5).decode().splitlines()
            assert all(line.startswith('02:03.1  ') and len(line)<=76 for line in lines),lines
            return [line[9:] for line in lines]

        endpoint=rows({4:2,12:0x800000,16:0x100c,20:3,24:0xc001,32:6,36:4,48:0x80000000})
        assert endpoint==[
            '1234:5678  CMD 0002  IRQ/pin 0B/01',
            'BAR0 MMIO64 pref 0000000300001000',
            'BAR2 IO 000000000000C000 disabled',
            'ROM 0000000080000000 disabled',
        ],endpoint
        full=rows({4:3,48:0x80000001,**{16+i*4:(i+1)*4096 for i in range(6)}})
        assert len(full)==8 and full[-1]=='ROM 0000000080000000',full
        bridge={4:3,12:0x810000,24:0x080302,28:0x3121,32:0x9ff09000,
                36:0x1ff11001,40:5,44:6,48:0x00030002,56:0x90000001}
        report=rows(bridge)
        assert report==[
            '1234:5678  CMD 0003  IRQ/pin 0B/01  buses 02>03-08',
            'ROM 0000000090000000',
            'Window IO 0000000000022000-0000000000033FFF',
            'Window MMIO32 0000000090000000-000000009FFFFFFF',
            'Window MMIO64 pref 0000000510000000-000000061FFFFFFF',
        ],report
        assert len(rows({**bridge,28:0x3021,32:0xfff0,36:0x1001}))==2
        assert len(rows({12:0x20000,16:0x1000}))==1
        chain={4:1<<20,0x34:0x41,0x40:0x5001,0x44:0x103,
               0x50:0x00956005,0x60:0xc0077011,0x64:0x1002,0x68:0x2004,
               0x70:0x00429010,0x7c:0x104,0x80:0x00830000,
               0x90:0xa00d,0x94:0xabcd8086,0xa0:0x01104009}
        caps=rows(chain)
        assert caps[1:]==[
            'Cap @40 Power management D3 PME enabled',
            'Cap @50 MSI vectors 2/4 64-bit on',
            'Cap @60 MSI-X 8 BAR2+00001000 PBA 4+00002000 masked on',
            'Cap @70 PCIe v2 type 4 link Gen3 x8 max Gen4 x16',
            'Cap @90 Subsystem 8086:ABCD',
            'Cap @A0 Vendor length 16',
        ],caps
        assert len(rows({**chain,4:0}))==1
        assert len(rows({**chain,0x40:0xffff}))==1
        assert rows({**chain,12:2<<16,0x14:0xfc,0xfc:0xfc01})[1:]==[
            'Cap @FC Power management']
        assert rows({**chain,0x34:0xf8,0xf8:0x7ff0011})[1:]==[
            'Cap @F8 MSI-X 2048 disabled']
        assert rows({**chain,0x40:0x00910010})[1:]==['Cap @40 PCIe v1 type 9']
        dense={n:(((n+4)&255)<<8)|3 for n in range(64,256,4)}
        assert len(rows({4:1<<20,0x34:64,**dense,48:0x80000001,
                         **{16+i*4:(i+1)*4096 for i in range(6)}}))==56
        def driver_result(mode,regs):
            cfg=bytearray(4096 if mode>=3 else 256)
            for offset,value in {4:1<<20,0x34:0x40,**regs}.items():
                struct.pack_into('<I',cfg,offset,value)
            return subprocess.check_output([exe,str(mode)],input=cfg,timeout=5)

        wake=driver_result(1,{0x40:0x6005,0x60:1,0x64:0x82008103})
        assert wake[-1]==0 and struct.unpack_from('<I',wake,0x64)[0]==0x82000000
        assert driver_result(1,{0x40:0xfc05,0xfc:1})[-1]==1
        notify={16:0x2004,20:2,0x40:0x01106009,0x60:0x02140009,
                0x64:0,0x68:0x300,0x6c:0x80}
        assert struct.unpack('<IQII',driver_result(2,notify))==(0,0x200002300,128,0x80021960)
        for invalid in ({0x64:1},{0x60:0x02100009},{0x40:0x01104009}):
            assert driver_result(2,{**notify,**invalid})==bytes([255])*4
        def extended(regs):
            lines=driver_result(3,regs).decode().splitlines()
            assert all(line.startswith('02:03.1  ') and len(line)<=76 for line in lines),lines
            return [line[9:] for line in lines]

        ext={0x100:0x14020001,0x104:0x800,0x110:0x40,
             0x140:0x16010003,0x144:0x89abcdef,0x148:0x01234567,
             0x160:0x1701000d,0x164:0x00030007,
             0x170:0x1801000e,0x174:0x4100,
             0x180:0x1c010010,0x188:1,0x18c:0x04000000,0x190:16,0x198:0x98760000,
             0x1c0:0x1e010015,0x1c4:0x1ff0,0x1c8:0x802,
             0x1e0:0x1001abcd}
        result=extended(ext)
        assert result==[
            'Ext @0100 v2 AER uncorrectable 00000800 correctable 00000040',
            'Ext @0140 v1 Device serial 0123456789ABCDEF',
            'Ext @0160 v1 ACS capability 0007 control 0003',
            'Ext @0170 v1 ARI next function 65',
            'Ext @0180 v1 SR-IOV VFs 16/1024 VF device 9876 on',
            'Ext @01C0 v1 Resizable BAR2 size 256 MiB mask 000001FF',
            'Ext @01E0 v1 ID ABCD',
        ],result
        assert driver_result(4,ext)==struct.pack('<I',0x170)
        assert driver_result(4,{0x100:0x10010001})==bytes(4)
        assert extended({0x100:0xffffffff})==extended({})==[]
        assert extended({0x100:0xffc10004,0xffc:0x0010010})[-1]=='Ext @0FFC v1 ID 0010'
        assert len(extended({n:(((n+4)&4095)<<20)|0x10004 for n in range(256,4096,4)}))==960
        assert driver_result(6,{0:0x56781234}).decode().strip().endswith('INTC GSI 143 via 01:08.3  ARI fn 25')
        assert b'INTC GSI 143 armed via' in driver_result(7,{0:0x56781234})
        assert b'INTC GSI 143 seen via' in driver_result(8,{0:0x56781234})
        assert b'MSI vectors 1/1 64-bit armed' in driver_result(9,{})
        assert b'MSI vectors 1/1 64-bit seen' in driver_result(10,{})
        assert b'MSI-X 25 BAR3+00000000 PBA 3+00002000 armed' in driver_result(11,{})
        assert b'MSI-X 25 BAR3+00000000 PBA 3+00002000 RX TX link' in driver_result(18,{})
        remap=driver_result(5,{0x100:0x12345678})
        assert struct.unpack('<IIIiIIQ',remap)==(0x12345678,0,0x98765678,-6,2,1,0xe0220000)
        print('PASS PCI resources, network PM, VirtIO, PCIe capability chains and extended reports')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('assembler',type=Path)
    check(parser.parse_args().assembler)
