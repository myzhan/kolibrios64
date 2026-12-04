macro label6 x,y,ink,string
        lea     r8, [frame+(y*CLIENT_W+x)*4]
        lea     rsi, [string]
        mov     ebx, ink
        call    draw_text6
end macro

paint:
        canvas_box 0,0,MAIN_W,LONG_H,0xffffff
        mov     eax, [selected]
        xor     edx, edx
        mov     ecx, 9
        div     ecx
        imul    edi, edx, 24
        add     edi, 2
        imul    esi, eax, 24
        add     esi, 22
        canvas_box edi,esi,23,23,0xdddddd
        xor     ebp, ebp
.grid:
        mov     eax, ebp
        xor     edx, edx
        mov     ecx, 3
        div     ecx
        mov     r12d, 0xb0b0b0
        test    edx, edx
        jnz     .line
        mov     r12d, 0x780000
.line:
        imul    edi, ebp, 24
        inc     edi
        canvas_box edi,21,1,217,r12d
        imul    esi, ebp, 24
        add     esi, 21
        canvas_box 1,esi,217,1,r12d
        inc     ebp
        cmp     ebp, 9
        jbe     .grid
        xor     r12d, r12d
.digit:
        lea     rdi, [board]
        movzx   eax, byte [rdi+r12]
        mov     ebx, 0
        cmp     eax, 9
        jbe     .editable
        sub     eax, 10
        mov     ebx, 0x335533
.editable:
        cmp     dword [show_solution], 0
        je      .display
        lea     rdi, [solution]
        movzx   eax, byte [rdi+r12]
.display:
        test    eax, eax
        jz      .next
        dec     eax
        shl     eax, 4
        lea     rsi, [digits_font]
        add     rsi, rax
        mov     eax, r12d
        xor     edx, edx
        mov     ecx, 9
        div     ecx
        imul    eax, 24*CLIENT_W
        imul    edx, 24
        add     eax, edx
        lea     r8, [frame+(26*CLIENT_W+10)*4]
        lea     r8, [r8+rax*4]
        mov     ecx, 16
.glyph:
        lodsb
        xor     edx, edx
.bit:
        shl     al, 1
        jnc     .clear
        mov     [r8+rdx*4], ebx
.clear:
        inc     edx
        cmp     edx, 8
        jb      .bit
        add     r8, STRIDE
        loop    .glyph
.next:
        inc     r12d
        cmp     r12d, 81
        jb      .digit
        label6 5,5,0,new_label
        label6 105,5,0,difficulty
        lea     rdi, [clock_text]
        mov     eax, [level]
        call    format_decimal
        label6 205,5,0,clock_text
        label6 5,246,0,check_label
        label6 5,258,0,space_label
        label6 129,246,0,time_label
        canvas_box 208,257,9,9,0xbbbbbb
        mov     eax, [elapsed]
        xor     edx, edx
        mov     ecx, 100
        div     ecx
        mov     [drawn_second], eax
        xor     edx, edx
        mov     ecx, 60
        div     ecx
        push    rdx
        lea     rdi, [clock_text]
        call    two_digits
        mov     al, ':'
        stosb
        pop     rax
        call    two_digits
        mov     byte [rdi], 0
        label6 188,246,0,clock_text
        mov     rsi, [message]
        test    rsi, rsi
        jz      .panel
        lea     r8, [frame+(269*CLIENT_W+5)*4]
        mov     ebx, 0xff
        call    draw_text6
.panel:
        cmp     dword [expanded], 0
        je      .upload
        label6 5,285,0,own_label
        label6 5,296,0,solve_label
        label6 90,296,0,load_label
        label6 5,306,0,save_label
        label6 90,306,0,save_solution_label
.upload:
        mov     edx, MAIN_W
        mov     r8d, [client_h]
        jmp     present_region

two_digits:
        xor     edx, edx
        mov     ecx, 100
        div     ecx
        mov     eax, edx
        xor     edx, edx
        mov     ecx, 10
        div     ecx
        add     al, '0'
        stosb
        lea     eax, [rdx+'0']
        stosb
        ret

new_label db 'New (N)',0
difficulty db 'Difficult (+/-)',0
check_label db 'Check (C)',0
space_label db 'Solution (Space)',0
time_label db 'Time (T)',0
own_label db 'Input your own Sudoku (I)',0
solve_label db 'Solve (R)',0
load_label db 'Load (L)',0
save_label db 'Save (S)',0
save_solution_label db 'Save solution (A)',0
right_answer db 'Right',0
wrong_answer db 'Not right',0
no_solution db 'It is not solved',0
file_error db 'Error',0
