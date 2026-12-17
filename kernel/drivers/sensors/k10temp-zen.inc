; AMD's Tctl offsets and CCD layout for the Zen models covered by the
; original KolibriOS k10temp driver. R14 = thermal result record.
; SPDX-License-Identifier: GPL-2.0-or-later
k10temp_zen_snapshot:
        sub     rsp,88                   ; shadow space and 48-byte CPUID brand
        mov     eax,1
        cpuid
        mov     ecx,eax
        shr     ecx,8
        and     ecx,15
        cmp     ecx,15
        jne     .out
        mov     edx,eax
        shr     edx,20
        and     edx,0xff
        add     edx,15
        mov     r12d,eax
        shr     r12d,4
        and     r12d,15
        shr     eax,12
        and     eax,0xf0
        or      r12d,eax
        xor     r13d,r13d
        xor     r15d,r15d
        cmp     edx,0x18
        je      .family17
        cmp     edx,0x17
        je      .family17
        cmp     edx,0x19
        jne     .out
        cmp     r12d,1
        jbe     .eight
        cmp     r12d,0x21
        je      .eight
        jmp     .die
.eight:
        mov     r13d,8
        jmp     .die
.family17:
        cmp     r12d,1
        je      .four
        cmp     r12d,8
        je      .four
        cmp     r12d,0x11
        je      .four
        cmp     r12d,0x18
        je      .four
        cmp     r12d,0x31
        je      .zen2
        cmp     r12d,0x71
        jne     .brand
.zen2:
        mov     r13d,8
        jmp     .brand
.four:
        mov     r13d,4
.brand:
        mov     r11d,edx                 ; save CPU family across CPUID
        mov     eax,0x80000000
        cpuid
        cmp     eax,0x80000004
        jb      .die
        lea     r8,[rsp+32]
        mov     r9d,0x80000002
.brand_leaf:
        mov     eax,r9d
        cpuid
        mov     [r8],eax
        mov     [r8+4],ebx
        mov     [r8+8],ecx
        mov     [r8+12],edx
        add     r8,16
        inc     r9d
        cmp     r9d,0x80000004
        jbe     .brand_leaf
        lea     r8,[rsp+32]
        mov     edx,r11d
        call    k10temp_brand_offset
        mov     r15d,eax
.die:
        xor     edx,edx
        mov     eax,[r14+AMD_THERMAL_TCTL]
        sub     eax,r15d
        cmovs   eax,edx
        mov     [r14+AMD_THERMAL_TDIE],eax
        or      dword [r14+AMD_THERMAL_FLAGS],AMD_THERMAL_HAVE_DIE
        xor     r12d,r12d
.ccd:
        cmp     r12d,r13d
        jae     .out
        lea     edx,[0x59954+r12d*4]
        call    k10temp_smn_read
        cmp     eax,-1
        je      .next
        test    eax,1 shl 11
        jz      .next
        and     eax,0x7ff
        imul    eax,125
        sub     eax,49000
        mov     [r14+AMD_THERMAL_CCD+r12*4],eax
        bts     dword [r14+AMD_THERMAL_CCD_MASK],r12d
.next:
        inc     r12d
        jmp     .ccd
.out:
        add     rsp,88
        ret

; EDX = CPU family, R8 = 48-byte CPUID brand, EAX = Tctl offset in mC.
; Match k10temp_probe's family check and strstr in table order. CPUID
; may fill all three leaves without a terminator.
k10temp_brand_offset:
        cmp     edx,0x17
        jne     .none
        lea     r10,[k10temp_offsets]
.product:
        mov     edx,[r10]
        test    edx,edx
        jz      .none
        mov     r9,r8
        lea     r11,[r8+48]
        sub     r11,rdx
.search:
        cmp     r9,r11
        ja      .next
        cmp     byte [r9],0
        je      .next
        mov     rsi,r9
        lea     rdi,[r10+8]
        mov     ecx,edx
        repe cmpsb
        je      .found
        inc     r9
        jmp     .search
.next:
        lea     r10,[r10+rdx+8]
        jmp     .product
.found:
        mov     eax,[r10+4]
        ret
.none:
        xor     eax,eax
        ret

macro k10temp_product brand*, offset*
        dd @f - $ - 8, offset
        db brand
@@:
end macro
k10temp_offsets:
        k10temp_product 'AMD Ryzen 5 1600X',20000
        k10temp_product 'AMD Ryzen 7 1700X',20000
        k10temp_product 'AMD Ryzen 7 1800X',20000
        k10temp_product 'AMD Ryzen 7 2700X',10000
        k10temp_product 'AMD Ryzen Threadripper 19',27000
        k10temp_product 'AMD Ryzen Threadripper 29',27000
        dd 0
purge k10temp_product
