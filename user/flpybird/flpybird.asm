; SPDX-License-Identifier: GPL-2.0-only
; Native port of Floppy Bird by zorggish and Burer. Palette and sprite bytes
; come from programs/games/flpybird/images.h in the original distribution.
WINDOW_CLIENT_WIDTH = 390
WINDOW_CLIENT_HEIGHT = 371
DEMO_X = 312
DEMO_Y = 196
include '../common/rgb-demo.inc'

MENU = 0
PLAY = 1
OVER = 2
SKY = 0x00ffff
BIRD_X = 100
virtual at RGB_DATA_END
state rd 1
period rd 1
rng rd 1
next_tick rq 1
bird_y rd 1
velocity rd 1
pipes_x rd 3
gaps rd 3
score_text rb 11
label_x rd 1
label_y rd 1
scale rd 1
ink rd 1
border rd 1
end virtual

main:
        set_native_caption caption
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        or      edx,1
        mov     [rng],edx
menu:
        mov     dword [state],MENU
        call    draw_menu
wait_event:
        mov     rsi,EVENT_FOREVER
        cmp     dword [state],PLAY
        jne     .wait
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     rsi,[next_tick]
        sub     rsi,rdx
        jle     frame_game
.wait:
        mov     edi,EVENT_KEY
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    al,EVENT_KEY
        jz      wait_event
        mov     eax,SYS_READ_KEY
        syscall
        test    dl,0x80
        jnz     wait_event
        cmp     dword [state],MENU
        jne     .playing
        sub     al,'1'
        cmp     al,1
        ja      wait_event
        movzx   eax,al
        inc     eax
        mov     [period],eax
        jmp     start_game
.playing:
        cmp     dword [state],PLAY
        jne     .over
        cmp     dl,0x39
        jne     wait_event
        mov     dword [velocity],-50
        jmp     wait_event
.over:
        cmp     dl,0x39
        je      start_game
        cmp     dl,1
        je      menu
        jmp     wait_event

start_game:
        mov     dword [state],PLAY
        mov     dword [velocity],0
        mov     dword [bird_y],200
        lea     rdi,[score_text]
        lea     rsi,[zero_score]
        mov     ecx,11
        rep movsb
        mov     ebx,2
.init:
        call    reset_pipe
        imul    eax,ebx,150
        add     eax,400
        lea     rdi,[pipes_x]
        mov     [rdi+rbx*4],eax
        dec     ebx
        jns     .init
draw_and_wait:
        call    draw_play
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     eax,[period]
        add     rax,rdx
        mov     [next_tick],rax
        jmp     wait_event

frame_game:
        mov     eax,[velocity]
        cmp     eax,30
        jg      .move
        add     eax,2
        mov     [velocity],eax
.move:
        cdq
        mov     ecx,10
        idiv    ecx
        add     [bird_y],eax
        lea     r12,[pipes_x]
        lea     r13,[gaps]
        mov     ebx,2
.pipe:
        mov     eax,[r12+rbx*4]
        cmp     eax,48              ; right edge at x=98 or 99
        jb      .collision
        cmp     eax,50
        jae     .collision
        lea     rdi,[score_text+9]
        mov     ecx,4
.add:
        inc     byte [rdi]
        cmp     byte [rdi],'9'
        jbe     .collision
        mov     byte [rdi],'0'
        dec     rdi
        loop    .add
.collision:
        cmp     eax,50
        jl      .advance
        cmp     eax,119
        jg      .advance
        mov     ecx,[r13+rbx*4]
        cmp     [bird_y],ecx
        jle     game_over
        add     ecx,80
        cmp     [bird_y],ecx
        jge     game_over
.advance:
        sub     dword [r12+rbx*4],2
        cmp     dword [r12+rbx*4],-52
        jge     .next
        call    reset_pipe
.next:
        dec     ebx
        jns     .pipe
        cmp     dword [bird_y],351
        ja      game_over
        jmp     draw_and_wait

reset_pipe:
        mov     eax,[rng]
        mov     edx,eax
        shl     edx,13
        xor     eax,edx
        mov     edx,eax
        sar     edx,17              ; signed int in the original generator
        xor     eax,edx
        mov     edx,eax
        shl     edx,5
        xor     eax,edx
        mov     [rng],eax
        movzx   eax,al
        cmp     eax,188
        jb      .gap
        sub     eax,68
.gap:
        add     eax,41
        lea     rdi,[gaps]
        mov     [rdi+rbx*4],eax
        lea     rdi,[pipes_x]
        mov     dword [rdi+rbx*4],401
        ret

macro label_at text,x,y,size
        lea     rsi,[text]
        mov     edi,x
        mov     edx,y
        mov     ecx,size
        call    outlined
end macro

draw_menu:
        canvas_box 0,0,CLIENT_W,CLIENT_H,SKY
        ; The original menu rotates a pipe cap and extends its body rightwards.
        xor     r12d,r12d
.row:
        imul    eax,r12d,STRIDE
        lea     rdi,[frame+156*STRIDE+32*4]
        add     rdi,rax
        mov     esi,17*50
        add     esi,r12d
        lea     r8,[tube_head]
        lea     r9,[palette]
        mov     ecx,18
.cap:
        movzx   eax,byte [r8+rsi]
        mov     eax,[r9+rax*4]
        mov     [rdi+82*STRIDE],eax
        stosd
        sub     esi,50
        loop    .cap
        lea     r8,[tube_body]
        movzx   eax,byte [r8+r12]
        mov     eax,[r9+rax*4]
        mov     rdx,rdi
        mov     ecx,CLIENT_W-50
        rep stosd
        lea     rdi,[rdx+82*STRIDE]
        mov     ecx,CLIENT_W-50
        rep stosd
        inc     r12d
        cmp     r12d,50
        jb      .row
        label_at first_word,88,34,5
        label_at second_word,188,87,5
        label_at fast_label,139,171,3
        label_at slow_label,139,253,3
        label_at hint_label,100,322,2
        jmp     present_canvas

game_over:
        mov     dword [state],OVER
        canvas_box 0,0,CLIENT_W,CLIENT_H,SKY
        label_at over_label,116,100,3
        label_at score_text,136,157,2
        label_at restart_label,46,207,2
        label_at return_label,76,241,2
        call    present_canvas
        jmp     wait_event

draw_play:
        canvas_box 0,0,CLIENT_W,CLIENT_H,SKY
        xor     r12d,r12d
.tube:
        lea     rax,[pipes_x]
        mov     r13d,[rax+r12*4]
        cmp     r13d,CLIENT_W
        jge     .next
        cmp     r13d,-50
        jle     .next
        lea     rax,[gaps]
        mov     r14d,[rax+r12*4]
        mov     edi,r13d
        xor     edx,edx
        lea     r8d,[r14-18]
        mov     ecx,50
        xor     r10d,r10d
        lea     rsi,[tube_body]
        call    sprite
        mov     edi,r13d
        lea     edx,[r14-18]
        call    draw_head
        mov     edi,r13d
        lea     edx,[r14+100]
        call    draw_head
        mov     edi,r13d
        lea     edx,[r14+118]
        mov     r8d,CLIENT_H
        sub     r8d,edx
        mov     ecx,50
        xor     r10d,r10d
        lea     rsi,[tube_body]
        call    sprite
.next:
        inc     r12d
        cmp     r12d,3
        jb      .tube
        mov     edi,BIRD_X
        mov     edx,[bird_y]
        mov     ecx,19
        mov     r8d,20
        mov     r10d,19
        lea     rsi,[bird]
        call    sprite
        label_at score_text,10,10,2
        jmp     present_canvas
draw_head:
        mov     ecx,50
        mov     r8d,18
        mov     r10d,50
        lea     rsi,[tube_head]
; EDI/EDX = position, ECX/R8D = width/height, RSI = indexed source,
; R10D = source row pitch (zero repeats the same tube-body row).
sprite:
        test    r8d,r8d
        jle     .done
        mov     r9d,CLIENT_W
        sub     r9d,edi
        cmp     ecx,r9d
        cmovg   ecx,r9d
        test    edi,edi
        jns     .visible
        add     ecx,edi
        neg     edi
        add     rsi,rdi
        xor     edi,edi
.visible:
        test    ecx,ecx
        jle     .done
        imul    edx,STRIDE
        lea     r9,[frame]
        add     r9,rdx
        lea     r9,[r9+rdi*4]
        lea     rbp,[palette]
.row:
        xor     edx,edx
.pixel:
        movzx   eax,byte [rsi+rdx]
        mov     eax,[rbp+rax*4]
        mov     [r9+rdx*4],eax
        inc     edx
        cmp     edx,ecx
        jb      .pixel
        add     rsi,r10
        add     r9,STRIDE
        dec     r8d
        jnz     .row
.done:
        ret

; Rasterize the original 6x9 glyphs, scaled 2/3/5 times. A two-pixel
; outline is drawn for the entire label before drawing the white face.
outlined:
        mov     [label_x],edi
        mov     [label_y],edx
        mov     [scale],ecx
        mov     r15,rsi
        mov     dword [border],2
        mov     dword [ink],0
.pass:
        mov     r12,r15
        mov     r13d,[label_x]
.glyph:
        movzx   eax,byte [r12]
        test    eax,eax
        jz      .end_pass
        imul    eax,9
        lea     rbp,[font6]
        add     rbp,rax
        xor     ebx,ebx
.row:
        xor     r14d,r14d
.bit:
        movzx   eax,byte [rbp+rbx]
        bt      eax,r14d
        jnc     .next
        mov     edi,r14d
        imul    edi,[scale]
        add     edi,r13d
        sub     edi,[border]
        mov     esi,ebx
        imul    esi,[scale]
        add     esi,[label_y]
        sub     esi,[border]
        mov     edx,[border]
        add     edx,edx
        add     edx,[scale]
        mov     r8d,edx
        mov     ecx,[ink]
        call    fill_box
.next:
        inc     r14d
        cmp     r14d,6
        jb      .bit
        inc     ebx
        cmp     ebx,9
        jb      .row
        imul    eax,[scale],6
        add     r13d,eax
        inc     r12
        jmp     .glyph
.end_pass:
        cmp     dword [border],0
        je      .done
        mov     dword [border],0
        mov     dword [ink],0xffffff
        jmp     .pass
.done:
        ret

caption db 'FLOPPY BIRD'
.end:
first_word db 'FLOPPY',0
second_word db 'BIRD',0
fast_label db '1 - FAST',0
slow_label db '2 - SLOW',0
hint_label db 'SPACEBAR TO JUMP',0
over_label db 'GAME OVER',0
return_label db 'PRESS ESCAPE TO MENU',0
restart_label db 'PRESS SPACEBAR TO RESTART',0
zero_score db 'SCORE: 000',0
palette file 'sprites.bin':0,61*4
bird file 'sprites.bin':61*4,19*20
tube_head file 'sprites.bin':61*4+19*20,50*18
tube_body file 'sprites.bin':61*4+19*20+50*18,50
font6 file '../../kernel/desktop/assets/classic-font.raw'
