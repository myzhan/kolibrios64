; Exercise the native sensor driver with register fixtures in ring 0.
; isa-debug-exit returns 67 on pass and 69 on a register or value mismatch.
format pe64 efi
entry start
section '.text' code readable executable
include '../../kernel/fasm2_compat.inc'
include '../../kernel/boot/uefi64.inc'
include '../../kernel/boot/smbios.inc'
include 'smbios-fixture.inc'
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
APP_EIO = -9
include '../../user/common/amd-thermal.inc'
include '../../user/common/board-sensors.inc'
start:
        cld
        lea     r12,[brand_cases]
.brand:
        mov     edx,[r12]
        lea     r8,[r12+8]
        call    k10temp_brand_offset
        cmp     eax,[r12+4]
        jne     failed
        add     r12,56
        lea     rax,[end_brand_cases]
        cmp     r12,rax
        jb      .brand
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
        ; Four PCI roots serve two DF nodes. Node 1 uses the third
        ; root for both the package and CCD measurements.
        mov     dword [snapshot_case],3
        lea     rdi,[sample]
        mov     ecx,AMD_THERMAL_SIZE/8
        xor     eax,eax
        rep stosq
        lea     rcx,[sample]
        mov     edx,1
        call    k10temp_snapshot
        test    eax,eax
        jnz     failed
        cmp     dword [sample+AMD_THERMAL_TCTL],70000
        jne     failed
        cmp     dword [sample+AMD_THERMAL_CCD_MASK],5
        jne     failed
        ; An incomplete root group must not touch any SMN selector.
        mov     dword [snapshot_case],4
        lea     rcx,[sample]
        mov     edx,1
        call    k10temp_snapshot
        cmp     eax,-3
        jne     failed
        call    check_k10_service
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
        call    check_it87
        call    check_winbond
        call    check_smbios
        call    check_uguru
        mov     eax, 0x21
        jmp     finish
failed:
        mov     eax, 0x22
finish:
        mov     dx, 0xf4
        out     dx, eax
        hlt
        jmp     finish
pci_next_function:
        cmp     dword [snapshot_case],3
        jae     .multi
        mov     edx,0
        mov     r8d,0x80000000
        test    ecx,ecx
        jz      .single
        cmp     ecx,0xc3
        ja      .end
        mov     edx,0xc3
        mov     r8d,0x8000c300
.single:
        mov     ecx,r8d
        jmp     pci_cfg_read
.multi:
        lea     r10,[fabric_devices]
.loop:
        mov     edx,[r10]
        test    edx,edx
        js      .end
        cmp     edx,ecx
        jae     .found
        add     r10,8
        jmp     .loop
.found:
        cmp     edx,0xc000
        jne     .item
        cmp     dword [snapshot_case],4
        je      .end
.item:
        mov     eax,[r10+4]
        mov     r8d,edx
        shl     r8d,8
        or      r8d,0x80000000
        ret
.end:
        xor     eax,eax
        ret
fabric_devices:
        dd 0,0x14501022,0xc3,0x14631022,0xcb,0x14631022
        dd 0x4000,0x14501022,0x4100,0x14501d94
        dd 0x8000,0x14501022,0xc000,0x14501022,-1
pci_cfg_read:
        cmp     dword [snapshot_case],3
        jb      .single
        mov     eax,0x14631022
        cmp     ecx,0x8000cb00
        je      .done
        cmp     ecx,0x80800064
        jne     failed
        jmp     .zen_data
.single:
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
.zen_data:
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
        cmp     dword [snapshot_case],4
        je      failed
        cmp     dword [snapshot_case],3
        jne     .single
        cmp     ecx,0x80800060
        jne     failed
        mov     [index],edx
        ret
.single:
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
IT87_REGISTER_FIXTURE = 1
include 'it87-fixture.inc'
WINBOND_REGISTER_FIXTURE = 1
include 'winbond-fixture.inc'
include '../../kernel/drivers/sensors/winbond.inc'
UGURU_REGISTER_FIXTURE = 1
include 'uguru-fixture.inc'
include '../../kernel/drivers/sensors/uguru.inc'
include '../../kernel/drivers/sensors/it87.inc'
include '../../kernel/drivers/sensors/coretemp.inc'
include '../../kernel/drivers/sensors/k10temp.inc'
include 'k10temp-service.inc'
; Family, expected millidegrees and exactly 48 CPUID brand bytes per case.
brand_cases:
        dd 0x17,10000
        db 31 dup ' ', 'AMD Ryzen 7 2700X'       ; no NUL, ends at byte 48
        dd 0x17,27000
        db 'OEM AMD Ryzen Threadripper 2990WX', 15 dup 0
        dd 0x17,0
        db 0, 'AMD Ryzen 7 1700X', 30 dup 0      ; trailing bytes after NUL
        dd 0x18,0
        db 'AMD Ryzen 7 1700X', 31 dup 0         ; Hygon has no Ryzen offsets
        dd 0x17,20000
        db 'AMD Ryzen 7 2700X AMD Ryzen 5 1600X', 13 dup 0
        dd 0x17,0
        db 32 dup ' ', 'AMD Ryzen 7 1700'
end_brand_cases:
        db 'X'                                    ; outside the last brand
assert end_brand_cases-brand_cases = 6*56
align 4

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
        dd 0x14631d94,0x14501d94,0x59800,0x80000064,320 shl 21,40000
        dd 0x14631d94,0x14501022,0,0,0,-3
        dd 0x166d1022,0x16301022,0x59800,0x80000064,360 shl 21,45000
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
sensor_request dq 0,0,0,K10TEMP_SIZE
        dq 0
sensor_result rb K10TEMP_SIZE
        dd 0x12345678
align 16
driver_bss rb 256
writes dd 0
snapshot_case dd 0
index dd 0
sample rb AMD_THERMAL_SIZE
include '../../kernel/drivers/sensors/it87-state.inc'
fixture_ldn db 7
fixture_index db 0
fixture_case db 0
include '../../kernel/drivers/sensors/winbond-state.inc'
wb_ldn db 7
wb_index db 0
wb_bank db 0x83
wb_case db 0
include '../../kernel/drivers/sensors/uguru-state.inc'
uguru_fixture_phase db 0
uguru_fixture_bank db 0
uguru_fixture_value db 0
uguru_fixture_stall db 0
uguru_fixture_polls dd 0
board_sample rb BOARD_SENSOR_FULL_SIZE
smbios3_entry:
        db '_SM3_',0,24,3,0,0,1,0
        dd smbios_records.end-smbios_records
        dq 0
smbios2_entry:
        db '_SM_',0,31,2,8
        dw 0
        db 0,0,0,0,0,0
        db '_DMI_',0
        dw smbios_records.end-smbios_records
        dd 0
        dw 2
        db 0x28
smbios_records:
        db 2,5,0,0,2
        db 'First string',0
smbios_vendor db 'http://www.abit.com.tw/',0,0
        db 127,4,1,0,0,0
.end:
smbios_records.end = $
section '.reloc' data readable discardable fixups
