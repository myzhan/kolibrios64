#!/usr/bin/env python3
"""Exercise native ACPI collection and ACPINFO formatting with synthetic MADTs."""
import argparse
import platform
from pathlib import Path
import struct
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
ASM = """use64
org 0x100400000
include 'user/common/acpi-info.inc'
K64BOOTINFO.rsdp_addr = 0
virtual at r14
acpi_info_count rd 1
acpi_info_records rb ACPI_INFO_LIMIT*ACPI_INFO_SIZE
end virtual
macro app_enter
end macro
macro app_leave
end macro
        push rbx
        push rbp
        push r12
        push r13
        push r14
        push r15
        mov r14,rdi
        mov r15,rsi
        call acpi_info_init
        mov rdi,[r15+16]
        lea r12,[acpi_info_records]
        mov r13d,[acpi_info_count]
.row:
        mov rsi,r12
        call format_record
        mov al,10
        stosb
        add r12,ACPI_INFO_SIZE
        dec r13d
        jnz .row
        mov rax,rdi
        sub rax,[r15+16]
        pop r15
        pop r14
        pop r13
        pop r12
        pop rbp
        pop rbx
        ret
acpi_root_table:
        mov rsi,[r15+8]
        mov ebx,8
        mov ecx,8
        clc
        ret
acpi_readable:
acpi_table:
        clc
        ret
include 'kernel/drivers/platform/acpi-info.inc'
include 'user/common/hardware-format.inc'
include 'user/common/decimal.inc'
include 'user/acpinfo/record.inc'
"""
DRIVER = """
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <assert.h>
extern size_t collect(void *,void *);
static uint8_t state[4+2048*48], text[2048*96], madt[65536];
int main(void) {
    uint8_t rsdp[20]="RSD PTR ",root[44]="XSDT";
    uint8_t *p=madt;
    void *info[]={rsdp,root,text};
    root[4]=44;
    memcpy(root+36,&p,8);
    unsigned n=fread(madt,1,sizeof madt,stdin);
    assert(n>=36);
    memcpy(madt+4,&n,4);
    size_t size=collect(state,info);
    assert(size<=sizeof text);
    return fwrite(text,1,size,stdout)!=size;
}
"""


def check(assembler):
    with tempfile.TemporaryDirectory() as tmp:
        path=Path(tmp)
        src, blob=path/'acpi.asm',path/'acpi.bin'
        src.write_text(ASM)
        subprocess.run([assembler.resolve(),"-iInclude 'fasm2.inc'",src,blob],cwd=ROOT,check=True)
        mac=platform.system()=='Darwin'
        stub, driver, exe=path/'acpi.S',path/'main.c',path/'check'
        name='_collect' if mac else 'collect'
        stub.write_text(f'.text\n.globl {name}\n{name}:\n.incbin "{blob}"\n')
        driver.write_text(DRIVER)
        subprocess.run(['clang',*(['-arch','x86_64'] if mac else []),stub,driver,'-o',exe],check=True)
        header=struct.pack('<4sIBB6s8s12xII',b'APIC',0,5,0,b'K64\nOS',b'TESTMADT',0xfee00000,1)

        def rows(data):
            output=subprocess.check_output([exe],input=data,timeout=5)
            lines=output.decode('ascii').splitlines()
            assert all(10<=len(line)<94 for line in lines)
            return [line[10:] for line in lines]

        cpu=struct.pack('<BBBBI',0,8,1,4,1)
        entries=(cpu+struct.pack('<BBBBII',1,12,2,0,0xfec00000,24)
                 +struct.pack('<BBBBIH',2,10,0,9,21,15)
                 +struct.pack('<BBHI',3,8,5,4)
                 +struct.pack('<BBBHB',4,6,255,0,1)
                 +struct.pack('<BBHQ',5,12,0,0x123456789abcdef0)
                 +struct.pack('<BBHI',99,8,0,0)
                 +struct.pack('<BBHIII',9,16,0,1025,1,257)
                 +struct.pack('<BBHIB3x',10,12,5,257,1))
        report=rows(header+entries)
        assert report[0].startswith('RSDP') and report[1].startswith('XSDT')
        assert 'K64.OS  TESTMADT   5' in report[2],report
        assert report[3:]==[
            'MADT  Local APIC base FEE00000  Flags 00000001',
            'Local APIC  CPU 1  APIC ID 4  enabled',
            'I/O APIC  ID 2  Base FEC00000  GSI base 24',
            'IRQ override  Bus 0  IRQ 9  GSI 21 low level',
            'NMI source  GSI 4 high edge',
            'APIC NMI  CPU 255  LINT 1 default default',
            'Local APIC address override  123456789ABCDEF0',
            'x2APIC  UID 257  APIC ID 1025  enabled',
            'x2APIC NMI  UID 257  LINT 1 high edge',
        ],report
        for data in (header[:40],header+b'\0',header+b'\0\0',header+b'\0\x02',header+cpu[:-1]):
            assert rows(data)[-1].startswith('Invalid')
        exact=rows(header+cpu*2044)
        assert len(exact)==2048 and exact[-1]==report[4]
        full=rows(header+cpu*2100)
        assert len(full)==2048 and full[-1]=='Report truncated'
        print('PASS native ACPI tables, interrupt routing, x2APIC, bounds and report text')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('assembler',type=Path)
    check(parser.parse_args().assembler)
