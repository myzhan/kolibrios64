; Bulls-and-Cows v0.01, adapted from programs/games/bnc (25/10/2007).
; The native title bar takes the first 24 pixels of the original window.
WINDOW_CLIENT_WIDTH = 250
WINDOW_CLIENT_HEIGHT = 226
DEMO_X = 100
DEMO_Y = 100
include '../common/rgb-demo.inc'

TRIES = 9
ROW_BYTES = 17                  ; original 16 columns plus the terminator
virtual at RGB_DATA_END
seed rd 1
secret rb 4
turn rd 1
posn rd 1
rows rb ROW_BYTES * TRIES
result rb 16
end virtual

main:
        lea     rsi,[title]
        mov     edx,title_end-title
        mov     edi,SYSTEM_WINDOW_TITLE
        mov     eax,SYS_SYSTEM
        syscall
        rdtsc
        xor     eax,edx
        mov     [seed],eax
.new:
        call    new_game
.paint:
        call    paint
.wait:
        mov     edi,EVENT_MASK or EVENT_REDRAW
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_KEY
        jnz     .key
        test    eax,EVENT_POINTER
        jz      .paint
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      .wait
        movzx   ebx,ax
        shr     eax,16
        sub     ebx,190
        cmp     ebx,50
        jae     .wait
        dec     eax
        cmp     eax,16
        jb      .new
        jmp     .wait
.key:
        mov     eax,SYS_READ_KEY
        syscall
        test    dl,0x80
        jnz     .wait
        cmp     dl,1
        je      quit
        cmp     byte [result],0
        jne     .wait
        call    current_row
        cmp     dl,0x1c
        je      .enter
        cmp     dl,0x0e
        je      .back
        cmp     dword [posn],4
        je      .wait
        cmp     edx,0x53
        ja      .wait
        lea     rax,[digits]
        mov     al,[rax+rdx]
        test    al,al
        jz      .wait
        mov     ecx,[posn]
        mov     [rsi+rcx+3],al
        inc     dword [posn]
        jmp     .paint
.back:
        cmp     dword [posn],0
        je      .wait
        dec     dword [posn]
        mov     ecx,[posn]
        mov     byte [rsi+rcx+3],' '
        jmp     .paint
.enter:
        cmp     dword [posn],4
        jne     .wait
        call    check_guess
        jc      .wait
        call    calculate
        mov     eax,[turn]
        add     al,'1'
        mov     [rsi],al
        mov     byte [rsi+1],':'
        inc     dword [turn]
        mov     dword [posn],0
        cmp     byte [rsi+11],'4'
        je      .won
        cmp     dword [turn],TRIES
        jb      .paint
        mov     dword [result],'Key '
        mov     eax,dword [secret]
        mov     dword [result+4],eax
        jmp     .paint
.won:
        mov     dword [result],'Won!'
        jmp     .paint

new_game:
        mov     dword [turn],0
        mov     dword [posn],0
        mov     qword [result],0
        mov     byte [result+8],0
        lea     rdi,[rows]
        mov     ecx,TRIES
.row:
        mov     rax,'        '
        stosq
        stosq
        xor     eax,eax
        stosb
        loop    .row

        ; Original random9 multiplier. Use the high 16 bits and a full-width
        ; divide. Only compare against digits already chosen for this game.
        lea     rdi,[secret]
        xor     ecx,ecx
.retry:
        imul    eax,[seed],0x15a4e35
        inc     eax
        mov     [seed],eax
        shr     eax,16
        xor     edx,edx
        mov     ebx,10
        div     ebx
        add     dl,'0'
        xor     ebx,ebx
.search:
        cmp     ebx,ecx
        je      .store
        cmp     [rdi+rbx],dl
        je      .retry
        inc     ebx
        jmp     .search
.store:
        mov     [rdi+rcx],dl
        inc     ecx
        cmp     ecx,4
        jb      .retry
        ret

current_row:
        imul    eax,[turn],ROW_BYTES
        lea     rsi,[rows]
        add     rsi,rax
        ret

; Set carry when two of the four typed digits are identical.
check_guess:
        mov     ecx,1
.next:
        mov     al,[rsi+rcx+3]
        xor     edi,edi
.compare:
        cmp     al,[rsi+rdi+3]
        je      .duplicate
        inc     edi
        cmp     edi,ecx
        jb      .compare
        inc     ecx
        cmp     ecx,4
        jb      .next
        clc
        ret
.duplicate:
        stc
        ret

; As in bcalculate, cows are all matches minus exact-position matches.
calculate:
        lea     rdi,[secret]
        xor     ecx,ecx
        xor     edx,edx
.digit:
        mov     al,[rsi+rcx+3]
        cmp     al,[rdi+rcx]
        jne     .search
        inc     dl
.search:
        xor     ebx,ebx
.compare:
        cmp     al,[rdi+rbx]
        jne     .skip
        inc     dh
.skip:
        inc     ebx
        cmp     ebx,4
        jb      .compare
        inc     ecx
        cmp     ecx,4
        jb      .digit
        sub     dh,dl
        add     dx,'00'
        mov     word [rsi+9],'B:'
        mov     [rsi+11],dl
        mov     word [rsi+13],'C:'
        mov     al,dh
        mov     [rsi+15],al
        ret

paint:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xffffff
        canvas_box 190,1,50,16,0xaa66cc
        canvas_text 203,1,0xffffff,new_label
        xor     ebp,ebp
.row:
        mov     edi,25
        imul    esi,ebp,16
        add     esi,21
        imul    eax,ebp,ROW_BYTES
        lea     rcx,[rows]
        add     rcx,rax
        xor     edx,edx
        call    draw_text
        inc     ebp
        cmp     ebp,TRIES
        jb      .row
        canvas_text 25,175,0x224422,result
        jmp     present_canvas

title db 'Bulls-and-Cows v0.01'
title_end:
new_label db 'New',0
digits db 0,0,'1234567890'
        db (0x47-($-digits)) dup 0
        db '789',0,'456',0,'1230',0
