; CLI client for the native SortDir export.
define tool_file 'SORTDIR'
include '../common/coff-entry.inc'
include '../common/dirent.inc'
native_call:
        mov     rax,rdi
        mov     rdi,rsi
        mov     rsi,rdx
        mov     rdx,rcx
        mov     r10,r8
        syscall
        ret
; Read original function 70.1 BDFE records from the start of a directory.
read_folder:
        mov     r10d,edx
        bts     r10,BDFE_ENCODING_SHIFT
        xor     r9d,r9d
        mov     rdx,rsi
        mov     rsi,rdi
        mov     edi,MUTATE_READ_BDFE_AT
        mov     eax,11
        syscall
        ret
include 'core.inc'
