; Classic MeView toolbar and dialogs. Pack the visible rectangle after
; drawing so the common 6x9 and UTF-8 routines can use a constant stride.
macro label6 x,y,label
        lea     rsi,[label]
        lea     r8,[frame+(x)*4+(y)*STRIDE]
        mov     ebx,0xddeeff
        call    draw_text6
end macro

draw_window:
        cmp     dword [drawing_panel],1
        je      draw_file
        cmp     dword [drawing_panel],3
        je      draw_info
        cmp     dword [drawing_panel],4
        je      draw_background
        lea     rdi,[frame]
        mov     ecx,[wnd_height]
        imul    ecx,CLIENT_W
        mov     eax,0xffffff
        rep stosd
        repeat 4
                canvas_box 10+48*(%-1),5,46,20,0x780078
                label6 21+48*(%-1),11,buttext+5*(%-1)
        end repeat
        mov     rsi,[status]
        test    rsi,rsi
        jz      drawimage
        lea     r8,[frame+32*STRIDE+5*4]
        mov     ebx,0xac0000
        call    draw_text6
        jmp     present

drawimage:
        cmp     qword [pixels],0
        je      present
        mov     eax,[top_row]
        imul    eax,[width]
        add     eax,[left_col]
        mov     rsi,[pixels]
        lea     rsi,[rsi+rax*4]
        lea     rdi,[frame+31*STRIDE+5*4]
        mov     edx,CLIENT_H-36
        cmp     edx,[height]
        cmova   edx,[height]
        mov     r8d,CLIENT_W-10
        cmp     r8d,[width]
        cmova   r8d,[width]
        mov     r9d,[width]
        shl     r9d,2
.row:
        mov     r10,rsi
        mov     r11,rdi
        mov     ecx,r8d
        rep movsd
        lea     rsi,[r10+r9]
        lea     rdi,[r11+STRIDE]
        dec     edx
        jnz     .row
        jmp     present

draw_file:
        canvas_box 5,30,300,80,0x780078
        label6 15,37,file_label
        canvas_box 15,51,270,18,0xffffff
        lea     rdi,[edit_path]
        mov     ecx,[cursor]
        xor     r12d,r12d
.back:
        test    ecx,ecx
        jz      .start
        call    line_previous
        inc     r12d
        cmp     r12d,31
        jb      .back
.start:
        mov     [first_col],ecx
        lea     rsi,[rdi+rcx]
        mov     edx,32
.next:
        cmp     byte [rdi+rcx],0
        je      .display
        call    line_next
        dec     edx
        jnz     .next
.display:
        add     rcx,rdi
        sub     rcx,rsi
        lea     rdi,[view]
        rep movsb
        mov     byte [rdi],0
        cmp     byte [select_all],0
        je      .caret
        canvas_box 15,51,270,18,0xbbddff
        jmp     .text
.caret:
        lea     edi,[19+r12*8]
        canvas_box edi,52,1,16,0
.text:
        canvas_text 19,52,0,view
        canvas_box 15,77,86,20,0xac0000
        label6 23,83,browse_label
        canvas_box 201,77,79,20,0xac0000
        label6 235,83,ok_btn
        jmp     present

draw_info:
        canvas_box 5,30,330,80,0x780078
        label6 15,36,info_label
        canvas_text 91,32,0xddeeff,loaded_name
        repeat 4
                label6 15,51+14*(%-1),fitext+15*(%-1)
                mov     eax,[file_size+4*(%-1)]
                lea     rdi,[view]
                call    format_decimal
                label6 116,51+14*(%-1),view
        end repeat
        jmp     present

draw_background:
        canvas_box 5,30,200,80,0x780078
        label6 46,38,bgrdtext
        canvas_box 70,52,10,10,0xe0e0e0
        canvas_box 70,67,10,10,0xe0e0e0
        label6 86,53,tiled
        label6 86,68,stretch
        canvas_box 70,82,60,20,0xac0000
        label6 94,88,ok_btn
        lea     r8,[frame+53*STRIDE+72*4]
        cmp     dword [bgrmode],BACKGROUND_TILE
        je      .mark
        add     r8,15*STRIDE
.mark:
        lea     rsi,[vflag]
        xor     ebx,ebx
        call    draw_text6
present:
        lea     rdi,[frame]
        mov     rsi,rdi
        mov     r8d,[wnd_height]
        mov     r10d,[wnd_width]
        mov     eax,[drawing_panel]
        test    eax,eax
        jz      .size
        lea     rsi,[frame+30*STRIDE+5*4]
        lea     r10,[dialog_widths]
        mov     r10d,[r10+rax*4]
        mov     r8d,80
.size:
        mov     edx,r8d
.pack:
        mov     r9,rsi
        mov     ecx,r10d
        rep movsd
        lea     rsi,[r9+STRIDE]
        dec     edx
        jnz     .pack
        lea     rdi,[frame]
        mov     esi,CLIENT_X
        mov     edx,CLIENT_Y
        mov     eax,SYS_BLIT
        syscall
        ret
buttext db 'FILE',0,'OPEN',0,'INFO',0,'BGRD',0
file_label db 'File',0
browse_label db 'Browse (F2)',0
info_label db 'File info',0
fitext db 'FILE SIZE     ',0,'X SIZE        ',0,'Y SIZE        ',0,'BITS PER PIXEL',0
bgrdtext db 'SET AS BACKGROUND:',0
tiled db 'TILED',0
stretch db 'STRETCH',0
ok_btn db 'Ok',0
vflag db 'x',0
