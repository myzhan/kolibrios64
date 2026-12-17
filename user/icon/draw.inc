B_COLOR = 0x335599
macro label6 x,y,color,source
        lea     rsi,[source]
        lea     r8,[frame+(y-24)*STRIDE+x*4]
        mov     ebx,color
        call    draw_text6
end macro

draw_window:
        call    read_button_style
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xffffff
        canvas_box 20,35-24,260,200,0x3366cc
        canvas_box 149,35-24,1,200,0xffffff
        canvas_box 20,134-24,260,1,0xffffff
        xor     r12d,r12d
.row:
        xor     r13d,r13d
.column:
        mov     ecx,r13d
        mov     edx,r12d
        call    signed_grid
        call    find_icon
        mov     ecx,0x5577cc
        cmp     eax,-1
        je      .tile
        mov     ecx,0xcc5555
        cmp     eax,[selected]
        jne     .tile
        mov     ecx,0xe7e05a
.tile:
        imul    edi,r13d,26
        add     edi,20
        imul    esi,r12d,20
        add     esi,35-24
        canvas_button edi,esi,25,19,ecx
        inc     r13d
        cmp     r13d,10
        jb      .column
        inc     r12d
        cmp     r12d,10
        jb      .row
        call    draw_icon
        canvas_button 20,290-24,72,11,B_COLOR
        canvas_button 20,304-24,72,11,B_COLOR
        canvas_button 20,318-24,72,11,B_COLOR
        canvas_button 20,331-24,259,11,B_COLOR
        canvas_button 20,345-24,127,11,B_COLOR
        canvas_button 152,345-24,127,11,B_COLOR
        canvas_button 20,374-24,72,17,B_COLOR
        canvas_button 96,374-24,72,17,B_COLOR
        canvas_button 172,374-24,107,17,B_COLOR
        label6 40,292,0xffffff,title_text
        label6 31,306,0xffffff,app_text
        label6 25,320,0xffffff,param_text
        label6 111,333,0xffffff,apply_text
        label6 60,347,0xffffff,add_label
        label6 182,347,0xffffff,remove_label
        label6 26,378,0xffffff,x_label
        label6 102,378,0xffffff,y_label
        label6 208,378,0xffffff,reset_label
        label6 20,396,0,keys
        mov     rsi,[message]
        test    rsi,rsi
        jnz     .message
        lea     rsi,[choose_text]
.message:
        lea     r8,[frame+(361-24)*STRIDE+20*4]
        xor     ebx,ebx
        call    draw_text6
        cmp     dword [icon_total],0
        je      .done
        call    print_strings
.done:
        jmp     present_canvas

draw_icon:
        label6 6,249,0,left_label
        label6 287,249,0,right_label
        xor     r12d,r12d
        lea     r13,[frame+(238-24)*STRIDE+15*4]
.tile:
        mov     eax,[cur_band]
        add     eax,r12d
        shl     eax,12
        lea     rsi,[strip_file]
        add     rsi,rax
        mov     rdi,r13
        mov     ecx,32
.row:
        mov     edx,32
.pixel:
        lodsd
        test    eax,0xff000000
        jz      .transparent
        and     eax,0xffffff
        mov     [rdi],eax
.transparent:
        add     rdi,4
        dec     edx
        jnz     .pixel
        add     rdi,STRIDE-32*4
        loop    .row
        add     r13,34*4
        inc     r12d
        cmp     r12d,8
        jb      .tile
        label6 45,278,0,rep_text
        mov     eax,[cur_band]
        mov     ebx,0xff
        lea     r8,[frame+(278-24)*STRIDE+85*4]
        call    draw_number
        mov     eax,[cur_band]
        add     eax,7
        lea     r8,[frame+(278-24)*STRIDE+113*4]
        call    draw_number
        mov     eax,ICON_COUNT
        lea     r8,[frame+(278-24)*STRIDE+157*4]
        call    draw_number
        cmp     dword [icon_total],0
        je      .done
        call    current_icon
        mov     eax,[rdi+ICON_IMAGE]
        mov     ebx,0xff0000
        lea     r8,[frame+(278-24)*STRIDE+241*4]
        call    draw_number
        call    current_icon
        mov     eax,[rdi+ICON_IMAGE]
        sub     eax,[cur_band]
        cmp     eax,7
        ja      .done
        imul    edi,eax,34
        add     edi,14
        canvas_box edi,271-24,34,3,0xff0000
.done:
        ret

draw_number:
        mov     ecx,3
        mov     edi,10
        lea     rsi,[temp]
.digit:
        xor     edx,edx
        div     edi
        add     dl,'0'
        mov     [rsi+rcx-1],dl
        loop    .digit
        mov     byte [rsi+3],0
        jmp     draw_text6

print_strings:
        call    current_icon
        mov     r15,rdi
        mov     eax,[r15+ICON_X]
        lea     rdi,[x_text]
        call    signed_text
        mov     eax,[r15+ICON_Y]
        lea     rdi,[y_text]
        call    signed_text
        mov     r12d,EDIT_TITLE
.next:
        mov     r13d,96
        imul    r14d,r12d,14
        add     r14d,292-24-14
        xor     ebx,ebx
        mov     edx,30
        cmp     r12d,EDIT_X
        jae     .coordinate
        lea     rsi,[field_offsets-4]
        mov     esi,[rsi+r12*4]
        add     rsi,r15
        jmp     .field
.coordinate:
        mov     r13d,47
        mov     r14d,378-24
        mov     ebx,0xffffff
        mov     edx,4
        lea     rsi,[x_text]
        cmp     r12d,EDIT_X
        je      .field
        add     r13d,76
        lea     rsi,[y_text]
.field:
        cmp     r12d,[editing]
        jne     .text
        lea     rdi,[field]
        call    http_field_view
        cmp     byte [select_all],0
        je      .caret
        mov     ebx,0xffffff
        mov     edx,180
        cmp     r12d,EDIT_X
        jb      .selection
        mov     edx,24
.selection:
        canvas_box r13d,r14d,edx,9,0x107a30
        jmp     .active
.caret:
        imul    edi,[field_column],6
        add     edi,r13d
        canvas_box edi,r14d,1,9,ebx
.active:
        lea     rsi,[name_view]
.text:
        lea     rdi,[temp]
        mov     ecx,30
        call    copy_bounded_text
        lea     rsi,[temp]
        imul    eax,r14d,STRIDE
        lea     r8,[frame]
        add     r8,rax
        lea     r8,[r8+r13*4]
        call    draw_text6
        inc     r12d
        cmp     r12d,EDIT_Y
        jbe     .next
        ret

left_label db '<',0
right_label db '>',0
rep_text db 'ICONS     -     OF    , SELECTED',0
title_text db 'TITLE',0
app_text db 'APP NAME',0
param_text db 'PARAMETERS',0
apply_text db 'APPLY CHANGES',0
add_label db 'ADD ICON',0
remove_label db 'REMOVE ICON',0
choose_text db 'CLICK BUTTON ON ICON POSITION FOR EDIT',0
x_label db 'X',0
y_label db 'Y',0
reset_label db 'RESET',0
keys db 'PgUp/PgDn select   Arrows move   F2 save',0
