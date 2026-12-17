#!/usr/bin/env python3
"""Exercise the actual PCI inventory with synthetic CF8 and ECAM devices."""
import argparse
from pathlib import Path
import platform
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
BUS = ROOT / 'kernel/drivers/bus'
ASM = """use64
org 0x100400000
K64_RUNTIME = 1
virtual at rbp
pci_present rq 1024
pci_ari_buses rq 4
pci_bus_parent rd 256
pci_inventory_ready rb 1
end virtual
        push rbp
        mov rbp,rdi
        test esi,esi
        jnz .next
        call pci_refresh_topology
        xor eax,eax
        jmp .out
.next:
        mov ecx,edx
        call pci_next_function
        test eax,eax
        jz .out
        mov ecx,edx
        shl ecx,8
        or ecx,0x80000000
        cmp r8d,ecx
        jne .bad
        shl rdx,32
        or rax,rdx
.out:
        pop rbp
        ret
.bad:
        ud2
pci_cfg_read:
        inc dword [rbp+0x2500]
        mov edx,ecx
        and edx,0xffffff
        mov eax,[rbp+rdx+0x3000]
        ret
pci_ecam_map_function:
        inc dword [rbp+0x2504]
        cmp dword [rbp+0x2508],0
        jne .missing
        mov eax,ecx
        shl eax,12
        lea rax,[rbp+rax+0x1003000]
        movq xmm5,rax
        xor eax,eax
        ret
.missing:
        mov rax,-6
        ret
include 'kernel/drivers/bus/pci-capabilities.inc'
include 'user/common/pci.inc'
include 'kernel/drivers/bus/pci-extended.inc'
"""
DRIVER = r"""
#include <stdint.h>
#include <stdio.h>
#include <assert.h>
#include <string.h>
static uint32_t state[(0x1003000+0x300000)/4];
#define CFG(b,r) state[(0x3000+((b)<<8)+(r))/4]
#define EXT(b,r) state[(0x1003000+((b)<<12)+(r))/4]
#define PARENT(bus) state[(8192+32)/4+(bus)]
#define READS state[0x2500/4]
#define MAPS state[0x2504/4]
#define NO_ECAM state[0x2508/4]
extern uint64_t walk(void *,int,unsigned);
static void refresh(void) {
    READS=MAPS=0;
    walk(state,0,0);
}
static void expect(unsigned cursor,unsigned bdf) {
    uint64_t value=walk(state,1,cursor);
    if (bdf==65536) assert(!value);
    else {
        assert(value>>32==bdf);
        assert((uint32_t)value==CFG(bdf,0));
    }
}
static void function(unsigned bdf,unsigned next) {
    CFG(bdf,0)=0x12348086;
    EXT(bdf,0x100)=0x12010001;
    EXT(bdf,0x120)=0x1000e;
    EXT(bdf,0x124)=next<<8;
}
int main(void) {
    CFG(0,0)=0x56781234;
    CFG(8,0)=0x98768086;
    CFG(8,4)=1<<20;
    CFG(8,12)=0x810000;
    CFG(8,0x18)=0x020200;
    CFG(8,0x34)=0x40;
    CFG(8,0x40)=0x00420010;
    CFG(8,0x68)=0x20;
    CFG(11,0)=0x43218086;
    CFG(0xfff8,0)=0x12348086;
    CFG(0xfff8,12)=0x800000;
    CFG(0xffff,0)=0x11112222;
    function(0x200,65);
    function(0x241,255);
    function(0x2ff,0);
    expect(1,8);
    refresh();
    assert(MAPS==3);
    assert(PARENT(2)==9 && PARENT(1)==0);
    READS=0;
    expect(0,0);
    expect(1,8);
    expect(9,11);
    expect(12,0x200);
    expect(0x201,0x241);
    expect(0x241,0x241);
    expect(0x242,0x2ff);
    expect(0x300,0xfff8);
    expect(0xfff9,0xffff);
    expect(0x10000,65536);
    assert(READS==9);
    CFG(0x241,0)=0xffffffff;
    expect(0x201,0x2ff);
    function(0x241,1);
    refresh();
    assert(MAPS==2);
    expect(0x242,0x2ff);
    NO_ECAM=1;
    refresh();
    assert(MAPS==1);
    expect(0x201,0x241);
    NO_ECAM=0;
    CFG(8,0x68)=0;
    refresh();
    assert(!MAPS);
    expect(0x201,0xfff8);
    CFG(8,0x68)=0x20;
    CFG(8,0x40)=0x00610010;
    refresh();
    assert(!MAPS);
    CFG(8,0x40)=0x00620010;
    CFG(8,0x18)=0x010200;
    refresh();
    assert(!MAPS);
    CFG(8,0x18)=0x020200;
    EXT(0x200,0x100)=0xffc10001;
    EXT(0x200,0xffc)=0x1000e;
    refresh();
    assert(MAPS==1);
    expect(0x201,0x241);
    CFG(11,12)=0x10000;
    CFG(11,0x18)=0x020200;
    refresh();
    assert(PARENT(2)==UINT32_MAX && !MAPS);
    CFG(11,0x18)=0x040300;
    CFG(0x300,0)=0x34568086;
    CFG(0x300,12)=0x10000;
    CFG(0x300,0x18)=0x040403;
    refresh();
    assert(PARENT(2)==9 && PARENT(3)==12 && PARENT(4)==0x301);
    CFG(0x300,0)=0;
    CFG(0x200,0)=0;
    refresh();
    assert(!MAPS && PARENT(4)==0);
    expect(0x201,0xfff8);
    puts("PASS PCI cached discovery, sparse ARI, fallback, removal and cursor boundaries");
}
"""


def check(assembler):
    api = (ROOT / 'kernel/blk/api.inc').read_text()
    config = (BUS / 'pci-config.inc').read_text()
    legacy = config[config.index('PCI_BDF_LIMIT ='):config.index("if defined K64_RUNTIME\ninclude 'pci-ecam.inc'")]
    topology = (BUS / 'pci-topology.inc').read_text().replace(
        'mov     rsi,PCI_ECAM_VA', 'movq    rsi,xmm5')
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp)
        src, blob = path/'pci.asm', path/'pci.bin'
        src.write_text(api[api.index('macro blk_enter'):] + ASM + legacy + topology)
        subprocess.run([assembler.resolve(), "-iInclude 'fasm2.inc'", src, blob], cwd=ROOT, check=True)
        mac = platform.system() == 'Darwin'
        stub, driver, exe = path/'pci.S', path/'main.c', path/'check'
        name = '_walk' if mac else 'walk'
        stub.write_text(f'.text\n.globl {name}\n{name}:\n.incbin "{blob}"\n')
        driver.write_text(DRIVER)
        subprocess.run(['clang', *(['-arch', 'x86_64'] if mac else []), stub, driver, '-o', exe], check=True)
        subprocess.run([exe], cwd=path, timeout=5, check=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('assembler', type=Path)
    check(parser.parse_args().assembler)
