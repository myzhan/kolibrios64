; K64 entry and SysV bridges to the shared Unz name decoder and extractor.
include '../common/console.inc'

start:
        cld
        and     rsp,-16
        call    miniunz_start
        mov     edi,eax
        mov     eax,SYS_EXIT
        syscall
        ud2

native_call:
        mov     rax,rdi
        mov     rdi,rsi
        mov     rsi,rdx
        mov     rdx,rcx
        mov     r10,r8
        syscall
        ret

; The shared routines use the GUI's register conventions. Preserve the
; caller's nonvolatile registers and pass a member in RBP to zip_extract.
mini_decode:
        lea     rax,[zip_decode_name]
        jmp     mini_invoke
; The existing extra-field scanner is also used for Unicode paths and
; ZIP64 local sizes. Return the bounded ZIP64 payload and its length.
mini_zip64_extra:
        push    rdi
        mov     eax,1
        call    zip_find_extra
        pop     rdx
        test    eax,eax
        jnz     .none
        mov     [rdx],ecx
        mov     rax,rdi
        ret
.none:
        xor     eax,eax
        ret
mini_destination:
        lea     rax,[zip_check_output]
        jmp     mini_invoke
mini_extract:
        lea     rax,[zip_extract]
mini_invoke:
        push    rbp
        push    rbx
        push    r12
        push    r13
        push    r14
        push    r15
        sub     rsp,8
        mov     rbp,rdi
        call    rax
        add     rsp,8
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbx
        pop     rbp
        ret

; zip_extract calls here after zip_target validated every component.
; R15 points past the destination prefix. RDI points to the final NUL.
; At this nested call RSP is aligned for the SysV CALL below.
mini_prepare:
        mov     rdx,rdi
        mov     rsi,r15
        mov     rdi,rbp
        call    mini_prepare_target
        ret

; Match driver.c to the record shared with Unz and KFar.
assert PATH_BYTES = 4096
assert member_offset = 0 & member_packed = 4 & member_size = 8 & member_crc = 12
assert member_flags = 16 & member_method = 18
assert member_length = 20 & member_path_length = 22 & member_mode = 24
assert member_dir = 26 & member_selected = 27 & member_dos = 29
assert member_zip64 = 28 & member_name = 33
assert member_path = 33 + PATH_BYTES & MEMBER_BYTES = 8232

assert MEMBER_LIMIT = 2048 & TAIL_BYTES = 65557
assert SYS_OPEN = 4 & SYS_CLOSE = 6 & SYS_SEEK = 7
assert SYS_SYSTEM = 13 & SYSTEM_HEAP_RESIZE = 57

include 'core.inc'
include 'driver.inc'
