; Native counterpart to the KolibriOS MiniZip command-line archiver.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

ZIP_BSS = 0x100600000

start:
        cld
        and     rsp, -16
        call    minizip_main
        mov     edi, eax
        xor     eax, eax
        syscall

native_call:
        mov     rax, rdi
        mov     rdi, rsi
        mov     rsi, rdx
        mov     rdx, rcx
        mov     r10, r8
        syscall
        ret

zip_seed:
        rdtsc
        xor     eax, edx
        or      eax, 1
        ret

include 'core.inc'
