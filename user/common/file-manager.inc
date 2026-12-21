; SysV AMD64 bridges shared by Classic KFM and fNav.
kfm_open:
        mov     rsi,rdi
        jmp     association_open
kfm_media:
        mov     rsi,rdi
        mov     edi,VOLUMES_SNAPSHOT
        mov     eax,SYS_VOLUMES
        syscall
        mov     [rsi],r9
        mov     eax,r8d
        ret
kfm_mutate:
        mov     r8,rcx
        bts     rdi,MUTATE_CHECK_MEDIA_BIT
        xor     r10d,r10d
        mov     eax,11
        syscall
        ret
; SysV packed result: Unicode, Set 1 code, then the modifier snapshot.
kfm_key_event:
        mov     edi,SYSTEM_READ_KEY_EVENT
        mov     eax,SYS_SYSTEM
        syscall
if defined KFAR_SIDE_KEYS
        test    r9d,INPUT_SIDE_RCTRL shl 8
        movzx   r9d,r9b
        jz      .packed
        or      r9d,256
.packed:
else
        movzx   r9d,r9b
end if
        shl     r9,48
        shl     rdx,32
        or      rax,rdx
        or      rax,r9
        ret

kfm_modifiers:
        mov     edi,SYSTEM_INPUT_ACTIVITY
        mov     eax,SYS_SYSTEM
        syscall
        mov     eax,edx
if defined KFAR_SIDE_KEYS
        test    r8d,INPUT_SIDE_RCTRL
        jz      .done
        or      eax,256
.done:
end if
        ret
; Pop exactly one transition, returning only newly pressed extended buttons.
kfm_side_press:
        mov     edi,SYSTEM_POINTER_EXT
        mov     eax,SYS_SYSTEM
        syscall
        and     eax,edx
        ret
nav_pointer:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        mov     eax,eax
        shl     rdx,32
        or      rax,rdx
        ret
kfm_hscroll:
        mov     rsi,rdi
        mov     edi,SYSTEM_POINTER_HSCROLL
        mov     eax,SYS_SYSTEM
        syscall
        mov     [rsi],edx
        ret
kfm_scroll:
        mov     rsi,rdi
        mov     edi,SYSTEM_POINTER_SCROLL
        mov     eax,SYS_SYSTEM
        syscall
        mov     [rsi],edx
        ret
memcpy:
        mov     rax,rdi
        mov     rcx,rdx
        rep movsb
        ret
memset:
        mov     r8,rdi
        mov     eax,esi
        mov     rcx,rdx
        rep stosb
        mov     rax,r8
        ret
