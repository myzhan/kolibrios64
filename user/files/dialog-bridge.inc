; Call a SysV function from Files regardless of the current assembly stack depth.
macro dialog_call fn
        push    rbp
        mov     rbp,rsp
        and     rsp,-16
        call    fn
        mov     rsp,rbp
        pop     rbp
end macro

od_read:
        push    r12
        mov     r12d,edi
        shl     edx,10
        mov     r10d,edx
        mov     rdx,rsi
        call    read_entries
        pop     r12
        ret

od_heap:
        mov     esi,edi
        mov     edi,57                  ; SYSTEM_HEAP_RESIZE
        mov     eax,SYS_SYSTEM
        syscall
        ret

od_open_dir:
open_utf8:
        mov     esi,OPEN_PATH_UTF8
        mov     eax,SYS_OPEN
        syscall
        ret
od_close_dir:
        mov     eax,SYS_CLOSE
        syscall
        ret
od_stat:
        mov     rdx,rsi
        mov     rsi,rdi
        mov     rdi,MUTATE_STAT_PATH or MUTATE_PATH_UTF8
        mov     eax,SYS_MUTATE
        syscall
        ret
kfm_mutate:
        mov     r8,rcx
        mov     rax,MUTATE_PATH_UTF8
        or      rdi,rax
        bts     rdi,MUTATE_CHECK_MEDIA_BIT
        xor     r10d,r10d
        mov     eax,SYS_MUTATE
        syscall
        ret

native_call:
        mov     rax,rdi
        mov     rdi,rsi
        mov     rsi,rdx
        mov     rdx,rcx
        mov     r10,r8
        syscall
        ret

clock_ticks:
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     rax,rdx
        ret

reset_marks:
        mov     byte [batch_mode],0
        dialog_call od_reset
        ret
