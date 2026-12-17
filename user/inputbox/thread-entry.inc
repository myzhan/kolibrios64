; PROCESS_THREAD_CREATE_IDENTIFIED requires an entry in the main image.
; The library passes a live invocation with its worker address at +0.
inputbox_entry:
        cld
        and     rsp,-16
        call    qword [rdi]
        mov     edi, PROCESS_THREAD_EXIT
        mov     eax, SYS_PROCESS
        syscall
        ud2
