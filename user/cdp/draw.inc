; All coordinates below are the original window coordinates. The WM
; owns the first 24 rows. Text uses Kolibri's original six-pixel font.
INK = 0x111111
macro label6 x,y,color,str
        lea     rsi,[str]
        mov     ebx,color
        lea     r8,[frame+(y-24)*STRIDE+x*4]
        call    draw_text6
end macro

draw_window:
        call    read_button_style
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xffffff
        canvas_box 8,28-24,204,84,0x0fe6f5
        cmp     dword [help_screen],0
        jne     .help
        mov     rsi,[message]
        test    rsi,rsi
        jz      .tracks
        mov     ebx,0xffff00
        lea     r8,[frame+(67-24)*STRIDE+47*4]
        lea     rax,[define_cdrom]
        cmp     rsi,rax
        jne     .message
        lea     r8,[frame+(67-24)*STRIDE+20*4]
.message:
        call    draw_text6
        jmp     .controls
.help:
        mov     eax,[help_screen]
        dec     eax
        lea     rsi,[pages]
        mov     rsi,[rsi+rax*8]
        lea     r12,[frame+(30-24)*STRIDE+25*4]
        mov     r13d,8
        mov     ebx,INK
.line:
        mov     r8,r12
        call    draw_text6
        add     r12,10*STRIDE
        dec     r13d
        jnz     .line
        jmp     .controls
.tracks:
        mov     r12d,[first_visible]
        mov     r13d,12
        mov     r14d,32-24
        lea     r15,[toc]
.track:
        cmp     r12d,[count]
        jae     .controls
        mov     ecx,[count]
        sub     ecx,r12d
        add     ecx,0xaaaaaa
        mov     ebx,0xffffff
        test    byte [r15+r12*OPTICAL_TRACK_BYTES+OPTICAL_TRACK_CONTROL],OPTICAL_TRACK_DATA
        jz      .audio
        mov     ebx,0x888888
        mov     ecx,0xdddddd
.audio:
        canvas_button r13d,r14d,15,15,ecx
        movzx   eax,byte [r15+r12*OPTICAL_TRACK_BYTES+OPTICAL_TRACK_NUMBER]
        imul    edx,r14d,STRIDE
        lea     r8,[frame+5*STRIDE+3*4]
        add     r8,rdx
        lea     r8,[r8+r13*4]
        call    draw_two
        inc     r12d
        add     r13d,20
        cmp     r13d,212
        jb      .track
        mov     r13d,12
        add     r14d,20
        cmp     r14d,112-24
        jb      .track
.controls:
        mov     r12d,12
.button:
        canvas_button r12d,135-24,20,20,0xdddddd
        add     r12d,25
        cmp     r12d,212
        jb      .button
        label6 19,142,0x0f73f5,but_mode_lab
        mov     edi,51
        call    draw_left_triangle
        canvas_box 44,141-24,2,9,INK
        mov     edi,68
        call    draw_right_triangle
        canvas_box 74,141-24,2,9,INK
        mov     edi,102
        call    draw_left_triangle
        mov     edi,97
        call    draw_left_triangle
        canvas_box 119,142-24,7,7,INK
        cmp     dword [state],PLAYING
        jne     .play
        canvas_box 144,141-24,2,9,INK
        canvas_box 149,141-24,2,9,INK
        jmp     .forward
.play:
        mov     edi,144
        call    draw_right_triangle
.forward:
        mov     edi,167
        call    draw_right_triangle
        mov     edi,172
        call    draw_right_triangle
        canvas_box 192,139-24,11,1,INK
        canvas_box 192,151-24,11,1,INK
        canvas_box 192,140-24,1,11,INK
        canvas_box 202,140-24,1,11,INK
        canvas_box 195,142-24,5,1,INK
        canvas_box 195,145-24,5,1,INK
        canvas_box 195,148-24,5,1,INK
        call    draw_info
        jmp     present_canvas

draw_left_triangle:
        mov     r10,-4
        jmp     draw_triangle
draw_right_triangle:
        mov     r10,4
draw_triangle:
        lea     rsi,[frame+(141-24)*STRIDE]
        lea     rsi,[rsi+rdi*4]
        mov     eax,9
.row:
        mov     rdi,rsi
        mov     ecx,10
        sub     ecx,eax
        cmp     ecx,eax
        cmova   ecx,eax
.pixel:
        add     rdi,r10
        mov     dword [rdi],INK
        loop    .pixel
        add     rsi,STRIDE
        dec     eax
        jnz     .row
        ret

draw_info:
        mov     eax,[mode]
        lea     rsi,[modes]
        mov     rsi,[rsi+rax*8]
        mov     ebx,INK
        lea     r8,[frame+(120-24)*STRIDE+10*4]
        call    draw_text6
        label6 63,120,INK,playing_trk_info
        label6 120,120,INK,playing_time_info
        label6 178,120,INK,slash
        label6 161,120,INK,column
        label6 196,120,INK,column
        xor     eax,eax
        mov     edx,[selected]
        cmp     edx,[count]
        jae     .number
        lea     rsi,[toc]
        movzx   eax,byte [rsi+rdx*OPTICAL_TRACK_BYTES+OPTICAL_TRACK_NUMBER]
.number:
        lea     r8,[frame+(120-24)*STRIDE+96*4]
        call    draw_two
        mov     eax,[position]
        call    seconds
        mov     [display_seconds],eax
        lea     r8,[frame+(120-24)*STRIDE+150*4]
        call    draw_time
        mov     eax,[track_frames]
        call    seconds
        lea     r8,[frame+(120-24)*STRIDE+185*4]
draw_time:
        xor     edx,edx
        mov     ecx,60
        div     ecx
        push    rdx
        call    draw_two
        pop     rax
        add     r8,3*4
draw_two:
        xor     edx,edx
        mov     ecx,10
        div     ecx
        add     al,'0'
        add     dl,'0'
        mov     [digits],al
        mov     [digits+1],dl
        lea     rsi,[digits]
        jmp     draw_text6
seconds:
        xor     edx,edx
        mov     ecx,OPTICAL_FRAMES_PER_SECOND
        div     ecx
        ret

pages dq help1,help2,help3
modes dq mode_normal,mode_repeat_1,mode_repeat_all,mode_shuffle
but_mode_lab db 'M',0
playing_time_info db 'Time ',0
slash db '/',0
column db ':',0
mode_normal db 'Normal ',0
mode_repeat_1 db 'Rep trk',0
mode_repeat_all db 'Rep all',0
mode_shuffle db 'Shuffle',0
playing_trk_info db 'Track ',0
define_cdrom db 'Please, define your CD-ROM',0
no_cda db 'Audio CD not found',0
unsupported db 'Audio unsupported',0
play_failed db 'CD playback failed',0
