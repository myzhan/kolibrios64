paint:
        xor     ebp, ebp
.row:
        xor     r12d, r12d
.cell:
        imul    eax, ebp, PITCH
        add     eax, r12d
        lea     rdi, [board+PITCH+1]
        movzx   eax, byte [rdi+rax]
        imul    edi, r12d, 21
        imul    esi, ebp, 21
        cmp     al, EMPTY
        jne     .tile
        canvas_box edi,esi,21,21,0xb2b4bf
        jmp     .next
.tile:
        imul    eax, 21*21*4
        lea     rdx, [tiles]
        imul    esi, CLIENT_W
        add     edi, esi
        lea     rsi, [rdx+rax]
        lea     rdx, [frame]
        lea     rdi, [rdx+rdi*4]
        mov     edx, 21
.scan:
        mov     ecx, 21
        rep movsd
        add     rdi, STRIDE-21*4
        dec     edx
        jnz     .scan
.next:
        inc     r12d
        cmp     r12d, [dim_cells]
        jb      .cell
        inc     ebp
        cmp     ebp, [dim_cells]
        jb      .row
        mov     esi, [side]
        mov     edx, esi
        canvas_box 0,esi,edx,35,WORK
        mov     esi, [side]
        add     esi, 7
        mov     edi, 10
        mov     edx, 90
        call    button
        mov     esi, [side]
        add     esi, 7
        mov     edi, 105
        mov     edx, 20
        call    button
        mov     eax, [side]
        add     eax, 13
        imul    eax, STRIDE
        lea     r8, [frame+16*4]
        add     r8, rax
        lea     rsi, [new_text]
        mov     ebx, 0x121212
        call    draw_text6
        mov     eax, [side]
        add     eax, 13
        imul    eax, STRIDE
        lea     r8, [frame+112*4]
        add     r8, rax
        mov     eax, [mode]
        lea     rsi, [letters]
        lea     rsi, [rsi+rax*2]
        call    draw_text6
        mov     eax, [remaining]
        lea     rdi, [digits]
        call    format_decimal
        mov     eax, [side]
        add     eax, 14
        mov     edx, eax
        shr     edx, 1
        imul    eax, STRIDE
        lea     r8, [frame+48*4]
        add     r8, rax
        lea     r8, [r8+rdx*4]
        lea     rsi, [digits]
        mov     ebx, 0x121212
        call    draw_text6
        cmp     dword [ended], 0
        je      .upload
        mov     ebp, [side]
        shr     ebp, 1
        lea     edi, [rbp-70]
        lea     esi, [rbp-20]
        canvas_box edi,esi,140,40,0x666666
        lea     edi, [rbp-69]
        lea     esi, [rbp-19]
        canvas_box edi,esi,138,38,WORK
        lea     rsi, [win_text]
        cmp     dword [remaining], 0
        je      .message
        lea     rdi, [result_text]
        lea     rsi, [result_label]
        mov     ecx, result_label.end-result_label
        rep movsb
        mov     eax, [remaining]
        call    format_decimal
        lea     rsi, [result_text]
.message:
        mov     rdi, rsi
        xor     eax, eax
        mov     ecx, 24
        repne scasb
        mov     eax, 23
        sub     eax, ecx
        imul    eax, 3
        mov     edx, ebp
        sub     edx, eax
        lea     eax, [rbp-4]
        imul    eax, CLIENT_W
        add     eax, edx
        lea     r8, [frame]
        lea     r8, [r8+rax*4]
        mov     ebx, 0x121212
        call    draw_text6
.upload:
        mov     edx, [side]
        lea     r8d, [rdx+35]
        jmp     present_region

include '../common/present-region.inc'

button:
        push    rdi
        push    rsi
        push    rdx
        canvas_box edi,esi,edx,20,0x888888
        pop     rdx
        pop     rsi
        pop     rdi
        inc     edi
        inc     esi
        sub     edx, 2
        canvas_box edi,esi,edx,18,0xdce0e7
        ret

virtual at 0
source_tiles:: file 'boxes.raw'
end virtual
tiles:
        repeat 5*21*21
                load pixel:3 from source_tiles:(%-1)*3
                dd pixel
        end repeat
letters db 'S',0,'M',0,'L',0
new_text db 'New Game [F2]',0
win_text db 'Epic WIN!!1',0
result_label db 'Result: '
.end:
