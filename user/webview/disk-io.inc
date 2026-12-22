; The temporary disk is optional. A named exclusive mapping serializes
; index transactions. Process termination also releases the mapping.
include '../common/tmpdisk.inc'
include '../common/shared-memory.inc'
include '../common/dirent.inc'
assert UTF8_DIRENT_LONG_SIZE = 1024 & UTF8_DIRENT_NAME = 32
include 'disk-cache.inc'

wvd_lock:
        push    rdi
        mov     edi,SYSTEM_TMPDISK
        mov     esi,TMPDISK_LIST
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .skip
        test    al,1
        jz      .skip
        lea     rsi,[wvd_lock_name]
        mov     edi,PROCESS_NAMED_REGION_OPEN
        mov     edx,PROCESS_NAMED_REGION_CREATE
        mov     r10d,4096
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        js      .skip
        pop     rsi
        mov     edi,PROCESS_BLOCK_ALLOC
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     wvd_release
        ret
.skip:
        pop     rdi
        xor     eax,eax
        ret
wvd_unlock:
        mov     rsi,rdi
        mov     edi,PROCESS_BLOCK_FREE
        mov     eax,SYS_PROCESS
        syscall
wvd_release:
        lea     rsi,[wvd_lock_name]
        mov     edi,PROCESS_NAMED_REGION_CLOSE
        mov     eax,SYS_PROCESS
        syscall
        xor     eax,eax
        ret
wvd_lock_name db 'WebView.Cache.Index.64',0

wvd_read:
        mov     edx,edx
        jmp     load_bounded
wvd_change:
        mov     edi,edi
        mov     r10d,ecx
        mov     eax,11
        syscall
        ret

; Return total count for a zero-sized query, otherwise records copied.
wvd_list:
        mov     r9d,edx
        mov     r10d,ecx
        mov     rdx,rsi
        mov     rsi,rdi
        mov     edi,MUTATE_READ_DIR_AT
        mov     eax,11
        syscall
        test    rax,rax
        js      .out
        mov     rax,rdx
        test    r10d,r10d
        cmovz   rax,r9
.out:
        ret
