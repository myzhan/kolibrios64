use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
include IMPORTS
virtual at 0x100600000
bcc_bss = $
end virtual

entry:
        cld
        fninit
        and     rsp,-16
        lea     rsi,[bcc_initial]
        lea     rdi,[bcc_rw]
        mov     ecx,bcc_initial_end-bcc_initial
        rep movsb
        lea     rbx,[bcc_constructors]
        lea     r12,[bcc_constructors_end]
.init:
        cmp     rbx,r12
        jae     .main
        call    qword [rbx]
        add     rbx,8
        jmp     .init
.main:
        call    bcc_main
        mov     edi,eax
        xor     eax,eax
        syscall
native_call:
        mov     rax,rdi
        mov     rdi,rsi
        mov     rsi,rdx
        mov     rdx,rcx
        mov     r10,r8
        syscall
        ret
blit:
        mov     r8d,edx
        mov     r10d,esi
        mov     esi,192
        mov     edx,224
        mov     eax,1
        syscall
        ret
text_to:
        mov     r9,rdi
        mov     r10,rcx
        xor     r8d,r8d
        mov     edi,159
        mov     eax,13
        syscall
        ret
pointer_event:
        mov     edi,0x434c4e54
        mov     eax,3
        syscall
        mov     eax,eax
        shl     rdx,32
        or      rax,rdx
        ret
keyboard_event:
        mov     edi,204
        mov     eax,13
        syscall
        movzx   eax,ax
        shl     edx,16
        or      eax,edx
        shl     r9,32
        or      rax,r9
        ret
include CORE
