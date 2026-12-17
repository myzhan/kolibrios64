; R14 = zeroed registry, R15 = handover. Internal boot helper, caller
; saves RBX/R12/R13. Reserve shadow space below the array of {begin,end}.
battery_collect_tables:
        ; Keep only validated AML spans on the boot stack. Table bodies
        ; remain in place until the namespace passes finish.
        sub     rsp,33*16+40
        lea     r12,[rsp+32]
        xor     r13d,r13d
        mov     ecx,'FACP'
        call    acpi_find_table
        jc      .extensions
        cmp     ecx,44
        jb      .extensions
        mov     eax,[rsi+40]
        cmp     ecx,148
        jb      .dsdt
        mov     rdx,[rsi+140]
        test    rdx,rdx
        cmovnz  rax,rdx
.dsdt:
        mov     rsi,rax
        mov     edi,'DSDT'
        call    acpi_table
        jc      .extensions
        call    .record
.extensions:
        xor     ebx,ebx
.next:
        mov     ecx,'SSDT'
        mov     edx,ebx
        call    acpi_find_nth_table
        jc      .done
        call    .record
        inc     ebx
        cmp     ebx,32
        jb      .next
.done:
        mov     rdi,r14
        mov     rsi,r12
        mov     edx,r13d
        shr     edx,4
        call    battery_parse
        add     rsp,33*16+40
        ret
.record:
        lea     rax,[rsi+36]
        add     rsi,rcx
        mov     [r12+r13],rax
        mov     [r12+r13+8],rsi
        add     r13d,16
        ret
