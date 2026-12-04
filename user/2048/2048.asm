; Native x86-64 port of programs/games/2048, including its 72-byte save.
WINDOW_CLIENT_WIDTH = 400
WINDOW_CLIENT_HEIGHT = 376
DEMO_X = 312
DEMO_Y = 184
include '../common/rgb-demo.inc'
include '../common/kolibri-random.inc'
include '../common/fileio.inc'
SYS_MUTATE = 11
BOARD_X = 42
BOARD_Y = 30
BOARD_SIDE = 316
CELL = 66
STEP = 76
virtual at RGB_DATA_END
score rd 1
best rd 1
tiles rd 16
previous rd 16
destinations rb 16
empty_slots rb 16
merged rb 16
seed rd 1
slide rd 1
spawn_size rd 1
new_index rd 1
first_spawn rd 1
over rb 1
save_failed rb 1
digits rb 16
end virtual

main:
        set_native_caption caption
        mov     dword [new_index], -1
        mov     dword [first_spawn], -1
        lea     rdi, [save_path]
        lea     rsi, [score]
        mov     edx, 72
        call    load_bounded
        cmp     rax, 72
        jne     .invalid_save
        xor     ebx, ebx
        xor     edx, edx
.validate:
        lea     rsi, [tiles]
        mov     eax, [rsi+rbx*4]
        test    eax, eax
        jz      .next
        cmp     eax, 2
        jb      .invalid_save
        lea     ecx, [rax-1]
        test    eax, ecx
        jnz     .invalid_save
        inc     edx
.next:
        inc     ebx
        cmp     ebx, 16
        jb      .validate
        test    edx, edx
        jz      .new
        mov     eax, [score]
        cmp     eax, [best]
        jbe     .check
        mov     [best], eax
.check:
        call    game_over
        jmp     .draw
.invalid_save:
        mov     dword [best], 0
.new:
        lea     rdi, [tiles]
        mov     ecx, 16
        xor     eax, eax
        rep stosd
        mov     [score], eax
        mov     [over], al
        mov     [slide], eax
        call    spawn
        mov     [first_spawn], eax
        jmp     .add
.draw:
        call    paint
.wait:
        mov     eax, SYS_WAIT_EVENT
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        syscall
        test    al, EVENT_KEY
        jz      .mouse
        mov     eax, SYS_READ_KEY
        syscall
        cmp     dl, 1
        je      quit
        cmp     dl, 0xcb
        je      .left
        cmp     dl, 0xcd
        je      .right
        cmp     dl, 0xc8
        je      .up
        cmp     dl, 0xd0
        jne     .wait
        lea     rsi, [lines_down]
        jmp     .move
.up:
        lea     rsi, [lines_up]
        jmp     .move
.right:
        lea     rsi, [lines_right]
        jmp     .move
.left:
        lea     rsi, [lines_left]
.move:
        cmp     byte [over], 0
        jne     .wait
        call    move_board
        test    eax, eax
        jz      .wait
        mov     dword [slide], 25
.animate:
        call    paint
        call    animation_delay
        add     dword [slide], 25
        cmp     dword [slide], 3*STEP
        jb      .animate
        mov     dword [slide], 0
.add:
        call    spawn
        mov     [new_index], eax
        mov     dword [spawn_size], 30
.grow:
        call    paint
        call    animation_delay
        add     dword [spawn_size], 30
        cmp     dword [spawn_size], CELL
        jb      .grow
        mov     dword [new_index], -1
        mov     dword [first_spawn], -1
        call    game_over
        call    save_board
        jmp     .draw
.mouse:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ebx, ax
        shr     eax, 16
        sub     ebx, BOARD_X
        cmp     ebx, 98
        jae     .wait
        sub     eax, 4
        cmp     eax, 21
        jb      .new
        jmp     .wait

animation_delay:
        xor     edi, edi
        mov     esi, 2
        mov     eax, SYS_WAIT_EVENT
        syscall
        ret

spawn:
        xor     ebx, ebx
        xor     ecx, ecx
        lea     rdi, [tiles]
        lea     rsi, [empty_slots]
.find:
        cmp     dword [rdi+rbx*4], 0
        jne     .next
        mov     [rsi+rcx], bl
        inc     ecx
.next:
        inc     ebx
        cmp     ebx, 16
        jb      .find
        test    ecx, ecx
        jz      .full
        call    random_below
        movzx   ebx, byte [rsi+rax]
        mov     ecx, 10
        call    random_below
        cmp     eax, 9
        sete    dl
        movzx   edx, dl
        lea     edx, [2+rdx*2]
        mov     [rdi+rbx*4], edx
        mov     eax, ebx
        ret
.full:
        mov     eax, -1
        ret

; Each line is listed from its target edge. A destination can merge once.
; Record the destination of every original tile for the slide animation.
move_board:
        push    rsi
        lea     rsi, [tiles]
        lea     rdi, [previous]
        mov     ecx, 16
        rep movsd
        lea     rdi, [tiles]
        mov     ecx, 16
        xor     eax, eax
        rep stosd
        lea     rdi, [merged]
        mov     ecx, 4
        rep stosd
        pop     rsi
        lea     r8, [previous]
        lea     r9, [tiles]
        lea     r10, [merged]
        lea     r11, [destinations]
        mov     r12d, 4
.line:
        xor     ebx, ebx                ; number of occupied outputs
        xor     edi, edi
.cell:
        movzx   edx, byte [rsi+rdi]
        mov     eax, [r8+rdx*4]
        test    eax, eax
        jz      .next
        test    ebx, ebx
        jz      .append
        movzx   ecx, byte [rsi+rbx-1]
        cmp     [r9+rcx*4], eax
        jne     .append
        cmp     byte [r10+rcx], 0
        jne     .append
        test    eax, eax                ; largest representable tile stays intact
        js      .append
        add     eax, eax
        add     [score], eax
        mov     byte [r10+rcx], 1
        jmp     .place
.append:
        movzx   ecx, byte [rsi+rbx]
        inc     ebx
.place:
        mov     [r9+rcx*4], eax
        mov     [r11+rdx], cl
.next:
        inc     edi
        cmp     edi, 4
        jb      .cell
        add     rsi, 4
        dec     r12d
        jnz     .line
        mov     eax, [best]
        cmp     eax, [score]
        cmovb   eax, [score]
        mov     [best], eax
        mov     rsi, r8
        mov     rdi, r9
        mov     ecx, 16
        repe cmpsd
        setne   al
        movzx   eax, al
        ret

game_over:
        mov     byte [over], 0
        lea     rsi, [tiles]
        xor     ecx, ecx
.cell:
        mov     eax, [rsi+rcx*4]
        test    eax, eax
        jz      .done
        js      .next
        mov     edx, ecx
        and     edx, 3
        cmp     edx, 3
        je      .vertical
        cmp     eax, [rsi+rcx*4+4]
        je      .done
.vertical:
        cmp     ecx, 12
        jae     .next
        cmp     eax, [rsi+rcx*4+16]
        je      .done
.next:
        inc     ecx
        cmp     ecx, 16
        jb      .cell
        mov     byte [over], 1
.done:
        ret

save_board:
        call    .write
        cmp     rax, -3
        jne     .status
        lea     rsi, [sys_path]
        call    .mkdir
        lea     rsi, [games_path]
        call    .mkdir
        call    .write
.status:
        test    rax, rax
        setnz   [save_failed]
        ret
.mkdir:
        mov     edi, 1
        mov     eax, SYS_MUTATE
        syscall
        ret
.write:
        xor     edi, edi
        lea     rsi, [save_path]
        lea     rdx, [score]
        mov     r10d, 72
        mov     eax, SYS_MUTATE
        syscall
        ret

include 'draw.inc'
include '../common/text6.inc'
font6 file '../charsets/fonts/cp866-6x9.raw'
caption db '2048'
.end:
sys_path db '/SYS',0
games_path db '/SYS/GAMES',0
save_path db '/SYS/GAMES/2048.DAT',0
lines_left db 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15
lines_right db 3,2,1,0,7,6,5,4,11,10,9,8,15,14,13,12
lines_up db 0,4,8,12,1,5,9,13,2,6,10,14,3,7,11,15
lines_down db 12,8,4,0,13,9,5,1,14,10,6,2,15,11,7,3
