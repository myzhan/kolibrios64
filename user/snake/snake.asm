; Original Snake 0.7 game. Stage data and bitmap lettering are imported from
; programs/games/snake. All input, drawing and file access use the native ABI.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
WINDOW_CLIENT_WIDTH=900
WINDOW_CLIENT_HEIGHT=530
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
GRID_W=28
GRID_H=14
CELLS=GRID_W*GRID_H
MENU=0
PLAY=1
PAUSE_SCREEN=2
SPLASH=3
GAME_OVER=4
RECORD_SCREEN=5
INI_MAX=16384
virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
board rb CELLS
body rw CELLS
stage rq 1
length rd 1
food rd 1
stage_no rd 1
score rd 1
best rd 2
champions rb 16*2
champion rb 16
champ_len rd 1
lives rd 1
direction rd 1
queued rd 1
period rd 1
base_period rd 1
speed_count rd 1
speed_interval rd 1
running db 1
mode db 1
screen db 1
smart_reverse db 1
lives_style db 1
level_titles db 1
separator db 1
keys rb 7
pressed_scans rb 128
font_width rd 1
deadline rq 1
now rq 1
cell rd 1
grid_x rd 1
grid_y rd 1
win_w rd 1
win_h rd 1
edge rd 1
decorations rd 1
palette rd COLOR_COUNT
theme rb 64
ini_len rd 1
ini rb INI_MAX
name_buf rb 80
value_buf rb 32
drawing_text rb 112
end virtual
start:
        cld
        call    load_preferences
        call    place_window
menu_screen:
        mov     byte [screen], MENU
        mov     byte [running], 0
        mov     dword [score], 0
        mov     dword [lives], 3
        set_native_caption caption
repaint:
        call    draw_game
tick:
        xor     edi, edi
        xor     esi, esi
        mov     eax, SYS_WAIT_EVENT
        syscall
        mov     [now], rdx
        cmp     byte [screen], SPLASH
        je      .timed
        cmp     byte [screen], PLAY
        jne     .idle
        cmp     byte [running], 0
        je      .idle
.timed:
        mov     rsi, [deadline]
        sub     rsi, rdx
        jg      .wait
        cmp     byte [screen], SPLASH
        je      begin_stage
        call    advance_snake
        jmp     repaint
.idle:
        mov     rsi, EVENT_FOREVER
.wait:
        mov     edi, EVENT_MASK
        mov     eax, SYS_WAIT_EVENT
        syscall
        mov     [now], rdx
        test    eax, EVENT_KEY
        jnz     key_event
        test    eax, EVENT_POINTER
        jz      tick
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      tick
        cmp     byte [screen], MENU
        jne     tick
        movzx   ebx, ax
        shr     eax,16
        sub     ebx, [grid_x]
        sub     eax, [grid_y]
        js      tick
        xor     edx, edx
        div     dword [cell]
        mov     ecx, eax
        mov     eax, ebx
        xor     edx, edx
        div     dword [cell]
        sub     eax,16
        cmp     eax,8
        ja      tick
        cmp     ecx, 10
        je      change_mode
        cmp     ecx, 8
        je      .play
        cmp     ecx, 12
        jne     tick
        cmp     eax, 4
        jb      bigger
        ja      smaller
        jmp     tick
.play:
        cmp     eax, 4
        jb      new_game
        ja      exit_game
        jmp     tick

key_event:
        mov     eax, SYS_READ_KEY
        syscall
        test    dl, 0x80
        jz      .make
        and     edx, 127
        lea     rsi,[pressed_scans]
        mov     byte [rsi+rdx],0
        jmp     tick
.make:
        cmp     byte [screen], RECORD_SCREEN
        je      record_key
        cmp     dl, 1
        jne     .size
        cmp     byte [screen], MENU
        je      exit_game
        jmp     menu_screen
.size:
        mov     ecx, eax
        cmp     cl, 'A'
        jb      .mapped
        cmp     cl, 'Z'
        ja      .mapped
        or      cl, 32
.mapped:
        cmp     cl, [keys+5]
        je      bigger
        cmp     cl, [keys+6]
        je      smaller
        cmp     byte [screen], MENU
        jne     .pause
        cmp     dl, 0x1c
        je      new_game
        cmp     dl, 0x39
        je      change_mode
        jmp     tick
.pause:
        cmp     byte [screen], PAUSE_SCREEN
        jne     .splash
        cmp     dl, 0x39
        jne     tick
        mov     byte [screen], PLAY
        call    next_deadline
        jmp     repaint
.splash:
        cmp     byte [screen], SPLASH
        jne     .over
        cmp     dl, 0x39
        je      begin_stage
        cmp     dl, 0x1c
        je      begin_stage
        jmp     tick
.over:
        cmp     byte [screen], GAME_OVER
        jne     .play
        cmp     dl, 0x1c
        je      menu_screen
        jmp     tick
.play:
        cmp     dl, 0x39
        jne     .direction
        mov     byte [screen], PAUSE_SCREEN
        jmp     repaint
.direction:
        cmp     dl, 0x0f
        jne     .custom
        cmp     byte [keys+4], 9
        je      .reverse
.custom:
        cmp     cl, [keys+4]
        jne     .arrows
.reverse:
        mov     eax, [direction]
        xor     eax, 3
        mov     [queued], eax
        jmp     tick
.arrows:
        lea     rsi, [arrow_scans]
        lea     rdi, [keys]
        xor     ebx, ebx
.scan:
        cmp     dl, [rsi+rbx]
        je      .chosen
        cmp     cl, [rdi+rbx]
        je      .chosen
        inc     ebx
        cmp     ebx, 4
        jb      .scan
        jmp     tick
.chosen:
        mov     eax, [direction]
        xor     eax, 3
        cmp     eax, ebx
        jne     .queue
        cmp     byte [smart_reverse], 1
        je      tick
.queue:
        mov     [queued], ebx
        movzx   edx,dl
        lea     rsi,[pressed_scans]
        mov     al,1
        xchg    al,[rsi+rdx]
        test    al,al
        jnz     .immediate
        cmp     byte [running], 0
        jne     tick
        mov     byte [running], 1
.immediate:
        mov     rax, [now]
        mov     [deadline], rax
        jmp     tick
bigger:
        cmp     dword [cell], 28
        jae     tick
        inc     dword [cell]
        jmp     resize
smaller:
        cmp     dword [cell], 11
        jbe     tick
        dec     dword [cell]
resize:
        call    place_window
        call    save_size
        jmp     repaint
change_mode:
        xor     byte [mode], 1
        jmp     repaint
new_game:
        movzx   eax, byte [mode]
        mov     [stage_no], eax
        mov     dword [lives], 3
        mov     dword [score], 0
        mov     eax, [base_period]
        mov     [period], eax
        mov     eax, [speed_interval]
        mov     [speed_count], eax
begin_stage:
        lea     rdi,[pressed_scans]
        xor     eax,eax
        mov     ecx,16
        rep stosq
        mov     eax, [stage_no]
        imul    eax, STAGE_BYTES
        lea     rsi, [stage_data]
        add     rsi, rax
        mov     [stage], rsi
        lea     rdi, [board]
        mov     ecx, CELLS
        xor     ebx, ebx
.rocks:
        mov     edx, ebx
        mov     eax, ebx
        and     edx, 7
        xor     edx, 7
        shr     eax, 3
        movzx   eax, byte [rsi+rax]
        bt      eax, edx
        setc    al
        stosb
        inc     ebx
        mov     eax, ebx
        and     eax, 31
        cmp     eax, GRID_W
        jne     .next
        add     ebx, 4
.next:
        loop    .rocks
        add     rsi, 56
        lea     rdi, [body]
        mov     ecx, 3
.spawn:
        movzx   eax, byte [rsi+1]
        imul    eax, GRID_W
        movzx   edx, byte [rsi]
        add     eax, edx
        stosw
        lea     rdx, [board]
        mov     byte [rdx+rax], 2
        add     rsi, 2
        loop    .spawn
        movzx   eax, byte [rsi]
        mov     [direction], eax
        mov     [queued], eax
        mov     dword [length], 3
        mov     byte [running], 0
        mov     byte [screen], PLAY
        call    update_caption
        call    spawn_food
        jmp     repaint

; Return the new index after one wrapping orthogonal step. EAX index, EDX heading.
neighbour:
        mov     ecx, edx
        xor     edx, edx
        mov     esi, GRID_W
        div     esi
        cmp     ecx, 0
        jne     .down
        dec     edx
        jns     .index
        mov     edx, GRID_W-1
        jmp     .index
.down:
        cmp     ecx, 1
        jne     .up
        inc     eax
        cmp     eax, GRID_H
        jb      .index
        xor     eax, eax
        jmp     .index
.up:
        cmp     ecx, 2
        jne     .right
        dec     eax
        jns     .index
        mov     eax, GRID_H-1
        jmp     .index
.right:
        inc     edx
        cmp     edx, GRID_W
        jb      .index
        xor     edx, edx
.index:
        imul    eax, GRID_W
        add     eax, edx
        ret

advance_snake:
        mov     ebx, [direction]
        xor     ebx, 3
        cmp     ebx, [queued]
        jne     .head
        ; Head and tail exchange roles. Determine the new outward heading
        ; from the old tail and its neighbour, including board-edge wraps.
        lea     r12, [body]
        mov     r13d, [length]
        dec     r13d
        lea     r13, [r12+r13*2]
.reverse:
        cmp     r12,r13
        jae     .outward
        mov     ax,[r12]
        xchg    ax,[r13]
        mov     [r12],ax
        add     r12,2
        sub     r13,2
        jmp     .reverse
.outward:
        lea     r12,[body]
        mov     r13d,[length]
        lea     r12,[r12+r13*2-4]
        xor     ebx,ebx
.heading:
        movzx   eax,word [r12]
        mov     edx,ebx
        call    neighbour
        cmp     ax,[r12+2]
        je      .reversed
        inc     ebx
        cmp     ebx,4
        jb      .heading
.reversed:
        mov     [queued],ebx
.head:
        mov     edx,[queued]
        mov     [direction],edx
        mov     ecx,[length]
        lea     r12,[body]
        movzx   eax,word [r12+rcx*2-2]
        call    neighbour
        mov     r13d,eax
        lea     r14,[board]
        cmp     eax,[food]
        je      .grow
        movzx   ebx,word [r12]
        mov     byte [r14+rbx],0
        cmp     byte [r14+rax],0
        jne     .hit
        mov     rdi,r12
        lea     rsi,[r12+2]
        mov     ecx,[length]
        dec     ecx
        rep movsw
        mov     [rdi],r13w
        jmp     .mark
.hit:
        mov     byte [r14+rbx],2
        jmp     lost_life
.grow:
        mov     ecx,[length]
        mov     [r12+rcx*2],r13w
        inc     dword [length]
        add     dword [score],100
        cmp     byte [mode],0
        jne     .mark
        dec     dword [speed_count]
        jns     .mark
        mov     eax,[speed_interval]
        mov     [speed_count],eax
        cmp     dword [period],4
        jb      .mark
        dec     dword [period]
.mark:
        mov     byte [r14+r13],2
        cmp     dword [score],0
        je      .next
        dec     dword [score]
.next:
        cmp     r13d,[food]
        jne     next_deadline
        cmp     byte [mode],0
        je      .food
        cmp     dword [length],10
        jne     .food
        inc     dword [stage_no]
        cmp     dword [stage_no],36
        jbe     splash
        mov     dword [stage_no],1
        jmp     splash
.food:
        call    spawn_food
        jc      end_game
next_deadline:
        mov     eax,[period]
        add     rax,[now]
        mov     [deadline],rax
        ret

spawn_food:
        lea     rsi,[board]
        xor     ecx,ecx
        xor     edx,edx
.count:
        cmp     byte [rsi+rcx],0
        jne     .used
        inc     edx
.used:
        inc     ecx
        cmp     ecx,CELLS
        jb      .count
        test    edx,edx
        jz      .none
        mov     ecx,edx
        mov     rax,[now]
        shl     rax,1
        xor     edx,edx
        div     rcx
        xor     ecx,ecx
.find:
        cmp     byte [rsi+rcx],0
        jne     .next
        test    edx,edx
        jz      .found
        dec     edx
.next:
        inc     ecx
        jmp     .find
.found:
        mov     [food],ecx
        clc
        ret
.none:
        stc
        ret

lost_life:
        cmp     byte [mode],0
        je      end_game
        dec     dword [lives]
        jz      end_game
splash:
        mov     byte [screen],SPLASH
        mov     rax,[now]
        add     rax,200
        mov     [deadline],rax
        ret
end_game:
        mov     byte [running],0
        mov     byte [screen],GAME_OVER
        movzx   ecx,byte [mode]
        lea     rdx,[best]
        mov     eax,[score]
        cmp     eax,[rdx+rcx*4]
        jbe     .out
        mov     byte [screen],RECORD_SCREEN
        mov     dword [champ_len],0
        mov     byte [champion],0
.out:
        ret
record_key:
        cmp     dl,0x1c
        je      .save
        cmp     dl,1
        je      menu_screen
        mov     ecx,[champ_len]
        lea     rdi,[champion]
        cmp     dl,0xe
        jne     .text
        test    ecx,ecx
        jz      tick
        dec     ecx
        jmp     .put
.text:
        cmp     al,32
        jb      tick
        cmp     al,126
        ja      tick
        cmp     ecx,15
        jae     tick
        mov     [rdi+rcx],al
        inc     ecx
.put:
        mov     [champ_len],ecx
        mov     byte [rdi+rcx],0
        jmp     repaint
.save:
        call    save_record
        jmp     menu_screen
exit_game:
        xor     edi,edi
        xor     eax,eax
        syscall

include 'config.inc'
include 'draw.inc'
include 'levels.inc'
include '../common/ini.inc'
include '../common/ini-edit.inc'
include '../common/fileio.inc'
include '../common/canvas.inc'
arrow_scans db 0x4b,0x50,0x48,0x4d
caption db 'Snake'
.end:
