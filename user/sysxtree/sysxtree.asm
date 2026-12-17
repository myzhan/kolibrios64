; System X-Tree File Browser, native x86-64
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
include '../inputbox/native.inc'
include '../common/volumes.inc'
include '../common/file-transfer.inc'
; Counted UTF-8 drawing takes its length in R8. Directory enumeration
; through native_call uses R9 for its start index.
draw_label:
        mov r10,rdx
        mov r8,rcx
        mov rdx,rsi
        mov rsi,rdi
        mov edi,159
        mov eax,SYS_SYSTEM
        syscall
        ret
media_generation:
        mov edi,VOLUMES_SNAPSHOT
        mov eax,SYS_VOLUMES
        syscall
        mov rax,r9
        ret
start:
        cld
        and rsp,-16
        call xtree_main
        mov edi,eax
        mov eax,SYS_EXIT
        syscall
scratch = 0x100600000
include 'sysxtree.inc'

; Masks returned by the same snapshot as the media generation.
physical_volumes:
        push rdi
        mov edi,VOLUMES_SNAPSHOT
        mov eax,SYS_VOLUMES
        syscall
        pop rcx
        mov [rcx],edx
        mov eax,r8d
        ret
xtree_image:
        lea rax,[atlas]
        add rax,rdi
        ret
atlas:
        file 'xtree.bgr'
assert $-atlas = 10*12*9*3 + 9*22*16*3 + 51*51*3

include '../common/picker-filter.inc'
valid_filter:
        mov rsi,rdi
        jmp picker_filter_length
send_path:
        mov r10,rdx
        mov rdx,rsi
        mov rsi,rdi
        mov edi,20                 ; PROCESS_PIPE_WRITE
        mov r8d,1                  ; PROCESS_PIPE_NONBLOCK
        mov eax,10
        syscall
        ret
