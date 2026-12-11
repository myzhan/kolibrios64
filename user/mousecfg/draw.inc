draw_panel:
        canvas_box 0,0,CLIENT_W,CLIENT_H,WORK
        canvas_box 18,18,CLIENT_W-36,130,FIELD
        canvas_text 128,43,0x2c343c,try_1
        canvas_text 128,63,0x2c343c,try_2
        lea     rsi,[base_palette]
        lea     rdi,[ink]
        mov     ecx,7
        rep movsd
        mov     eax,[held]
        test    al,1
        jz      .right
        mov     dword [ink+12],0xff0000
.right:
        test    al,2
        jz      .middle
        mov     dword [ink+16],0xff0000
.middle:
        cmp     qword [wheel_until],0
        je      .held
        mov     dword [ink+20],0xffff00
.held:
        test    al,4
        jz      .image
        mov     dword [ink+20],0xff0000
.image:
        lea     rsi,[mouse_image]
        lea     rdi,[frame+(34*CLIENT_W+48)*4]
        lea     r8,[ink]
        mov     edx,100
.row:
        mov     ecx,59
.pixel:
        lodsb
        movzx   eax,al
        mov     eax,[r8+rax*4]
        stosd
        loop    .pixel
        add     rdi,(CLIENT_W-59)*4
        dec     edx
        jnz     .row
        xor     r12d,r12d
.number:
        imul    r13d,r12d,30
        add     r13d,163
        lea     esi,[r13-1]
        canvas_box 17,esi,72,20,0xc5bdb9
        canvas_box 18,r13d,35,18,0x7e7e7e
        lea     esi,[r13+1]
        canvas_box 19,esi,33,16,0xffffff
        canvas_box 53,r13d,17,18,0x7887a6
        canvas_box 71,r13d,17,18,0x7887a6
        lea     esi,[r13+1]
        canvas_text 58,esi,0xfefefe,plus
        lea     esi,[r13+1]
        canvas_text 76,esi,0xfefefe,minus
        lea     rax,[values]
        mov     eax,[rax+r12*4]
        lea     rdi,[decimal]
        call    format_decimal
        lea     rcx,[decimal]
        sub     rdi,rcx
        dec     edi
        imul    edi,-8
        add     edi,47
        lea     esi,[r13+2]
        mov     edx,0x333333
        call    draw_text
        lea     rax,[labels]
        mov     rcx,[rax+r12*8]
        mov     edi,98
        lea     esi,[r13+2]
        xor     edx,edx
        call    draw_text
        inc     r12d
        cmp     r12d,3
        jb      .number
        xor     r12d,r12d
.box:
        imul    r13d,r12d,27
        add     r13d,256
        canvas_box 18,r13d,14,14,0x7e7e7e
        lea     esi,[r13+1]
        canvas_box 19,esi,12,12,0xffffff
        lea     rax,[check_order]
        movzx   eax,byte [rax+r12]
        lea     rsi,[values]
        cmp     dword [rsi+rax*4],1
        jne     .text
        lea     esi,[r13+3]
        canvas_box 21,esi,8,8,0x586786
.text:
        lea     rax,[labels+24]
        mov     rcx,[rax+r12*8]
        mov     edi,40
        mov     esi,r13d
        xor     edx,edx
        call    draw_text
        inc     r12d
        cmp     r12d,CHECK_COUNT
        jb      .box
        mov     rcx,[message]
        test    rcx,rcx
        jz      .done
        mov     edi,128
        mov     esi,104
        mov     edx,0x2c343c
        call    draw_text
.done:
        jmp     present_canvas
mouse_image file 'mouse.raw'
base_palette dd FIELD,0xabb0b2,0x2d353d,0xffffff,0xffffff,0x2d353d,0xffffff
labels dq speed_label,sens_label,delay_label,key_label,com_label,wrap_label,ps2_legacy_label
plus db '+',0
minus db '-',0
try_1 db 'Click on this area to',0
try_2 db 'check your mouse buttons',0
speed_label db 'Mouse pointer speed divider',0
sens_label db 'Mouse pointer sensitivity',0
delay_label db 'Mouse double click delay',0
key_label db 'Enable mouse emulation using keyboard NumPad (F1)',0
com_label db 'Load mouse driver for COM-port (F2)',0
wrap_label db 'Through screen sides for pointer',0
ps2_legacy_label db 'Legacy PS/2 dual-wheel encoding (F3)',0
