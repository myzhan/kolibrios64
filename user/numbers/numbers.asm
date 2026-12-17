; FindNumbers by Artemonische (2010), programs/games/FindNumbers.
WINDOW_CLIENT_WIDTH = 271
WINDOW_CLIENT_HEIGHT = 315
DEMO_X = 300
DEMO_Y = 176
include '../common/grid-game.inc'
include '../common/setup.inc'
virtual at RGB_DATA_END
seed rd 1
target rd 1
left_x rd 1
russian rb 1
cells rb 81
digits rb 3
end virtual

main:
        set_native_caption caption
        mov     edi,SYSTEM_SETUP
        mov     esi,SETUP_GET
        mov     eax,SYS_SYSTEM
        syscall
        mov     ecx,116
        mov     edx,70
        cmp     al,3                   ; ru in setup-languages.inc
        sete    [russian]
        cmove   ecx,edx
        mov     [left_x],ecx
.new:
        lea     rdi,[cells]
        mov     ecx,81
        call    shuffle_cells
        mov     dword [target],10
.draw:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xdcffdc
        canvas_box 0,13,271,1,0x0cff0c
        canvas_box 0,285,271,1,0x0cff0c
        canvas_box 0,299,271,1,0x0cff0c
        cmp     dword [target],91
        je      .win
        cmp     byte [russian],0
        je      .english
        grid_text 4,4,0,title_ru
        grid_text 4,289,0,looking_ru
        grid_text 162,289,0,remaining_ru
        jmp     .footer
.english:
        grid_text 2,4,0,title
        grid_text 2,289,0,looking
        grid_text 156,289,0,remaining
.footer:
        grid_text 2,304,0,author
        canvas_box 155,300,115,14,0xafffaf
        lea     r8,[frame+4*(304*CLIENT_W+180)]
        call    restart_label
        call    counters
        xor     r12d,r12d
        lea     r13,[cells]
        mov     r14d,14
.row:
        xor     r15d,r15d
.cell:
        movzx   ebp,byte [r13+r12]
        add     ebp,10
        cmp     ebp,[target]
        jb      .next
        canvas_box r15d,r14d,29,29,0xafffaf
        imul    eax,r14d,CLIENT_W
        add     eax,r15d
        lea     r8,[frame+4*(11*CLIENT_W+11)]
        lea     r8,[r8+rax*4]
        mov     eax,ebp
        call    number
.next:
        inc     r12d
        add     r15d,30
        cmp     r15d,270
        jb      .cell
        add     r14d,30
        cmp     r12d,81
        jb      .row
        jmp     .present
.win:
        cmp     byte [russian],0
        je      .english_win
        grid_text 70,100,0,victory_ru
        jmp     .restart
.english_win:
        grid_text 70,100,0,victory
.restart:
        canvas_box 100,110,70,20,0xe4dfe1
        lea     r8,[frame+4*(117*CLIENT_W+103)]
        call    restart_label
.present:
        call    present_canvas
.wait:
        call    grid_wait
        jc      .new
        test    edx,POLL_PRESS
        jz      .wait
        cmp     dword [target],91
        jne     .play
        sub     eax,110
        cmp     eax,20
        jae     .wait
        sub     ebx,100
        cmp     ebx,70
        jb      .new
        jmp     .wait
.play:
        lea     ecx,[rax-300]
        cmp     ecx,14
        jae     .grid
        sub     ebx,155
        cmp     ebx,115
        jb      .new
        jmp     .wait
.grid:
        sub     eax,14
        cmp     eax,270
        jae     .wait
        cmp     ebx,270
        jae     .wait
        mov     ecx,30
        xor     edx,edx
        div     ecx
        cmp     edx,29
        je      .wait
        imul    esi,eax,9
        imul    ebp,eax,30
        add     ebp,14
        mov     eax,ebx
        xor     edx,edx
        div     ecx
        cmp     edx,29
        je      .wait
        imul    edi,eax,30
        add     esi,eax
        lea     rdx,[cells]
        movzx   eax,byte [rdx+rsi]
        add     eax,10
        cmp     eax,[target]
        jne     .wait
        inc     dword [target]
        cmp     dword [target],91
        je      .draw
        ; Only the accepted tile and the two counters change during play.
        canvas_box edi,ebp,30,30,0xdcffdc
        canvas_box [left_x],289,12,9,0xdcffdc
        canvas_box 252,289,12,9,0xdcffdc
        call    counters
        jmp     .present

restart_label:
        lea     rsi,[anew]
        lea     rax,[anew_ru]
        cmp     byte [russian],0
        cmovne  rsi,rax
        xor     ebx,ebx
        jmp     draw_text6

counters:
        mov     eax,[target]
        mov     ecx,[left_x]
        lea     r8,[frame+4*289*CLIENT_W]
        lea     r8,[r8+rcx*4]
        call    number
        mov     eax,91
        sub     eax,[target]
        lea     r8,[frame+4*(289*CLIENT_W+252)]
        jmp     number

; Original WriteNumber always prints two decimal places.
number:
        xor     edx,edx
        mov     ecx,10
        div     ecx
        add     al,'0'
        add     dl,'0'
        lea     rsi,[digits]
        mov     [rsi],al
        mov     [rsi+1],dl
        mov     byte [rsi+2],0
        xor     ebx,ebx
        jmp     draw_text6

caption db 'FindNumbers'
.end:
title db 'Collect all numbers from 10 to 90 in order...',0
looking db 'Looking for number:',0
remaining db 'Remains to find:',0
author db 'Made by Artemonische,2010',0
anew db ' Anew (F2) ',0
victory db 'You have found all numbers! :)',0

; Original LANG_RUS strings in the 6x9 font's CP866 encoding.
; Соберите все числа от 10 до 90 по порядку...
title_ru db 145,174,161,165,224,168,226,165,32,162,225,165,32,231,168,225,171,160,32,174,226,32,49,48,32,164,174,32,57,48,32,175,174,32,175,174,224,239,164,170,227,46,46,46,0
; Ищем число:
looking_ru db 136,233,165,172,32,231,168,225,171,174,58,0
; Осталось найти:
remaining_ru db 142,225,226,160,171,174,225,236,32,173,160,169,226,168,58,0
; Заново (F2)
anew_ru db 135,160,173,174,162,174,32,40,70,50,41,0
; Вы нашли все числа! :)
victory_ru db 130,235,32,173,160,232,171,168,32,162,225,165,32,231,168,225,171,160,33,32,58,41,0
