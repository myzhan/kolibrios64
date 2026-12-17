; DLLINFO command line client for the native dll.inc API.
define tool_file 'DLLINFO'
include '../common/coff-entry.inc'
native_call:
        mov     rax,rdi
        mov     rdi,rsi
        mov     rsi,rdx
        mov     rdx,rcx
        mov     r10,r8
        syscall
        ret
export_name:
        mov     r10,rdx
        mov     rdx,rsi
        mov     rsi,rdi
        mov     edi,PROCESS_LIBRARY_EXPORT_NAME
        mov     r8d,LIBRARY_NAME_BYTES
        mov     eax,SYS_PROCESS
        syscall
        ret
include 'dllinfo.inc'
