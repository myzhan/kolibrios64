; Exercise the native sensor driver with register fixtures in ring 0.
; isa-debug-exit returns 67 on pass and 69 on a register or value mismatch.
format pe64 efi
entry start
section '.text' code readable executable
macro app_enter
        push    rbp
        push    rbx
        push    rdi
        push    rsi
        push    r12
        push    r13
        push    r14
        push    r15
        sub     rsp, 40
end macro
macro app_leave
        add     rsp, 40
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rsi
        pop     rdi
        pop     rbx
        pop     rbp
end macro
APP_ENOENT = -3
include '../../user/common/amd-thermal.inc'
start:
        cld
        lea     r12, [cases]
.next:
        mov     dword [writes],0
        call    k10temp_read
        movsxd  rcx, dword [r12 + 20]
        cmp     rax, rcx
        jne     failed
        xor     ecx, ecx
        cmp     dword [r12 + 8], 0
        setne   cl
        cmp     [writes],ecx
        jne     failed
        add     r12, 24
        lea     rax, [end_cases]
        cmp     r12, rax
        jb      .next
        mov     dword [snapshot_case],1
        lea     rcx,[sample]
        mov     edx,1
        call    k10temp_snapshot
        test    eax,eax
        jnz     failed
        cmp     dword [sample+AMD_THERMAL_TCTL],42125
        jne     failed
        cmp     dword [sample+AMD_THERMAL_FLAGS],AMD_THERMAL_HAVE_MAX or AMD_THERMAL_HAVE_CRIT
        jne     failed
        cmp     dword [sample+AMD_THERMAL_MAX],70000
        jne     failed
        cmp     dword [sample+AMD_THERMAL_CRIT],82000
        jne     failed
        cmp     dword [sample+AMD_THERMAL_HYST],78500
        jne     failed
        lea     rdi,[sample]
        mov     ecx,AMD_THERMAL_SIZE/8
        xor     eax,eax
        rep stosq
        mov     dword [snapshot_case],2
        lea     rcx,[sample]
        xor     edx,edx
        call    k10temp_snapshot
        test    eax,eax
        jnz     failed
        cmp     dword [sample+AMD_THERMAL_TCTL],70000
        jne     failed
        cmp     dword [sample+AMD_THERMAL_TDIE],50000
        jne     failed
        cmp     dword [sample+AMD_THERMAL_FLAGS],AMD_THERMAL_HAVE_DIE
        jne     failed
        cmp     dword [sample+AMD_THERMAL_CCD_MASK],5
        jne     failed
        cmp     dword [sample+AMD_THERMAL_CCD],6000
        jne     failed
        cmp     dword [sample+AMD_THERMAL_CCD+8],-1000
        jne     failed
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
        cmp     dword [snapshot_case],1
        je      .legacy_snapshot
        cmp     dword [snapshot_case],2
        je      .zen_snapshot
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
.legacy_snapshot:
        mov     eax,0x12031022
        cmp     ecx,0x8000cb00
        je      .done
        mov     eax,337 shl 21
        cmp     ecx,0x8000cba4
        je      .done
        mov     eax,1 shl 10
        cmp     ecx,0x8000cbe8
        je      .done
        mov     eax,0x073c0001
        cmp     ecx,0x8000cb64
        je      .done
        jmp     failed
.zen_snapshot:
        mov     eax,0x14631022
        cmp     ecx,0x8000c300
        je      .done
        mov     eax,0x14501022
        cmp     ecx,0x80000000
        je      .done
        cmp     ecx,0x80000064
        jne     failed
        mov     eax,560 shl 21
        cmp     dword [index],0x59800
        je      .done
        mov     eax,440 or (1 shl 11)
        cmp     dword [index],0x59954
        je      .done
        xor     eax,eax
        cmp     dword [index],0x59958
        je      .done
        mov     eax,384 or (1 shl 11)
        cmp     dword [index],0x5995c
        je      .done
        mov     eax,-1
        cmp     dword [index],0x59960
        jne     failed
.done:
        ret
pci_cfg_write:
        cmp     dword [snapshot_case],2
        je      .zen_snapshot
        lea     eax, [rcx + 4]
        cmp     eax, [r12 + 12]
        jne     failed
        cmp     edx, [r12 + 8]
        jne     failed
        inc     dword [writes]
        ret
.zen_snapshot:
        cmp     ecx,0x80000060
        jne     failed
        mov     [index],edx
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
section '.data' data readable writeable
writes dd 0
snapshot_case dd 0
index dd 0
sample rb AMD_THERMAL_SIZE
section '.reloc' data readable discardable fixups
