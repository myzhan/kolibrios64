; Memory Blocks L&V Edition. Two temporary cards stay up until the next pick.
WINDOW_CLIENT_WIDTH = 434
WINDOW_CLIENT_HEIGHT = 291
DEMO_X = 100
DEMO_Y = 100
include '../common/rgb-demo.inc'
include '../common/kolibri-random.inc'
virtual at RGB_DATA_END
bitpict rb 60
bitstat rb 60
picks rd 1
seed rd 1
number rb 16
align 16
CMM_DATA = $
end virtual

main:
        set_native_caption caption
        and     rsp,-16
        lea     rsi,[cmm_initial]
        lea     rdi,[cmm_rw]
        mov     ecx,cmm_initial_end-cmm_initial
        rep movsb
        call    cmm_entry
        jmp     quit

random_slot:
        mov     ecx,60
        jmp     random_below

next_pick:
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    al, EVENT_KEY
        jz      .mouse
        mov     eax, SYS_READ_KEY
        syscall
        cmp     dl, 1
        je      .exit
        cmp     dl, 0x3c
        je      .restart
        jmp     .wait
.mouse:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        ret
.exit:
        mov     eax,-1
        ret
.restart:
        mov     eax,-2
        ret

paint_board:
        push    rbx
        push    rbp
        push    r12
        push    r13
        push    r14
        push    r15
        call    paint
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbp
        pop     rbx
        ret

include 'core.inc'

; Rectangles within the current cell (base R14D/R15D).
macro card_box x,y,w,h,color
        lea     edi, [r14+x]
        lea     esi, [r15+y]
        mov     edx, w
        mov     r8d, h
        mov     ecx, color
        call    fill_box
end macro

paint:
        canvas_box 0, 0, CLIENT_W, CLIENT_H, 0xc0c0c0
        xor     r12d, r12d
.card:
        mov     eax, r12d
        xor     edx, edx
        mov     ecx, 6
        div     ecx
        imul    r14d, eax, 42
        add     r14d, 9
        imul    r15d, edx, 42
        add     r15d, 4
        card_box 0,0,39,39,0x94aece
        lea     rsi, [bitstat]
        movzx   eax, byte [rsi+r12]
        test    eax, eax
        jnz     .face
        card_box 1,1,37,37,0xffffff
        card_box 37,2,1,36,0xdedede
        card_box 2,37,35,1,0xdedede
        card_box 2,2,35,35,0xbdc7d6
        jmp     .next
.face:
        mov     ecx, 0xefebef
        cmp     eax, 1
        jne     .border
        mov     ecx, 0x94db00
.border:
        card_box 1,1,37,37,ecx
        card_box 3,3,33,33,0xefebef
        lea     rsi, [bitpict]
        movzx   eax, byte [rsi+r12]
        dec     eax
        shl     eax, 10
        lea     rsi, [images]
        add     rsi, rax
        imul    edi, r15d, CLIENT_W
        add     edi, r14d
        lea     rdx, [frame+4*(3*CLIENT_W+3)]
        lea     rdi, [rdx+rdi*4]
        lea     r8, [palette]
        mov     ebx, 32
.row:
        mov     ecx, 32
.pixel:
        movzx   eax, byte [rsi]
        inc     rsi
        mov     eax, [r8+rax*4]
        stosd
        loop    .pixel
        add     rdi, (CLIENT_W-32)*4
        dec     ebx
        jnz     .row
.next:
        inc     r12d
        cmp     r12d, 60
        jb      .card
        canvas_box 5,256,425,1,0xffffff
        canvas_box 5,257,425,29,0xece8e2
        canvas_box 14,260,108,22,0xcac7c0
        lea     rsi, [new_text]
        lea     r8, [frame+4*(268*CLIENT_W+27)]
        mov     ebx, 0x222222
        call    draw_text6
        lea     rsi, [count_text]
        lea     r8, [frame+4*(268*CLIENT_W+155)]
        call    draw_text6
        mov     eax, [picks]
        lea     rdi, [number]
        call    format_decimal
        lea     rsi, [number]
        lea     r8, [frame+4*(268*CLIENT_W+195)]
        call    draw_text6
        jmp     present_canvas

include '../common/text6.inc'
font6 file '../charsets/fonts/cp866-6x9.raw'
caption db 'Memory Blocks L&V Edition'
.end:
new_text db 'New  game (F2)',0
count_text db 'Count:',0
images file 'mblocksi.raw'
palette file 'mblocksp.raw'
