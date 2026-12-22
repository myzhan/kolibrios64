; python3 tools/cmm64.py user/search/search.cmm --emit asm -o user/search/core.inc
include '../common/cmm64.inc'
include 'core.inc'

start_worker:
        mov     edi,2                   ; PROC_THREAD_CREATE
        lea     rsi,[worker_entry]
        xor     edx,edx
        mov     eax,10
        syscall
        ret
worker_entry:
        cld
        and     rsp,-16
        call    scan_worker
        mov     edi,3                   ; PROC_THREAD_EXIT
        xor     esi,esi
        mov     eax,10
        syscall
        ud2
