include '../common/cmm64.inc'
include 'core.inc'

; SYSTEM_POINTER_CLIENT returns absolute screen coordinates in R9, live
; buttons in RDX and displayed client size in R8. Do not consume key or
; click events, or persist a maximized/shaded frame as normal geometry.
NotesPointer:
        mov     esi,edi
        mov     edi,SYSTEM_POINTER_CLIENT
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .inactive
        cmp     esi,r8d
        jne     .inactive
        mov     eax,r9d
        and     edx,1
        shl     rdx,32
        or      rax,rdx
        ret
.inactive:
        mov     rax,-1
        ret
