use64
org 0
include '../../user/common/library.inc'

        dq LIBRARY_V2_MAGIC
        dd file_end, 2
        dd data_start, memory_end, 2, code_start
        dd increment, increment_name
        dd state_address, 0
if defined LIBRARY_INVALID_FIXTURE
        dd 8                        ; metadata is never a relocation location
else
        dd state_pointer
end if
        dd counter_pointer
increment_name db 'increment', 0

code_start:
increment:
        mov     rdx, [rip + counter_pointer - .advance]
.advance:
        inc     dword [rdx]
        mov     eax, [rdx]
        ret
state_address:
        mov     rax, [rip + state_pointer - .return]
.return:
        ret
align 8
state_pointer dq zero_state

        times 4096 - $ db 0
data_start:
counter_pointer dq counter
counter dd 19
file_end:
; Exercise the last writable qword in a full 64 KiB mapping.
zero_state = 65536 - 8
if defined LIBRARY_OVERSIZE
        memory_end = LIBRARY_MAX_SPAN + 1
else
        memory_end = zero_state + 8
end if
