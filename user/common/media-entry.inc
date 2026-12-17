include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
FRAME_POINTER = 1
demo_bss = 0x100600000
entry:
        cld
        and     rsp,-16
        push    rdi
        lea     rsi,[demo_initial]
        lea     rdi,[demo_rw]
        mov     ecx,demo_initial_end-demo_initial
        rep movsb
        pop     rdi
        call    media_main
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
place:
        mov     edx,esi
        mov     esi,edi
        xor     r10d,r10d
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .out
        set_native_caption caption
        xor     eax,eax
.out:   ret
block_pointer:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        mov     eax,eax
        shl     rdx,32
        or      rax,rdx
        ret
include '../common/native-calls.inc'
font file '../charsets/fonts/cp866-6x9.raw'
