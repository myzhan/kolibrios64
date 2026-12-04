; Pipes v1.42 by Mario Birkner. Indices and the shared cross-piece counter
; follow the original map, including scrambling the last game's wet tiles.
WINDOW_CLIENT_WIDTH = 492
WINDOW_CLIENT_HEIGHT = 400
DEMO_X = 100
DEMO_Y = 100
include '../common/rgb-demo.inc'
BACK = 0x74744a
GOLD = 0xe7c750
PINK = 0xe0b0a0
BUTTON = 0x5b6200
READY = 0
COUNTDOWN = 1
FLOW = 2
WON = 3
LOST = 4
virtual at RGB_DATA_END
tiles rd 20*1024
board rb 140
state rd 1
difficulty rd 1
score rd 1
level rd 1
seconds rd 1
speed rd 1
half rd 1
position rd 1
direction rd 1
now rq 1
deadline rq 1
digits rb 8
end virtual

main:
        set_native_caption caption
        lea     rsi, [start_map]
        lea     rdi, [board]
        mov     ecx, 140
        rep     movsb
        mov     dword [level], 1
        mov     dword [half], 1
        call    make_tiles
.draw:
        call    paint
.wait:
        mov     rsi, EVENT_FOREVER
        cmp     dword [state], READY
        je      .event
        cmp     dword [state], LOST
        je      .event
        mov     eax, SYS_WAIT_EVENT
        mov     edi, EVENT_MASK
        xor     esi, esi
        syscall
        mov     [now], rdx
        mov     rsi, [deadline]
        sub     rsi, rdx
        jle     .timer
.event:
        mov     edi, EVENT_MASK
        mov     eax, SYS_WAIT_EVENT
        syscall
        mov     [now], rdx
        test    eax, EVENT_KEY
        jnz     .key
        test    eax, EVENT_POINTER
        jz      .timer
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ebx, ax
        shr     eax, 16
        sub     eax, 4
        cmp     eax, 16
        jb      .buttons
        cmp     dword [state], COUNTDOWN
        jb      .wait
        cmp     dword [state], FLOW
        ja      .wait
        sub     eax, 22                   ; first tile at y=26
        cmp     eax, 330
        jae     .wait
        xor     edx, edx
        mov     ecx, 33
        div     ecx
        cmp     edx, 32
        je      .wait
        imul    esi, eax, 14
        lea     eax, [rbx-15]
        cmp     eax, 462
        jae     .wait
        xor     edx, edx
        div     ecx
        cmp     edx, 32
        je      .wait
        add     esi, eax
        lea     rdi, [board]
        mov     al, [rdi+rsi]
        cmp     al, 2
        jae     .bend
        xor     al, 1
        jmp     .turn
.bend:
        cmp     al, 6
        jae     .wait
        inc     eax
        cmp     al, 6
        jne     .turn
        mov     al, 2
.turn:
        mov     [rdi+rsi], al
        jmp     .draw
.buttons:
        lea     eax, [rbx-100]
        cmp     eax, 232
        jae     .wait
        xor     edx, edx
        mov     ecx, 80
        div     ecx
        cmp     edx, 72
        jae     .wait
        add     eax, eax
        mov     edx, 5
        sub     edx, eax
        mov     [difficulty], edx
        mov     dword [score], 0
        mov     dword [level], 1
        mov     dword [speed], 40
        jmp     .setup
.key:
        mov     eax, SYS_READ_KEY
        syscall
        cmp     dl, 1
        je      quit
        jmp     .wait
.timer:
        cmp     dword [state], WON
        je      .next
        cmp     dword [state], COUNTDOWN
        jne     .flow
        dec     dword [seconds]
        jz      .start_flow
        add     qword [deadline], 100
        jmp     .draw
.start_flow:
        mov     dword [position], 15
        mov     dword [direction], 1       ; down
        mov     dword [state], FLOW
.flow:
        call    advance
        jmp     .draw
.next:
        inc     dword [level]
        cmp     dword [speed], 6
        jbe     .setup
        sub     dword [speed], 2
.setup:
        call    scramble
        imul    eax, [difficulty], 10
        mov     [seconds], eax
        mov     dword [state], COUNTDOWN
        mov     rax, [now]
        add     rax, 100
        mov     [deadline], rax
        jmp     .draw

scramble:
        lea     rdi, [board]
        mov     byte [rdi+15], 7
        mov     ebx, 16
.cell:
        movzx   eax, byte [rdi+rbx]
        cmp     eax, 9
        je      .next
        inc     eax
        xor     edx, edx
        mov     ecx, 7
        div     ecx
        cmp     edx, 6
        jne     .set
        dec     dword [half]
        mov     edx, [half]
        jnz     .set
        mov     dword [half], 7
.set:
        mov     [rdi+rbx], dl
.next:
        inc     ebx
        cmp     ebx, 124
        jb      .cell
        mov     byte [rdi+124], 8
        ret

; Four travel directions are up, down, left, right. The stock end cap
; accepts flow from above only. Crossing an already wet junction pays 10.
advance:
        mov     ecx, [position]
        cmp     ecx, 140
        jae     .lost
        lea     rdi, [board]
        movzx   eax, byte [rdi+rcx]
        mov     edx, [direction]
        cmp     al, 16
        jne     .route
        add     dword [score], 10
        jmp     .wet
.route:
        cmp     al, 8
        ja      .lost
        lea     r8, [routes]
        lea     eax, [rdx+rax*4]
        movsx   edx, byte [r8+rax]
        test    edx, edx
        js      .lost
.wet:
        mov     [direction], edx
        add     byte [rdi+rcx], 10
        mov     eax, 6
        sub     eax, [difficulty]
        add     [score], eax
        mov     rax, [now]
        cmp     byte [rdi+rcx], 18
        je      .won
        lea     r8, [steps]
        movsx   edx, byte [r8+rdx]
        add     ecx, edx
        mov     [position], ecx
        mov     edx, [speed]
        lea     rax, [rax+rdx*2]
        mov     [deadline], rax
        ret
.won:
        mov     dword [state], WON
        add     rax, 500
        mov     [deadline], rax
        ret
.lost:
        mov     dword [state], LOST
        ret

make_tiles:
        lea     rsi, [raw_tiles]
        lea     rdi, [tiles]
        mov     ecx, 10*1024
.pixel:
        movzx   eax, word [rsi]
        movzx   edx, byte [rsi+2]
        shl     edx, 16
        or      eax, edx
        mov     [rdi], eax
        cmp     eax, 0xb0b4b0
        je      .blue
        cmp     eax, 0xa0a4a0
        je      .blue
        cmp     eax, 0x909490
        je      .blue
        cmp     eax, 0x808480
        je      .blue
        cmp     eax, 0x707470
        jne     .wet
.blue:
        add     eax, 0x40
.wet:
        mov     [rdi+10*4096], eax
        add     rsi, 3
        add     rdi, 4
        loop    .pixel
        ret

include 'draw.inc'
routes db 0,1,-1,-1, -1,-1,2,3   ; straight
       db -1,3,0,-1, 3,-1,1,-1   ; elbows 2,3
       db 2,-1,-1,1, -1,2,-1,0   ; elbows 4,5
       db 0,1,2,3, 1,1,1,1        ; cross and source
       db -1,1,-1,-1              ; sink
steps db -14,14,-1,1
caption db 'Pipes'
.end:
start_map:
     db 9,9,9,9,9,9,9,9,9,9,9,9,9,9
     db 9,7,1,3,2,0,1,1,0,3,4,4,3,9
     db 9,5,0,2,2,1,3,0,3,1,1,6,4,9
     db 9,4,0,4,6,0,3,3,2,6,0,1,2,9
     db 9,3,0,1,2,4,6,4,5,1,2,4,1,9
     db 9,5,3,2,6,3,2,1,2,1,2,6,0,9
     db 9,4,0,2,3,0,4,1,2,3,2,3,4,9
     db 9,2,0,4,5,6,3,1,3,0,4,1,0,9
     db 9,1,0,3,5,4,2,2,4,1,6,0,8,9
     db 9,9,9,9,9,9,9,9,9,9,9,9,9,9
raw_tiles file 'pipes.raw'
