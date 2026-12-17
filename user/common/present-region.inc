; EDX width and R8D height of a fixed-pitch canvas's top-left rectangle.
; Keep the full canvas in place and let the kernel advance by STRIDE.
present_region:
        sub     rsp,BLIT_RECORD_BYTES
        xor     eax,eax
        mov     [rsp+BLIT_DST_X],rax
        mov     [rsp+BLIT_WIDTH],edx
        mov     [rsp+BLIT_HEIGHT],r8d
        mov     [rsp+BLIT_SRC_X],rax
        mov     dword [rsp+BLIT_SRC_WIDTH],CLIENT_W
        mov     dword [rsp+BLIT_SRC_HEIGHT],CLIENT_H
        lea     rax,[frame]
        mov     [rsp+BLIT_PIXELS],rax
        mov     qword [rsp+BLIT_STRIDE],STRIDE
        mov     edi,SYSTEM_BLIT_BITMAP
        mov     esi,BLIT_CLIENT_RELATIVE
        mov     rdx,rsp
        mov     eax,SYS_SYSTEM
        syscall
        add     rsp,BLIT_RECORD_BYTES
        ret
