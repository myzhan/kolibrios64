use64
org 0
include '../../user/common/library.inc'

        dq LIBRARY_V3_MAGIC
        dd image_end
if LINK_CASE = 0 | LINK_CASE = 3
        dd 2, data_start, state + 8, 0, text_start
        dd 2, 2
else
        dd 1, data_start, image_end, 0, text_start
        dd 1, 1
end if
        dd run, export_name
if LINK_CASE = 0 | LINK_CASE = 3
        dd state, state_name
        dd left_path, right_path
        dd left_ptr, 0, branch_name
        dd right_ptr, 1, right_name
export_name db 'combined', 0
state_name db 'state', 0
branch_name db 'branch', 0
if LINK_CASE = 0
right_name = branch_name
else
right_name db 'absent', 0
end if
left_path db '/PROGRAMS/LIBLEFT.K64', 0
right_path db '/PROGRAMS/LIBRIGHT.K64', 0
text_start:
run:
        push    rbx
        call    qword [rip + left_ptr - .left_return]
.left_return:
        mov     ebx, eax
        call    qword [rip + right_ptr - .right_return]
.right_return:
        add     eax, ebx
        pop     rbx
        ret
else
        dd dependency_path
        dd left_ptr, 0, import_name
export_name db 'branch', 0
import_name db 'increment', 0
if LINK_CASE = 4
dependency_path db '/PROGRAMS/LIBCYCLE.K64', 0
else
dependency_path db '/PROGRAMS/SAMPLE2.K64', 0
end if
text_start:
run:
        jmp     qword [rip + left_ptr - .jump_end]
.jump_end:
end if
        times 4096 - $ db 0
data_start:
left_ptr dq 0
right_ptr dq 0
image_end:
state = 8192
