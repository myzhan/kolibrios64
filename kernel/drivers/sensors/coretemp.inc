; Intel digital thermal sensor, ported from drivers/sensors/coretmp.
; RAX = current core reading in millidegrees or APP_ENOENT.
coretemp_read:
        app_enter
        xor     eax, eax
        cpuid
        cmp     eax, 6
        jb      .missing
        cmp     ebx, 0x756e6547         ; GenuineIntel
        jne     .missing
        cmp     edx, 0x49656e69
        jne     .missing
        cmp     ecx, 0x6c65746e
        jne     .missing
        mov     eax, 1
        cpuid
        test    edx, 1 shl 5            ; architectural MSR feature
        jz      .missing
        mov     ebx, eax
        shr     ebx, 8
        and     ebx, 15
        cmp     ebx, 6
        jne     .missing
        mov     ebx, eax
        shr     eax, 4
        and     eax, 15
        shr     ebx, 12
        and     ebx, 0xf0
        or      eax, ebx
        cmp     eax, 0x1c               ; upstream disabled these Atom models
        je      .missing
        cmp     eax, 0x35
        je      .missing
        cmp     eax, 0x36
        je      .missing
        mov     eax, 6
        xor     ecx, ecx
        cpuid
        test    al, 1                   ; digital thermal sensor advertised
        jz      .missing
        call    coretemp_read_dts
        jmp     .out
.missing:
        mov     rax, APP_ENOENT
.out:
        app_leave
        ret

; Keep the MSR access and temperature conversion together so a firmware
; fixture can check the same paths with model-specific register samples.
coretemp_read_dts:
        sub     rsp, 40
        mov     ecx, 0x19c              ; IA32_THERM_STATUS
        call    cpu_rdmsr_optional
        jc      .missing
        test    eax, eax                ; bit 31: reading valid
        jns     .missing
        shr     eax, 16
        and     eax, 0x7f
        mov     [rsp + 32], eax
        mov     ecx, 0x1a2              ; IA32_TEMPERATURE_TARGET
        call    cpu_rdmsr_optional
        jc      .missing
        shr     eax, 16
        and     eax, 0xff
        cmp     eax, 50
        jb      .missing
        cmp     eax, 125
        ja      .missing
        sub     eax, [rsp + 32]
        js      .missing
        imul    eax, 1000
        jmp     .out
.missing:
        mov     rax, APP_ENOENT
.out:
        add     rsp, 40
        ret
