use64
org 0
include '../../user/common/process.inc'

        db 'K64APP01'
        dd PROCESS_IMAGE_IMPORT_HEADER, start
        dq PROCESS_IMAGE_IMPORTS
        dd 1, 2, start, 0
        dd library_path
        dd combined_ptr, 0, combined_name
        dd state_ptr, 0, state_name
library_path db '/PROGRAMS/LIBROOT.K64', 0
combined_name db 'combined', 0
if EXEC_LINK_CASE = 1
state_name db 'missing', 0
else
state_name db 'state', 0
end if

start:
        call    qword [rip + combined_ptr - .called]
.called:
        cmp     eax, 41
        jne     .failed
        mov     rdx, [rip + state_ptr - .state]
.state:
        cmp     qword [rdx], 0
        jne     .failed
        mov     qword [rdx], 123
        call    qword [rip + combined_ptr - .called_again]
.called_again:
        cmp     eax, 45
        jne     .failed
        mov     edi, 42
        jmp     .exit
.failed:
        mov     edi, 99
.exit:
        xor     eax, eax
        syscall
        ud2

        times 4096 - $ db 0
combined_ptr dq 0
if EXEC_LINK_CASE = 2
state_ptr dq 1
else
state_ptr dq 0
end if
