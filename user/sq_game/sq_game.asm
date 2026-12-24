; Alexei Ershov's SQ_game, updated by leency and diamond.
; The 4x4 variant flips a whole row and column with a single shared cell.
WINDOW_CLIENT_WIDTH = 184
WINDOW_CLIENT_HEIGHT = 224
DEMO_X = 200
DEMO_Y = 200
include '../common/rgb-demo.inc'
virtual at RGB_DATA_END
generator rd 1
field rd 1
moves rd 1
digits rb 12
end virtual

main:
        set_native_caption caption
.new:
        mov     dword [moves],0
        mov     eax,[generator]
        sub     eax,43ab45b5h
        ror     eax,1
        xor     eax,32c4324fh
        ror     eax,1
        mov     [generator],eax
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        xor     edx,0xdeadbeef
        add     edx,[generator]
        mov     ecx,16
.seed:
        shr     edx,1
        rcl     word [field],1
        loop    .seed
.draw:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xddd7cf
        canvas_box 20,194,83,22,0x5080d0
        canvas_text 23,197,0xddeeff,new_label
        lea     rdi,[digits]
        mov     eax,[moves]
        call    format_decimal
        canvas_text 60,17,0,move_label
        canvas_text 100,17,0,digits
        xor     r12d,r12d
.cell:
        mov     edi,r12d
        and     edi,3
        imul    edi,36
        add     edi,20
        mov     esi,r12d
        shr     esi,2
        imul    esi,36
        add     esi,40
        mov     ecx,0xcc0000
        mov     eax,0x00cc00
        bt      [field],r12d
        cmovc   ecx,eax
        mov     edx,35
        mov     r8d,35
        call    fill_box
        inc     r12d
        cmp     r12d,16
        jb      .cell
        call    present_canvas
.wait:
        mov     edi,EVENT_MASK
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_KEY
        jz      .mouse
        mov     eax,SYS_READ_KEY
        syscall
        cmp     dl,1
        je      quit
        jmp     .wait
.mouse:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      .wait
        movzx   ebx,ax
        shr     eax,16
        sub     ebx,20
        cmp     ebx,144
        jae     .wait
        lea     edx,[rax-194]
        cmp     edx,22
        jae     .grid
        cmp     ebx,83
        jb      .new
.grid:
        sub     eax,40
        cmp     eax,144
        jae     .wait
        xor     edx,edx
        mov     esi,36
        div     esi
        cmp     edx,35
        je      .wait
        lea     ecx,[rax*4]
        mov     edi,15
        shl     edi,cl
        mov     eax,ebx
        xor     edx,edx
        div     esi
        cmp     edx,35
        je      .wait
        mov     ecx,eax
        mov     edx,1111h
        shl     edx,cl
        or      edi,edx
        xor     [field],edi
        inc     dword [moves]
        jmp     .draw
caption db 'Lights'
.end:
move_label db 'MOVE',0
new_label db ' New game',0
