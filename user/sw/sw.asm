; Sea war 0.4, based on programs/games/sw/sw.asm (Staper, 2009).
WINDOW_CLIENT_WIDTH=422
WINDOW_CLIENT_HEIGHT=232
DEMO_X=100
DEMO_Y=100
include '../common/rgb-demo.inc'
include '../common/ascl-random.inc'
SIDE=12                          ; sentinel ring around each 10x10 fleet
AREA=SIDE*SIDE
MISS=2
HIT=3
SUNK=4
virtual at RGB_DATA_END
fleet rb AREA*2                   ; ship numbers 1..10 (0 = sea)
shots rb AREA*2                   ; only these cells are visible to the attacker
damage rb 22                     ; hits per ship, 11 bytes per fleet
sunk_count rd 2
seed1 rw 1
seed2 rw 1
next_ship rd 1
auto_first rd 1
ended rd 1
hunt_count rd 1
choices rb 100
candidate_count rd 1
best_rank rd 1
end virtual

main:
        set_native_caption title
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     [seed1],dx
        xor     dx,0xb527
        mov     [seed2],dx
manual:
        call    clear_game
        mov     r15d,1
        call    generate_fleet
redraw:
        call    draw_game
wait_event:
        mov     edi,EVENT_MASK or EVENT_AUX_POINTER
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    al,EVENT_KEY
        jz      .pointer
        mov     eax,SYS_READ_KEY
        syscall
        cmp     dl,1
        je      quit
        jmp     wait_event
.pointer:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS or POLL_RIGHT_PRESS
        jz      wait_event
        mov     ebp,edx
        movzx   edi,ax
        shr     eax,16
        lea     edx,[rax-7]
        cmp     edx,15
        jae     .grids
        test    ebp,POLL_PRESS
        jz      wait_event
        lea     eax,[rdi-120]
        cmp     eax,70
        jb      manual
        sub     edi,230
        cmp     edi,70
        jae     wait_event
        call    clear_game
        mov     r15d,1
        call    generate_fleet
        xor     r15d,r15d
        call    generate_fleet
        mov     dword [next_ship],11
        xor     dword [auto_first],1
        jnz     redraw
        call    cpu_turn
        jmp     redraw
.grids:
        cmp     dword [ended],0
        jne     wait_event
        sub     eax,27
        cmp     eax,200
        jae     wait_event
        xor     edx,edx
        mov     ecx,20
        div     ecx
        mov     r13d,eax                  ; row
        xor     r15d,r15d                 ; left board
        sub     edi,1
        cmp     edi,200
        jb      .column
        sub     edi,220
        cmp     edi,200
        jae     wait_event
        inc     r15d
.column:
        mov     eax,edi
        xor     edx,edx
        div     ecx
        mov     r12d,eax                  ; column
        test    r15d,r15d
        jnz     .fire
        mov     r14d,[next_ship]
        cmp     r14d,10
        ja      wait_event
        mov     ebx,SIDE
        test    ebp,POLL_RIGHT_PRESS
        jz      .place
        mov     ebx,1
.place:
        call    place_ship
        jc      wait_event
        inc     dword [next_ship]
        jmp     redraw
.fire:
        cmp     dword [next_ship],11
        jne     wait_event
        imul    edi,r13d,SIDE
        lea     edi,[rdi+r12+SIDE+1]
        call    fire
        cmp     eax,MISS
        jne     redraw
        call    cpu_turn
        jmp     redraw

clear_game:
        lea     rdi,[fleet]
        mov     ecx,AREA*4+22
        xor     eax,eax
        rep stosb
        ; Mark the perimeter so the search heuristic counts water on the board.
        lea     rdi,[shots]
        mov     ecx,AREA*2
.perimeter:
        lea     eax,[rcx-1]
        xor     edx,edx
        mov     esi,SIDE
        div     esi
        cmp     edx,0
        je      .edge
        cmp     edx,SIDE-1
        je      .edge
        xor     edx,edx
        div     esi
        test    edx,edx
        jz      .edge
        cmp     edx,SIDE-1
        jne     .next
.edge:
        mov     byte [rdi+rcx-1],5
.next:
        loop    .perimeter
        xor     eax,eax
        mov     qword [sunk_count],0
        mov     [hunt_count],eax
        mov     [ended],eax
        mov     dword [next_ship],1
        ret

; R15D = side, R14D = ship, R12D/R13D = column/row, EBX = pitch.
; A placement is all-or-nothing, with a one-square moat even diagonally.
place_ship:
        lea     rax,[lengths]
        movzx   r11d,byte [rax+r14]
        cmp     ebx,1
        mov     eax,r13d
        cmove   eax,r12d
        add     eax,r11d
        cmp     eax,10
        ja      .bad
        imul    eax,r15d,AREA
        imul    ecx,r13d,SIDE
        add     eax,ecx
        lea     eax,[rax+r12+SIDE+1]
        lea     rsi,[fleet]
        add     rsi,rax
        mov     rdi,rsi
        mov     r9d,r11d
.check:
        mov     eax,[rdi-SIDE-1]
        or      eax,[rdi-1]
        or      eax,[rdi+SIDE-1]
        test    eax,0x00ffffff
        jnz     .bad
        add     rdi,rbx
        dec     r9d
        jnz     .check
.write:
        mov     [rsi],r14b
        add     rsi,rbx
        dec     r11d
        jnz     .write
        clc
        ret
.bad:
        stc
        ret

generate_fleet:
.restart:
        imul    eax,r15d,AREA
        lea     rdi,[fleet]
        add     rdi,rax
        xor     eax,eax
        mov     ecx,AREA
        rep stosb
        mov     r14d,1
.ship:
        mov     ebp,300                   ; restart a boxed-in partial fleet
.try:
        mov     ecx,2
        call    ascl_random
        push    rax
        mov     ecx,10
        call    ascl_random
        mov     r12d,eax
        mov     ecx,10
        call    ascl_random
        mov     r13d,eax
        pop     rax
        test    eax,eax
        mov     ebx,1
        jnz     .place
        mov     ebx,SIDE
.place:
        call    place_ship
        jnc     .next
        dec     ebp
        jnz     .try
        jmp     .restart
.next:
        inc     r14d
        cmp     r14d,10
        jbe     .ship
        ret

; R15D = defender, EDI = padded square. Only the result of the shot is public.
fire:
        imul    eax,r15d,AREA
        lea     r8,[shots]
        add     r8,rax
        xor     ecx,ecx
        cmp     byte [r8+rdi],0
        jne     .result
        lea     r9,[fleet]
        add     r9,rax
        movzx   edx,byte [r9+rdi]
        mov     ecx,MISS
        test    edx,edx
        jz      .mark
        imul    eax,r15d,11
        lea     rsi,[damage]
        add     rsi,rax
        inc     byte [rsi+rdx]
        mov     al,[rsi+rdx]
        lea     rsi,[lengths]
        mov     ecx,HIT
        cmp     al,[rsi+rdx]
        jb      .mark
        mov     ecx,SUNK
        xor     eax,eax
.ship:
        cmp     [r9+rax],dl
        jne     .other
        mov     [r8+rax],cl
.other:
        inc     eax
        cmp     eax,AREA
        jb      .ship
        lea     rsi,[sunk_count]
        inc     dword [rsi+r15*4]
        cmp     dword [rsi+r15*4],10
        jne     .mark
        mov     dword [ended],1
.mark:
        mov     [r8+rdi],cl
.result:
        mov     eax,ecx
        ret

cpu_turn:
        xor     r15d,r15d
.again:
        call    choose_square
        test    edi,edi
        js      .done
        call    fire
        cmp     eax,HIT
        jb      .done
        cmp     dword [ended],0
        je      .again
.done:
        ret

; The opponent can consult the visible shot map only. Prioritize extensions
; of a wounded ship, exclude the moat of sunk ships and on every fourth
; hunt favor open water, as in the stock extended AI.
choose_square:
        lea     rsi,[shots]
        inc     dword [hunt_count]
        mov     dword [candidate_count],0
        mov     dword [best_rank],-1
        lea     r12,[offsets]
        mov     r13d,1
.row:
        imul    r14d,r13d,SIDE
        inc     r14d
        mov     ebp,10
.cell:
        cmp     byte [rsi+r14],0
        jne     .advance
        xor     r8d,r8d
        xor     ebx,ebx
.neighbour:
        movsx   rdi,byte [r12+rbx]
        lea     rax,[r14+rdi]
        cmp     byte [rsi+rax],SUNK
        je      .advance
        cmp     byte [rsi+rax],HIT
        jne     .freedom
        cmp     ebx,4
        jae     .advance                  ; diagonal to a wound cannot be a ship
        add     r8d,32
        ; A second wound directly behind the first fixes the axis.
        add     rax,rdi
        cmp     eax,AREA
        jae     .next
        cmp     byte [rsi+rax],HIT
        jne     .next
        add     r8d,64
        jmp     .next
.freedom:
        test    dword [hunt_count],3
        jnz     .next
        cmp     byte [rsi+rax],0
        jne     .next
        inc     r8d
.next:
        inc     ebx
        cmp     ebx,8
        jb      .neighbour
        cmp     r8d,[best_rank]
        jl      .advance
        je      .append
        mov     [best_rank],r8d
        mov     dword [candidate_count],0
.append:
        mov     eax,[candidate_count]
        lea     rdi,[choices]
        mov     [rdi+rax],r14b
        inc     dword [candidate_count]
.advance:
        inc     r14d
        dec     ebp
        jnz     .cell
        inc     r13d
        cmp     r13d,10
        jbe     .row
        mov     ecx,[candidate_count]
        test    ecx,ecx
        jz      .none
        call    ascl_random
        lea     rdi,[choices]
        movzx   edi,byte [rdi+rax]
        ret
.none:
        mov     edi,-1
        ret

macro sea_label x,y,color,string
        lea     rsi,[string]
        lea     r8,[frame+(y*CLIENT_W+x)*4]
        mov     ebx,color
        call    draw_text6
end macro
include 'paint.inc'
offsets db -1,1,-SIDE,SIDE,-SIDE-1,-SIDE+1,SIDE-1,SIDE+1
lengths db 0,4,3,3,2,2,2,1,1,1,1
title db 'Sea war 0.4'
.end:
