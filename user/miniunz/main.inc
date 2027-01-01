; SysV entry and bridges to shared codecs.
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

; UTF-8 scalar validation takes RSI and ECX.
mini_utf8:
        mov     ecx,esi
        mov     rsi,rdi
        jmp     utf8_validate

; The codecs receive the member in RBP. Keep the caller's frame intact.
mini_begin_input:
        push    rbp
        mov     rbp,rdi
        call    mini_cipher
        pop     rbp
        ret

mini_next_byte:
        push    rbp
        mov     rbp,rdi
        cmp     word [rbp+member_method],0
        je      .stored
        call    inflate_next
        jmp     .done
.stored:
        call    inflate_source_byte
.done:
        pop     rbp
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

assert CHUNK_BYTES = 4096 & SYS_MUTATE = 11
assert MUTATE_SET_FILE_INFO = 12 & FILE_INFO_SET_MODIFIED = 8 & FILE_INFO_MODIFIED = 12

include 'core.inc'
include 'driver.inc'
