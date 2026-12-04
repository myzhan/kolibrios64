; LIGHTS v0.002. Turn all 25 lamps on, toggling a cell and its four neighbours.
WINDOW_CLIENT_WIDTH = 270
WINDOW_CLIENT_HEIGHT = 280
DEMO_X = 100
DEMO_Y = 100
include '../common/rgb-demo.inc'
virtual at RGB_DATA_END
lamps rd 1
end virtual

main:
        set_native_caption caption
.draw:
        canvas_box 0, 0, CLIENT_W, CLIENT_H, 0xccddff
        lea     rsi, [heading]
        lea     r8, [frame+4*(8*CLIENT_W+8)]
        mov     ebx, 0x224422
        call    draw_text6
        canvas_box 181, 5, 13, 13, 0xff6611
        xor     r12d, r12d
.row:
        xor     r13d, r13d
.cell:
        imul    edi, r13d, 35
        add     edi, 50
        imul    esi, r12d, 35
        add     esi, 50
        lea     eax, [r12+r12*4]
        add     eax, r13d
        mov     ecx, 0x0000f8
        mov     edx, 0xffff00
        bt      [lamps], eax
        cmovc   ecx, edx
        mov     edx, 34
        mov     r8d, 34
        call    fill_box
        inc     r13d
        cmp     r13d, 5
        jb      .cell
        inc     r12d
        cmp     r12d, 5
        jb      .row
        cmp     dword [lamps], (1 shl 25)-1
        jne     .present
        canvas_text 80, 250, 0xff22ff, win_text
.present:
        call    present_canvas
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
        je      quit
        jmp     .wait
.mouse:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ebx, ax
        shr     eax, 16
        lea     edx, [rbx-181]
        cmp     edx, 13
        jae     .grid
        lea     edx, [rax-5]
        cmp     edx, 13
        jb      quit
.grid:
        sub     ebx, 50
        cmp     ebx, 175
        jae     .wait
        sub     eax, 50
        cmp     eax, 175
        jae     .wait
        xor     edx, edx
        mov     ecx, 35
        div     ecx
        cmp     edx, 34
        je      .wait
        imul    esi, eax, 5
        mov     eax, ebx
        xor     edx, edx
        div     ecx
        cmp     edx, 34
        je      .wait
        add     esi, eax
        lea     rdx, [masks]
        mov     eax, [rdx+rsi*4]
        xor     [lamps], eax
        jmp     .draw

include '../common/text6.inc'
font6 file '../charsets/fonts/cp866-6x9.raw'
caption db 'LIGHTS v0.002'
.end:
heading db 'LIGHTS v0.002          [ESC]     - quit',0
win_text db 'Congratulations!!!',0
align 4
masks:
repeat 25
        index = %-1
        mask = 1 shl index
        if index mod 5 > 0
                mask = mask or (1 shl (index-1))
        end if
        if index mod 5 < 4
                mask = mask or (1 shl (index+1))
        end if
        if index >= 5
                mask = mask or (1 shl (index-5))
        end if
        if index < 20
                mask = mask or (1 shl (index+5))
        end if
        dd mask
end repeat
