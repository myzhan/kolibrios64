; SysV entry points used by the JPEG decoder on the private native app stack.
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

if ~ defined JPEG_RAW_PLUGIN
k64_image_resize:
        mov     rsi,rdi
        mov     edi,SYSTEM_HEAP_RESIZE
        mov     eax,SYS_SYSTEM
        syscall
        ret

k64_image_rewind:
        xor     esi,esi
        xor     edx,edx
        mov     eax,SYS_SEEK
        syscall
        ret

k64_image_read:
        mov     eax,SYS_READ
        syscall
        ret

end if

k64_jpeg_setjmp:
        mov     [rdi],rbx
        mov     [rdi+8],rbp
        mov     [rdi+16],r12
        mov     [rdi+24],r13
        mov     [rdi+32],r14
        mov     [rdi+40],r15
        lea     rax,[rsp+8]
        mov     [rdi+48],rax
        mov     rax,[rsp]
        mov     [rdi+56],rax
        xor     eax,eax
        ret

k64_jpeg_longjmp:
        mov     rbx,[rdi]
        mov     rbp,[rdi+8]
        mov     r12,[rdi+16]
        mov     r13,[rdi+24]
        mov     r14,[rdi+32]
        mov     r15,[rdi+40]
        mov     rsp,[rdi+48]
        mov     eax,1
        jmp     qword [rdi+56]
