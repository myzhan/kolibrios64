; Native frontend for the stock Dino runner. core.inc is the x86-64
; translation of its physics, animation, obstacles and scoring.
WINDOW_CLIENT_WIDTH = 600
WINDOW_CLIENT_HEIGHT = 200
DEMO_X = (1024-600)/2
DEMO_Y = (768-200)/2
include '../common/rgb-demo.inc'

virtual at RGB_DATA_END
epoch rq 1
next_frame rq 1
seed rd 1
align 16
dino_bss:
end virtual

main:
        and     rsp,-16                 ; System V AMD64 call alignment
        set_native_caption caption
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     [epoch],rdx
        mov     [next_frame],rdx
        or      edx,1
        mov     [seed],edx
        call    runnerInit
.event:
        call    frameScheduled
        mov     rsi,EVENT_FOREVER
        test    eax,eax
        jz      .wait
        xor     esi,esi
        xor     edi,edi
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     rsi,[next_frame]
        sub     rsi,rdx
        jg      .wait
        add     rdx,3                   ; original 30 ms frame period
        mov     [next_frame],rdx
        call    runnerUpdate
        xor     esi,esi
.wait:
        mov     edi,EVENT_KEY
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    al,EVENT_KEY
        jz      .event
        mov     eax,SYS_READ_KEY
        syscall
        mov     edi,edx
        and     edi,0x17f
        test    dl,0x80
        jnz     .up
        call    runnerOnKeyDown
        jmp     .event
.up:
        call    runnerOnKeyUp
        jmp     .event

getTimeStamp:
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        sub     rdx,[epoch]
        imul    eax,edx,10
        ret

rand:
        imul    eax,[seed],1103515245
        add     eax,12345
        mov     [seed],eax
        shr     eax,1
        ret

graphicsFillBackground:
        lea     rdi,[frame]
        mov     ecx,CLIENT_W * CLIENT_H
        mov     eax,0xf7f7f7
        rep     stosd
        ret
graphicsRender:
        jmp     present_canvas

; System V arguments: atlas X/Y, client X/Y, width, height. The game
; uses a 150-pixel playfield inset 25 pixels from the top of the client.
graphicsBlitAtlasImage:
        add     ecx,25
        test    edx,edx
        jns     .left
        sub     edi,edx
        add     r8d,edx
        xor     edx,edx
.left:
        test    ecx,ecx
        jns     .top
        sub     esi,ecx
        add     r9d,ecx
        xor     ecx,ecx
.top:
        mov     eax,CLIENT_W
        sub     eax,edx
        cmp     r8d,eax
        cmovg   r8d,eax
        mov     eax,165                 ; stock buffer ends above the bottom pad
        sub     eax,ecx
        cmp     r9d,eax
        cmovg   r9d,eax
        test    r8d,r8d
        jle     .done
        test    r9d,r9d
        jle     .done
        imul    esi,1233
        add     edi,esi
        lea     rsi,[atlas]
        add     rsi,rdi
        imul    ecx,CLIENT_W
        add     edx,ecx
        lea     rdi,[frame]
        lea     rdi,[rdi+rdx*4]
        lea     r10,[palette]
.row:
        xor     ecx,ecx
.pixel:
        movzx   eax,byte [rsi+rcx]
        test    eax,eax
        jz      .next
        mov     eax,[r10+rax*4]
        mov     [rdi+rcx*4],eax
.next:
        inc     ecx
        cmp     ecx,r8d
        jb      .pixel
        add     rsi,1233
        add     rdi,STRIDE
        dec     r9d
        jnz     .row
.done:
        ret

caption db 'DINO [JUMP-UP/SPACE DUCK-DOWN RESTART-JUMP/ENTER]'
.end:
palette dd 0,0x535353,0xf7f7f7,0xffffff,0xdadada
atlas file 'sprites.bin'
include 'core.inc'
