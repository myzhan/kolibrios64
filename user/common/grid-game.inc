; Common window, input and 6x9 text for the small board games.
include 'rgb-demo.inc'
include 'kolibri-random.inc'
include 'text6.inc'
font6 file '../charsets/fonts/cp866-6x9.raw'

; RDI = byte array, ECX = count. Deal a permutation of 0..count-1.
shuffle_cells:
        xor     eax,eax
.init:
        mov     [rdi+rax],al
        inc     eax
        cmp     eax,ecx
        jb      .init
.swap:
        call    random_below
        dec     ecx
        mov     dl,[rdi+rcx]
        mov     dh,[rdi+rax]
        mov     [rdi+rcx],dh
        mov     [rdi+rax],dl
        cmp     ecx,1
        ja      .swap
        ret

; Return client X/Y in EBX/EAX and the press flags in EDX.
; F2 starts another round, Esc exits.
grid_wait:
        mov     edi,EVENT_MASK or EVENT_AUX_POINTER
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    al,EVENT_KEY
        jz      .pointer
        mov     eax,SYS_READ_KEY
        syscall
        cmp     edx,1
        je      quit
        cmp     edx,0x3c
        jne     grid_wait
        stc
        ret
.pointer:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS or POLL_RIGHT_PRESS
        jz      grid_wait
        movzx   ebx,ax
        shr     eax,16
        clc
        ret

macro grid_text x,y,ink,label
        lea     r8,[frame+4*((y)*CLIENT_W+(x))]
        lea     rsi,[label]
        mov     ebx,ink
        call    draw_text6
end macro
