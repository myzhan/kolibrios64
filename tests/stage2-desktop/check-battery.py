#!/usr/bin/env python3
"""Check ACPI battery sampling and the two native power displays."""
import argparse
import ctypes
import itertools
import os
import platform
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

here = Path(__file__).resolve().parent
hw = runpy.run_path(str(here/'check-hardware-boot.py'))
root = hw['REPO']


def package(data):
    n = len(data)+2
    return (bytes([n-1]) if n <= 64 else bytes([64 | (n & 15), n >> 4])) + data


def number(x):
    return b'\x0c'+struct.pack('<I', x)


def items(*values):
    return b'\x12'+package(bytes([len(values)])+b''.join(
        number(v) if isinstance(v, int) else v for v in values))


def method(name, value):
    return b'\x14'+package(name+b'\0\xa4'+value)


def device(name, data):
    return b'\x5b\x82'+package(name+data)


def store(index, value, target=b'BSTA'):
    return b'\x70'+value+b'\x88'+target+number(index)+b'\0'


def battery(index, status, extra=b'', updates=b'', returned=b'BSTA'):
    info = [0, 67000, 60000, 1, 11000, 6000, 3000]
    strings = [b'\x0dtest\0']*4
    if index:
        hid = b'\x0dPNP0C0A\0'
        data = method(b'_BIX', items(0, *info, *([1]*8), *strings))
    else:
        hid = number(0x0a0cd041)
        data = b'\x08_BIF'+items(*info, 1, 1, *strings)
    return device(f'BAT{index}'.encode(), b'\x08_HID'+hid+extra+data+
                  b'\x08BSTA'+status+b'\x14'+package(b'_BST\0'+updates+b'\xa4'+returned))


def ec_fixture(*, data=0x62, command=0x66, fixed=False, lock=0, status=15,
               offset=0x20, size=13, access=1, suffix=b'', hid=None, resources=None, child_device=True, split=False):
    def port(n):
        if fixed:
            return struct.pack('<BHB',0x4b,n,1)
        return struct.pack('<BBHHBB',0x47,1,n,n,1,1)
    if resources is None:
        resources = port(data)+port(command)+b'\x79\0'
    crs = b'\x08_CRS\x11'+package(number(len(resources))+resources)
    region = b'\x5b\x80ECRG\x03'+number(offset)+number(size)
    fields = b'\x5b\x81'+package(b'ECRG'+bytes([access])+b'STAT\x08RATE\x20RMNG\x20VOLT\x20')
    # Both presence and state use the same hardware byte.
    sta = b'\x14'+package(b'_STA\0\xa0'+package(b'\x7bSTAT'+number(16)+b'\0\xa4'+number(31))+
                          b'\xa4'+number(15))
    updates = (store(0,b'\x7bSTAT'+number(3)+b'\0')+
               store(1,b'\x77RATE'+number(10)+b'\0')+
               store(2,b'\x78RMNG'+number(2)+b'\0\0')+
               store(3,b'\x72VOLT'+number(100)+b'\0'))
    child = battery(0,items(0,0,0,0),sta,updates)
    if split:
        # Separate namespace additions, including a method returning a
        # named resource buffer and a battery outside the EC subtree.
        prefix=b'\\\x2f\x03_SB_EC00'
        # Reconstruct packages after replacing names so AML lengths match.
        def scoped(path,body):
            return b'\x10'+package(path+body)
        client=battery(0,items(0,0,0,0),
                       method(b'_STA',b'\x7d'+prefix+b'STAT'+number(15)+b'\0'),
                       b''.join(store(i,value) for i,value in enumerate((
                           b'\x7b'+prefix+b'STAT'+number(3)+b'\0',
                           b'\x77'+prefix+b'RATE'+number(10)+b'\0',
                           b'\x78'+prefix+b'RMNG'+number(2)+b'\0\0',
                           b'\x72'+prefix+b'VOLT'+number(100)+b'\0'))))
        region=b'\x08ECBS'+number(offset)+b'\x08ECSZ'+number(size)+b'\x5b\x80ECRG\x03ECBSECSZ'
        controller=device(b'EC00',b'\x08_HID'+number(0x090cd041)+method(b'_CRS',b'RBUF')+
                          crs.replace(b'_CRS',b'RVAL',1)+b'\x06RVALRBUF\x08_GLK'+number(lock))
        return (scoped(b'\\_SB_',client),scoped(b'\\._SB_EC00',fields),
                scoped(b'\\._SB_EC00',region),scoped(b'\\_SB_',controller))
    return device(b'EC00',b'\x08_HID'+(hid or number(0x090cd041))+crs+
                  b'\x08_STA'+number(status)+region+fields+(child if child_device else b'')+
                  b'\x08_GLK'+number(lock)+suffix)


def ssdt(path, devices):
    data = b'\x10'+package(b'\\_SB_'+devices)
    header = struct.pack('<4sIBB6s8sI4sI', b'SSDT', 36+len(data), 2, 0,
                         b'K64OS ', path.stem.encode(), 1, b'K64 ', 1)
    table = bytearray(header+data)
    table[9] = -sum(table) & 255
    path.write_bytes(table)
    return path


def check_nvs(art):
    # Use the same C reader with a mutable stand-in for a firmware NVS page.
    shim = art/'nvs.c'
    shim.write_text("""
#include "acpi-battery.c"
U pci_isa_gsi(U irq) {return irq;}
Byte page[64];
U reads[64];
Byte ec[256];
U ec_reads,ec_fail=256;
U battery_ec_byte(U address) {
    if(address>=256) __builtin_trap();
    ec_reads++;
    return address==ec_fail?UNKNOWN:ec[address];
}
int battery_nvs(U addr,U size) {
    return addr>=4096 && (L)addr+size<=4160;
}
U battery_nvs_byte(U addr) {
    if(!battery_nvs(addr,1)) __builtin_trap();
    reads[addr-4096]++;
    return page[addr-4096];
}
""")
    lib = art/'nvs.so'
    subprocess.run(['clang','-std=c11','-shared','-fPIC','-O2','-I',
                    root/'kernel/drivers/platform',shim,'-o',lib],check=True)
    reader = ctypes.CDLL(str(lib))
    page = (ctypes.c_ubyte*64).in_dll(reader, 'page')
    reads = (ctypes.c_uint32*64).in_dll(reader, 'reads')
    reader.battery_parse.restype = None
    reader.battery_parse.argtypes = [ctypes.c_void_p,ctypes.c_void_p,ctypes.c_uint32]
    reader.battery_sample.argtypes = [ctypes.c_void_p,ctypes.c_uint32,ctypes.c_void_p]
    result = (ctypes.c_uint32*14)()
    unknown = 0xffffffff

    def fixture(address):
        region = b'\x5b\x80BREG\0'+number(address)+number(64)
        fields = b'\x5b\x81'+package(b'BREG\x01STAT\x08RATE\x20RMNG\x20VOLT\x20')
        updates = b''.join(store(i, field) for i,field in
                           enumerate((b'STAT',b'RATE',b'RMNG',b'VOLT')))
        return battery(0,b'\x12'+package(b'\x04'),region+fields,updates)

    def parse(*tables):
        reg = ctypes.create_string_buffer(81920)
        blobs = [ctypes.create_string_buffer(data) for data in tables]
        spans = (ctypes.c_void_p*(2*len(tables)))()
        for i,blob in enumerate(blobs):
            spans[2*i]=ctypes.addressof(blob)
            spans[2*i+1]=ctypes.addressof(blob)+len(tables[i])
        reader.battery_parse(reg,spans,len(tables))
        assert reader.battery_sample(reg,0,result)==0
        return reg

    aml = fixture(4096)
    named=aml.replace(b'BREG\0'+number(4096)+number(64),
                      b'BREG\0BASE'+number(64)+b'\xa3')
    struct.pack_into('<BIII',page,0,1,12000,30000,11000)
    parse(b'\x08ADDR'+number(4096)+b'\x06ADDRBASE'+named)
    assert result[3:6]==[1,50,150],result[:]
    parse(b'\x08ADDR'+number(4097)+b'\x06ADDRBASE'+named)
    assert result[3:6]==[unknown]*3
    parse(b'\x08BASELOOP\x08LOOPBASE'+named)
    assert result[3:6]==[unknown]*3
    for size in range(len(aml)):
        parse(aml[:size])
        assert result[0]==0
    reg = parse(aml)
    for state,rate,left,percent,minutes in [
            (1,12000,30000,50,150),(1,0,6000,10,unknown),
            (2,5000,61000,100,unknown),(5,1000,0,0,0),
            (1,1,unknown,unknown,unknown)]:
        struct.pack_into('<BIII',page,0,state,rate,left,11000)
        assert reader.battery_sample(reg,0,result)==0
        assert result[3:10]==[state,percent,minutes,left,60000,rate,11000],result[:]
    assert reader.battery_sample(reg,1,result)==-3
    for invalid in [store(4,number(1)),store(2,number(1),b'BOTH'),
                    store(2,number(1))[:-1],store(2,b'MISS'),
                    store(2,number(1))*33,store(2,number(1))+b'\xa3']:
        parse(battery(0,items(1,100,100,100),updates=invalid))
        assert result[3:6]==[unknown]*3,invalid
    parse(battery(0,items(1,12000,0,11000),
                  updates=store(2,number(6000))+store(2,number(30000))))
    assert result[3:6]==[1,50,150]
    parse(fixture(4097))
    assert result[3:6]==[unknown]*3
    parse(battery(0,items(1,1,1,1),method(b'_STA',number(15))))
    assert result[0]==1 and result[2]==0

    # AML methods combine mutable fields, a branch, temporary integer slots
    # and a private package. Only the chosen branch contributes errors.
    region = b'\x5b\x80BREG\0'+number(4096)+number(64)
    fields = b'\x5b\x81'+package(b'BREG\x01STAT\x08RATE\x20RMNG\x20VOLT\x20')
    mask = b'\x7bSTAT'+number(3)+b'\0'
    present = b'\x7bSTAT'+number(16)+b'\0'
    sta = b'\x14'+package(b'_STA\0\xa0'+package(present+b'\xa4'+number(31))+
                          b'\xa1'+package(b'\xa4'+number(15)))
    updates = (b'\x70'+mask+b'\x60'+b'\x70\x77RATE'+number(10)+b'\0\x61'+
               b'\x70'+items(0,0,0,0)+b'\x62'+
               store(0,b'\x60',b'\x62')+store(1,b'\x61',b'\x62')+
               store(2,b'\x78RMNG'+number(2)+b'\0\0',b'\x62')+
               store(3,b'\x72VOLT'+number(100)+b'\0',b'\x62'))
    dynamic = battery(0,items(0,0,0,0),region+fields+sta,updates,returned=b'\x62')
    struct.pack_into('<BIII',page,0,17,1200,60000,10900)
    reg = parse(dynamic)
    assert result[2:10]==[1,1,50,150,30000,60000,12000,11000],result[:]
    page[0]=1
    before_reads=reads[:]
    reader.battery_sample(reg,0,result)
    assert result[2]==0 and reads[0]==before_reads[0]+1 and reads[1:]==before_reads[1:]
    struct.pack_into('<BIII',page,0,18,800,42000,11100)
    reader.battery_sample(reg,0,result)
    assert result[2:10]==[1,2,35,unknown,21000,60000,8000,11200],result[:]

    # Two separate tables share the registry, not temporary locals or AML pointers.
    compare = b'\x94VOLT'+number(11000)
    status = b'\x14'+package(b'_PSR\0\xa0'+package(compare+b'\xa4\x01')+b'\xa4\x00')
    adapter = device(b'AC00', b'\x08_HID\x0dACPI0003\0'+region+fields+status)
    reg=parse(dynamic,adapter)
    reader.battery_sample(reg,0,result)
    assert result[1:5]==[1,1,2,35],result[:]
    struct.pack_into('<I',page,9,10000)
    reader.battery_sample(reg,0,result)
    assert result[1:5]==[0,1,2,35] and result[9]==10100,result[:]

    logical = device(b'AC01', b'\x08_HID\x0dACPI0003\0'+region+fields+method(b'_PSR',compare))
    ac = parse(logical)
    assert result[0:2]==[0,0]
    struct.pack_into('<I',page,9,11100)
    reader.battery_sample(ac,0,result)
    assert result[0:2]==[0,1]
    reg=parse(dynamic,adapter,dynamic)
    before_reads=reads[:]
    reader.battery_sample(reg,1,result)
    assert reads[0]-before_reads[0]==2 and reads[1]-before_reads[1]==1
    assert result[0:5]==[2,1,1,2,35],result[:]

    ratio = store(1,b'\x78RMNGRATE\0\0')
    reg = parse(battery(0,items(1,100,30000,11000),region+fields,ratio))
    assert result[8]==52
    struct.pack_into('<I',page,1,0)
    reader.battery_sample(reg,0,result)
    assert result[3:6]==[1,50,unknown] and result[8]==unknown
    bad_terms = (b'\x60', b'\x72RATE\x01STAT', b'\x78RATE\x01\0STAT',
                 b'\x92'*14+b'\x01', b'\x72RATE', b'\x70RATESTAT')
    before = bytes(page)
    for term in bad_terms:
        parse(battery(0,items(1,1,1,1),region+fields,store(1,term)))
        assert result[3:6]==[unknown]*3 and bytes(page)==before,term
    for bad in (updates+b'\x70\x01\x62',updates+store(0,number(1),b'\x61')):
        parse(battery(0,items(1,1,1,1),region+fields,bad,returned=b'\x62'))
        assert result[3:6]==[unknown]*3
    # A failed expression must release its operations for later devices.
    broken=battery(0,items(0,0,0,0),region+fields,
                   store(0,mask)*30+store(4,number(1)))
    reg=parse(*([broken]*7),dynamic)
    assert reader.battery_sample(reg,7,result)==0 and result[4]==35,result[:]
    ec = (ctypes.c_ubyte*256).in_dll(reader,'ec')
    transactions = ctypes.c_uint.in_dll(reader,'ec_reads')
    fail = ctypes.c_uint.in_dll(reader,'ec_fail')
    for fixed in (False, True):
        struct.pack_into('<BIII',ec,32,17,1200,60000,10900)
        transactions.value=0
        reg=parse(ec_fixture(fixed=fixed,hid=b'\x0dPNP0C09\0' if fixed else None))
        assert result[2:10]==[1,1,50,150,30000,60000,12000,11000],result[:]
        assert transactions.value==13
        ec[32]=1
        reader.battery_sample(reg,0,result)
        assert result[2]==0 and transactions.value==14
        ec[32]=18
        fail.value=34
        reader.battery_sample(reg,0,result)
        assert transactions.value==17 and result[2:4]==[1,2] and result[8]==unknown
        fail.value=256
        reader.battery_sample(reg,0,result)
        assert result[8]==12000
    for params in (dict(lock=1),dict(status=0),dict(data=0x60),dict(command=0x64),
                   dict(hid=b'\x0dPNP0C08\0'),dict(resources=b'\x4b\x62\0\1'),
                   dict(access=0x11),dict(access=2),dict(offset=250),dict(suffix=b'\xfe')):
        transactions.value=0
        parse(ec_fixture(**params))
        assert transactions.value==0 and result[2]==unknown,(params,result[:])
    transactions.value=0
    reg=parse(ec_fixture()+ec_fixture())
    assert transactions.value==0 and result[0]==2 and result[2]==unknown,result[:]
    # An EC declared before its clients may also be in a different table.
    root_scope = lambda body: b'\x10'+package(b'\\_SB_'+body)
    exported=root_scope(ec_fixture(child_device=False))
    ec[32]=17
    for prefix in (b'\\\x2f\x03_SB_EC00',b'^.EC00'):
        reg=parse(exported)
        assert result[0]==0
        client=root_scope(battery(0,items(1,1,1,1),updates=store(2,prefix+b'RMNG')))
        for tables in ((exported,client),(client,exported),(client+exported,),(exported+client,)):
            parse(*tables)
            assert result[6]==60000,(prefix,result[:])
    for prefix in (b'\\\x2f\x03_SB_EC01', b'\\.EC00', b'^.WRNG', b'^^^.EC00'):
        transactions.value=0
        parse(exported+root_scope(battery(0,items(1,1,1,1),updates=store(2,prefix+b'RMNG'))))
        assert transactions.value==0 and result[6]==unknown
    # All 24 orderings must expose one battery, with no duplicate reads.
    split=ec_fixture(split=True)
    struct.pack_into('<BIII',ec,32,17,1200,60000,10900)
    for tables in itertools.permutations(split):
        transactions.value=0
        parse(*tables)
        assert result[0]==1 and result[2:10]==[1,1,50,150,30000,60000,12000,11000],result[:]
        assert transactions.value==13
    parse(*split, *([b'\xa3']*29))
    assert result[4]==50
    parse(*split, *([b'\xa3']*30))
    assert result[0]==0
    override=b'\x10'+package(b'\\._SB_EC00\x08_GLK\x01')
    for invalid in (split[1],split[2],split[3],override):
        transactions.value=0
        parse(*split,invalid)
        assert transactions.value==0 and result[2]==unknown,result[:]
    return dynamic


def check_native(art, assembler, aml):
    # Execute the shipped fasm2 include through the SysV ABI, including on
    # arm64 macOS via the same x86-64 runner as the WebView host checks.
    src, blob = art/'battery.asm', art/'battery.bin'
    routing=(root/'kernel/drivers/platform/acpi-pci-routing.inc').read_text()
    src.write_text("""use64
org 0x100400000
        cmp edx,-2
        jne .lookup
        mov edx,r9d
        sub rsp,8
        call pci_prt_resolve
        add rsp,8
        shr rax,32
        ret
.lookup:
        cmp edx,-1
        jne .battery
        mov edx,r9d
        jmp pci_prt_resolve
.battery:
        test edx,edx
        jnz .parse
        mov edi,32
        mov r8d,0xffffffff
        jmp acpi_ec_read
.parse:
        push rbx
        push r12
        push r13
        push r14
        push r15
        push rcx
        sub rsp,8
        mov r14,rdi
        mov r15,rsi
        call battery_collect_tables
        mov rdi,r14
        xor esi,esi
        add rsp,8
        pop rdx
        pop r15
        pop r14
        pop r13
        pop r12
        pop rbx
        jmp battery_sample
; Mock only the verified firmware table lookup. Use the actual boot
; collector to strip headers, select X_DSDT and enforce the SSDT limit.
acpi_find_table:
        cmp ecx,'FACP'
        jne ec_fault
        cmp qword [r15+140],0
        je missing_table
        mov rsi,r15
        mov ecx,148
        clc
        ret
acpi_find_nth_table:
        cmp ecx,'SSDT'
        jne ec_fault
        cmp edx,[r15+148]
        jae missing_table
        mov rsi,[r15+152+rdx*8]
        mov edi,ecx
acpi_table:
        cmp edi,[rsi]
        jne ec_fault
        mov ecx,[rsi+4]
        clc
        ret
missing_table:
        stc
        ret
include 'kernel/drivers/platform/acpi-battery-tables.inc'
battery_nvs:
        xor eax,eax
        cmp edi,4096
        jne .out
        cmp esi,64
        sete al
.out:
        ret
battery_nvs_byte:
        sub edi,4096
        cmp edi,64
        jae .bad
        lea rax,[fixture]
        movzx eax,byte [rax+rdi]
        ret
.bad:
        ud2
; No I/O instructions in the host fixture. Validate command, address, the
; wait for IBF to clear, and the wait for OBF before returning a byte.
battery_ec_byte:
        push 0
        mov rsi,rsp
        mov r8d,0xffffffff
        call acpi_ec_read
        pop rsi
        ret
acpi_ec_status:
        cmp byte [rsi+3],1
        je .pending
        cmp byte [rsi+2],1
        je .busy
        cmp byte [rsi+2],3
        je .waiting
        cmp byte [rsi+2],4
        je .pending
        xor eax,eax
        ret
.busy:
        cmp byte [rsi+3],2
        je .stuck
        inc byte [rsi+2]
.stuck:
        mov al,2
        ret
.waiting:
        cmp byte [rsi+3],3
        je .stuck
        inc byte [rsi+2]
        xor eax,eax
        ret
.pending:
        mov al,1
        ret
acpi_ec_command:
        cmp byte [rsi+2],0
        jne ec_fault
        cmp al,0x80
        jne ec_fault
        inc byte [rsi+2]
        ret
acpi_ec_address:
        cmp byte [rsi+2],2
        jne ec_fault
        cmp al,dil
        jne ec_fault
        inc byte [rsi+2]
        ret
acpi_ec_data:
        cmp byte [rsi+2],4
        jne ec_fault
        lea eax,[rdi-32]
        cmp eax,13
        jae ec_fault
        lea rdx,[fixture]
        mov al,[rdx+rax]
        inc byte [rsi+2]
        ret
ec_fault:
        ud2
include 'kernel/drivers/platform/acpi-ec-read.inc'
fixture db 17
        dd 1200,60000,10900
        rb 51
include 'user/common/acpi-info.inc'
acpi_info_count dd 3
acpi_info_records:
        dd ACPI_INFO_ENTRY,0
        db 2,10,0,11
        dd 43
        db 32 dup 0
        dd ACPI_INFO_ENTRY,0
        db 2,10,0,9
        dd 50
        db 32 dup 0
        dd ACPI_INFO_ENTRY,0
        db 2,10,0,9
        dd 51
        db 32 dup 0
"""+routing[routing.index('pci_isa_gsi:'):]+"""
include 'kernel/drivers/platform/acpi-battery-core.inc'
""")
    subprocess.run([assembler.resolve(), "-iInclude 'fasm2.inc'", src, blob], cwd=root, check=True)
    mac = platform.system() == 'Darwin'
    entry = '_check_battery' if mac else 'check_battery'
    stub, driver, exe = art/'battery.S', art/'runner.c', art/'runner'
    stub.write_text(f'.text\n.globl {entry}\n{entry}:\n.incbin "{blob}"\n')
    driver.write_text("""
#include <stdint.h>
#include <stdio.h>
#include <assert.h>
#include <string.h>
extern int check_battery(void *, const void *, unsigned, void *,...);
static uint64_t registry[81920/8];
static unsigned char aml[4096];
int main(int argc,char **argv) {
    uint32_t out[14];
    unsigned char bus[4]={1,0,0,0};
    assert(check_battery(0,bus,0,0)==-1 && bus[0]==1 && !bus[2]);
    bus[0]=0;
    bus[3]=1;
    assert(check_battery(0,bus,0,0)==-1 && !bus[0] && !bus[1] && !bus[2]);
    bus[3]=0;
    assert(check_battery(0,bus,0,0)==17 && !bus[0] && !bus[1] && bus[2]==5);
    for(int phase=2;phase<=3;phase++) {
        bus[1]=bus[2]=0;
        bus[3]=phase;
        assert(check_battery(0,bus,0,0)==-1 && !bus[0] && bus[1]);
        bus[2]=bus[3]=0;
        assert(check_battery(0,bus,0,0)==-1 && !bus[0] && !bus[2]);
    }
    unsigned n=fread(aml,1,sizeof aml,stdin);
    struct {
        unsigned char fadt[148];
        uint32_t extensions;
        const unsigned char *ssdt[33];
    } tables={0};
    unsigned count=0;
    for(unsigned at=0;at<n;) {
        assert(n-at>=2 && count<34);
        unsigned len=aml[at]+256*aml[at+1];
        at+=2;
        assert(len<=n-at);
        const unsigned char *table=aml+at;
        if(!count) {
            if(len) memcpy(tables.fadt+140,&table,sizeof table);
        } else tables.ssdt[tables.extensions++]=table;
        at+=len;
        count++;
    }
    if(check_battery(registry,&tables,count,out)) return 1;
    if(argc>1) {
        uint32_t parent[256]={0};
        uint64_t ari[4]={0};
        parent[2]=0x20+1;
        parent[3]=0x210+1;
        for(unsigned i=0;i<4;i++) {
            ari[0]=i==1?8:0;
            if(i==3) parent[2]=UINT32_MAX;
            out[i]=check_battery(registry,(const void *)0x318,-1,parent,ari,i==2?5:1);
        }
        parent[2]=0x21;
        out[4]=check_battery(registry,(const void *)0x318,-2,parent,ari,1);
        return fwrite(out,4,5,stdout)!=5;
    }
    return fwrite(out,4,14,stdout)!=14;
}
""")
    arch = ['-arch','x86_64'] if mac else []
    subprocess.run(['clang',*arch,stub,driver,'-o',exe],check=True)
    split=ec_fixture(split=True)
    # The 33rd SSDT conflicts with the EC and must not be collected.
    limit=split[:3]+(b'\xa3',)*29+split[3:]+split[3:]
    for tables in ((aml,),(ec_fixture(),),split,split[::-1],(None,)+split,limit):
        data=bytearray()
        for i,t in enumerate(tables):
            raw=b'' if t is None else struct.pack('<4sI28x',b'SSDT' if i else b'DSDT',len(t)+36)+t
            data.extend(struct.pack('<H',len(raw))+raw)
        sample = struct.unpack('<14I',subprocess.check_output([exe],input=data,timeout=5))
        assert sample == (1,0xffffffff,1,1,50,150,30000,60000,12000,11000,0,67000,6000,3000),sample


    missing=0xffffffff
    def route(*tables,direct_flag=None):
        data=bytearray()
        for i,t in enumerate(tables):
            raw=struct.pack('<4sI28x',b'SSDT' if i else b'DSDT',len(t)+36)+t
            data.extend(struct.pack('<H',len(raw))+raw)
        values=struct.unpack('<5I',subprocess.check_output([exe,'route'],input=data,timeout=5))
        assert values[2:4]==(missing,missing),values
        if direct_flag is not None: assert values[4]==direct_flag,values
        return values[:2]

    def root_bus(*rows,extra=b''):
        return device(b'PCI0',b'\x08_HID'+number(0x080ad041)+
                      method(b'_PRT',b'PRTA')+b'\x08PRTA'+items(*rows)+extra)

    def link(buf):
        return device(b'LNKA',b'\x08_HID'+number(0x0f0cd041)+
                      b'\x08_CRS\x11'+package(number(len(buf))+buf))

    direct=items(0x4ffff,1,0,19)
    secondary=items(0x4ffff,2,0,20)
    assert route(root_bus(direct,secondary),direct_flag=1)==(19,20)
    child=device(b'RP01',b'\x08_ADR'+number(0x40000)+
                 b'\x08_PRT'+items(items(0x2ffff,3,0,66)))
    assert route(root_bus(direct,secondary,extra=child))==(66,20)
    referred=items(0x4ffff,1,b'\\LNKA',0)
    irq=link(b'\x22\x00\x08\x79\x00')
    xirq=link(b'\x89\x06\x00\x01\x01'+struct.pack('<I',144)+b'\x79\x00')
    assert route(root_bus(referred),irq,direct_flag=0)==(43,missing)
    assert route(root_bus(referred),link(b'\x22\x00\x02\x79\x00'))==(missing,missing)
    assert route(root_bus(referred),link(b'\x22\x00\x04\x79\x00'))==(10,missing)
    assert route(root_bus(items(0x4ffff,1,0,11)))==(11,missing)
    blocked=device(b'RP01',b'\x08_ADR'+number(0x40000)+method(b'_PRT',b'UNKN'))
    assert route(root_bus(direct,extra=blocked))==(missing,missing)
    assert route(xirq,root_bus(referred))==(144,missing)
    assert route(root_bus(referred),link(b'\x22\x03\x00\x79\x00'))==(missing,missing)
    assert route(root_bus(direct,items(0x4ffff,1,0,33)))==(missing,missing)
    assert route(root_bus(direct,items(0x4ffff,4,0,33)))==(missing,missing)
    assert route(root_bus(direct,extra=b'\x08_SEG'+number(1)))==(missing,missing)
    assert route(root_bus(direct),root_bus(secondary))==(missing,missing)
    print('PASS native ACPI _PRT direct/link routes, bridge swizzling, ARI and invalid tables')


def check(art, bin_dir):
    run = runpy.run_path(str(here/'check-ac97snd.py'))['run_command']
    desktop = runpy.run_path(str(here/'demo-session.py'))['Desktop']
    adapter = device(b'AC00', b'\x08_HID\x0dACPI0003\0'+method(b'_PSR', b'\x00'))
    tables = [ssdt(art/'BATTEST1.aml', adapter+battery(0, items(1,12000,30000,11000))),
              ssdt(art/'BATTEST2.aml', battery(1, items(2,8000,0,11000), updates=b'\x70\x77'+number(21)+number(1000)+b'\0\x60'+store(2,b'\x60')))]
    tables.append(ssdt(art/'BATTEST3.aml',
                       battery(2,items(0,0,60000,11000)) +
                       battery(3,items(5,12000,0,11000)) +
                       battery(4,items(1,12000,0xffffffff,11000))))
    serial = art/'serial.log'
    disk = root/'build/fs-v1/disk-desktop.img'
    if manifest := os.environ.get('K64_TEST_DESKTOP_MANIFEST'):
        builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
        disk = art/'desktop.img'
        disk.write_bytes(builder['build_image'](manifest=builder['load_manifest'](manifest))[0])
    with hw['machine'](art, bin_dir, disk,
                       memory=256, serial=f'file:{serial}', acpi_tables=tables):
        hw['wait_frame'](art,'boot',lambda _: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
        d = desktop(art)
        run(d,'bi')
        d.move(450,600)
        # Bottom-right of the 1024x768 work area, 28-pixel taskbar.
        x, y = 1024-208-7, 768-28-96-7
        font=(root/'kernel/desktop/assets/classic-font.raw').read_bytes()
        def value(label, expected, compact):
            hw['text'](art,label,x+72,y+50,expected,'fefefe','7887a6')
            rendered=b''.join(bytes.fromhex('fefefe' if font[ord(c)*9+j]&(1<<i) else '7887a6')
                              for j in range(9) for c in compact for i in range(6))
            hw['wait_frame'](art,label+'-compact',lambda f:
                hw['crop'](f,x+11,y+69,6*len(compact),9)==rendered)
        def bars(n):
            expected=[bytes.fromhex('7e7e7e' if i<n else 'ddd7cf') for i in range(8)]
            hw['wait_frame'](art,'bars-'+str(n),lambda f:
                [hw['crop'](f,x+24,y+60-5*i,1,1) for i in range(8)]==expected)
        hw['text'](art,'first',x+68,y+6,'BAT 1/5','000000','ddd7cf')
        hw['text'](art,'source',x+128,y+6,'off-line','000000','ddd7cf')
        hw['text'](art,'state',x+68,y+26,'discharging','000000','ddd7cf')
        value('percent','50%','50%')
        bars(5)
        d.key('spc')
        value('time','150 min','150m')
        d.key('ctrl-alt-b')
        hw['wait_frame'](art,'hidden',lambda f:
            hw['crop'](f,x+66,y+47,8,1)!=bytes.fromhex('7887a6')*8)
        d.key('ctrl-alt-b')
        value('restored','150 min','150m')
        d.key('f6')
        hw['text'](art,'charging',x+68,y+26,'charging','000000','ddd7cf')
        value('unknown','-- min','??m')
        d.click(x+26,y+71)
        d.move(450,600)
        value('extended','35%','35%')
        bars(3)
        d.click(x+117,y+81)
        d.move(450,600)
        value('full','100%','100%')
        bars(8)
        d.key('right')
        value('critical','0%','0%')
        bars(1)
        d.key('f6')
        value('unknown-capacity','--%','???%')
        bars(0)
        d.key('f6')
        value('wrap','50%','50%')
        d.key('esc')
        run(d,'apm')
        hw['text'](art,'apm-source',232,152,'off-line','142537','ffffff')
        hw['text'](art,'apm-time',360,172,'150 min','347636','ffffff')
        d.key('f6')
        hw['text'](art,'apm-next',304,172,'35%','347636','ffffff')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--assembler',type=Path)
    parser.add_argument('--host-only',action='store_true')
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-battery.',dir='/tmp') as tmp:
        dynamic = check_nvs(Path(tmp))
        if args.assembler:
            check_native(Path(tmp),args.assembler,dynamic)
        if not args.host_only:
            check(Path(tmp),args.bin_dir.resolve())
    print('ACPI battery checks passed')
