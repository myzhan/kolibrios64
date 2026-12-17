; SysV bridges used by Files and KFM. Keep the transfer list separate
; from the directory catalog in the resizeable application heap.
include 'clipboard.inc'
ft_workspace:
        mov     esi,edi
        mov     edi,36                  ; SYSTEM_WORKSPACE
        mov     eax,SYS_SYSTEM
        syscall
        ret
ft_push:
        mov     edx,esi
        mov     rsi,rdi
        mov     r10d,CLIPBOARD_FILES
        mov     edi,SYSTEM_CLIP_PUSH
        mov     eax,SYS_SYSTEM
        syscall
        ret
ft_read:
        push    rdx                     ; revision output
        mov     r10d,esi
        mov     r9,rdi
        mov     edi,SYSTEM_CLIP_COUNT
        mov     eax,SYS_SYSTEM
        syscall
        pop     rcx
        test    rax,rax
        jle     .missing
        mov     [rcx],rdx
        mov     r8,rdx
        lea     rsi,[rax-1]
        mov     rdx,r9
        mov     r9,-1
        mov     edi,SYSTEM_CLIP_SNAPSHOT
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rdx,CLIPBOARD_FILES
        je      .out
.missing:
        mov     rax,-1
.out:
        ret
ft_revision:
        mov     edi,SYSTEM_CLIP_COUNT
        mov     eax,SYS_SYSTEM
        syscall
        mov     rax,rdx
        ret
ft_pop_at:
        mov     rsi,rdi
        mov     edi,SYSTEM_CLIP_POP_AT
        mov     eax,SYS_SYSTEM
        syscall
        ret
ft_stat:
        mov     eax,8
        syscall
        ret
ft_mutate:
        mov     r8,rcx
        bts     rdi,MUTATE_CHECK_MEDIA_BIT
        xor     r10d,r10d
        mov     eax,11
        syscall
        ret
