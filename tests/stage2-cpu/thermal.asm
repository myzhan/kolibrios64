; Exercise the native sensor driver with register fixtures in ring 0.
; isa-debug-exit returns 67 on pass and 69 on a register or value mismatch.
format pe64 efi
entry start
section '.text' code readable executable
macro app_enter
        push    rdi
        push    rsi
        sub     rsp, 40
end macro
macro app_leave
        add     rsp, 40
        pop     rsi
        pop     rdi
end macro
APP_ENOENT = -3
start:
        cld
        lea     r12, [cases]
.next:
        xor     r13d, r13d               ; indirect selector write count
        call    k10temp_read
        movsxd  rcx, dword [r12 + 20]
        cmp     rax, rcx
        jne     failed
        xor     ecx, ecx
        cmp     dword [r12 + 8], 0
        setne   cl
        cmp     r13d, ecx
        jne     failed
        add     r12, 24
        lea     rax, [end_cases]
        cmp     r12, rax
        jb      .next
        lea     r12, [intel_cases]
.intel:
        call    coretemp_read_dts
        movsxd  rcx, dword [r12 + 12]
        cmp     rax, rcx
        jne     failed
        add     r12, 16
        lea     rax, [end_intel_cases]
        cmp     r12, rax
        jb      .intel
        mov     eax, 0x21
        jmp     finish
failed:
        mov     eax, 0x22
finish:
        mov     dx, 0xf4
        out     dx, eax
        hlt
        jmp     finish
pci_cfg_read:
        cmp     ecx, 0x8000c300
        je      .northbridge
        cmp     ecx, 0x80000000
        je      .root
        cmp     ecx, [r12 + 12]
        jne     failed
        mov     eax, [r12 + 16]
        ret
.northbridge:
        mov     eax, [r12]
        ret
.root:
        mov     eax, [r12 + 4]
        ret
pci_cfg_write:
        lea     eax, [rcx + 4]
        cmp     eax, [r12 + 12]
        jne     failed
        cmp     edx, [r12 + 8]
        jne     failed
        inc     r13d
        ret
cpu_rdmsr_optional:
        cmp     ecx, 0x19c
        jne     .target
        mov     eax, [r12]
        bt      dword [r12 + 8], 0
        ret
.target:
        cmp     ecx, 0x1a2
        jne     failed
        mov     eax, [r12 + 4]
        bt      dword [r12 + 8], 1
        ret
include '../../kernel/drivers/sensors/coretemp.inc'
include '../../kernel/drivers/sensors/k10temp.inc'
cases:
        ; F3 ID, root ID, expected index, data port, sampled value, expected Tctl
        dd -1,0,0,0,0,-3
        dd 0x12031022,0,0,0x8000c3a4,337 shl 21,42125
        dd 0x15331022,0,0,0x8000c3a4,-1,-3
        dd 0x15731022,0x15761022,0xd8200ca4,0x800000bc,283 shl 21,35375
        dd 0x15b31022,-1,0,0,0,-3
        dd 0x14931022,0x14801022,0x59800,0x80000064,761 shl 21 or (1 shl 19),46125
        dd 0x14631022,0x14501022,0x59800,0x80000064,64 shl 21 or (1 shl 19),0
        dd 0x14631022,0x14501022,0x59800,0x80000064,411 shl 21,51375
        dd 0x14631022,0x12341022,0,0,0,-3
end_cases:
intel_cases:
        ; THERM_STATUS, TEMPERATURE_TARGET, unavailable MSR mask, expected mC
        dd 0x80160000,0x00640000,0,78000
        dd 0x00160000,0x00640000,0,-3
        dd 0x80160000,0x00000000,0,-3
        dd 0x80160000,0x00640000,1,-3
        dd 0x80160000,0x00640000,2,-3
        dd 0x80650000,0x00640000,0,-3
end_intel_cases:
section '.reloc' data readable discardable fixups
