; Boot only. R15 is the verified UEFI handover for acpi_table.
platform_aml_init:
        app_enter
        mov     r15,[mm_boot_state+MM_BOOT_STATE.bootinfo_phys]
        lea     r14,[platform_aml_registry]
        call    battery_collect_tables
        app_leave
        ret

include 'acpi-battery-tables.inc'

include 'acpi-pci-routing.inc'

; SysV integer-only helpers for the AML reader. Only ACPI NVS is a physical
; data source. Reclaimable AML tables and device MMIO cannot become fields.
battery_nvs:
        push    r15
        mov     r15,[mm_boot_state+MM_BOOT_STATE.bootinfo_phys]
        mov     ecx,esi
        mov     esi,edi
        call    acpi_readable
        pop     r15
        mov     eax,0
        jc      .out
        cmp     dword [r8],10
        sete    al
.out:
        ret
battery_nvs_byte:
        mov     edi,edi
        movzx   eax,byte [rdi]
        ret

; RCX = syscall frame. No pointer or AML object is exported to ring 3.
platform_battery_read:
        app_enter
        sub     rsp,64
        mov     rsi,[rcx+CPU_FRAME_RSI]
        cmp     rsi,BATTERY_SLOTS
        jae     .invalid
        mov     rbx,[rcx+CPU_FRAME_RDX]
        lea     rdi,[platform_aml_registry]
        lea     rdx,[rsp+32]
        call    battery_sample
        test    eax,eax
        jnz     .done
        mov     rcx,rbx
        lea     rdx,[rsp+32]
        mov     r8d,BATTERY_BYTES
        call    fsys_copy_to_user
        jmp     .done
.invalid:
        mov     eax,APP_EINVAL
.done:
        add     rsp,64
        app_leave
        ret

include 'acpi-ec.inc'
include 'acpi-battery-core.inc'
