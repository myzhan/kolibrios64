; Audio CD Player 1.1beta-2 by Dmitry Yushko, native 64-bit port.
; programs/other/outdated/cdp/cdp.asm. Reuse the original 219x168 layout
; and key bindings. All disc access goes through the optical service.
WINDOW_CLIENT_WIDTH = 219
WINDOW_CLIENT_HEIGHT = 168-24
DEMO_X = 50
DEMO_Y = 100
include '../common/rgb-demo.inc'
include '../common/disk.inc'
include '../common/text6.inc'
include '../common/button.inc'

NORMAL_PLAY = 0
REPEAT_TRACK = 1
REPEAT_DISK = 2
SHUFFLE_DISK = 3
STOPPED = 0
PLAYING = 1
PAUSED = 2
PAGE_TRACKS = 40
SEEK_FRAMES = 5*OPTICAL_FRAMES_PER_SECOND
virtual at RGB_DATA_END
button_style rd 1
toc rb OPTICAL_TOC_BYTES
drive rd 1
count rd 1
selected rd 1                       ; zero-based TOC slot, -1 if none
first_visible rd 1
mode rd 1
help_screen rd 1
state rd 1
track_frames rd 1
start_tick rq 1
start_frame rd 1
position rd 1
display_seconds rd 1
message rq 1
digits rb 3
shuffle_left rd 1
shuftab rb 99
end virtual

main:
        set_native_caption labelt
        mov     edi,SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi,1
        mov     eax,SYS_SYSTEM
        syscall
reload:
        call    stop_playing
        mov     dword [help_screen],0
        call    read_cd
redraw:
        call    draw_window
still:
        mov     edi,EVENT_KEY or EVENT_POINTER or EVENT_REDRAW or EVENT_WINDOW_CLOSE
        mov     rsi,EVENT_FOREVER
        cmp     dword [state],PLAYING
        jne     .wait
        mov     esi,10
.wait:
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_WINDOW_CLOSE
        jnz     close
        mov     r15d,eax
        cmp     dword [state],PLAYING
        jne     .events
        call    current_trk_time
        cmp     eax,[display_seconds]
        je      .events
        or      r15d,EVENT_REDRAW
.events:
        test    r15d,EVENT_REDRAW
        jnz     redraw
        test    r15d,EVENT_KEY
        jnz     key
        test    r15d,EVENT_POINTER
        jz      still
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      still
        movzx   ecx,ax
        shr     eax,16
        sub     ecx,12
        cmp     ecx,195
        jae     still
        cmp     eax,135-24
        jb      .grid
        cmp     eax,155-24
        jae     still
        mov     eax,ecx
        xor     edx,edx
        mov     ecx,25
        div     ecx
        cmp     edx,20
        jae     still
        lea     rdx,[actions]
        mov     al,[rdx+rax]
        jmp     action
.grid:
        cmp     dword [help_screen],0
        jne     still
        sub     eax,32-24
        cmp     eax,80
        jae     still
        mov     edi,20
        xor     edx,edx
        div     edi
        cmp     edx,15
        jae     still
        imul    esi,eax,10
        mov     eax,ecx
        xor     edx,edx
        div     edi
        cmp     edx,15
        jae     still
        add     eax,esi
        add     eax,[first_visible]
        cmp     eax,[count]
        jae     still
        lea     rdi,[toc]
        test    byte [rdi+rax*OPTICAL_TRACK_BYTES+OPTICAL_TRACK_CONTROL],OPTICAL_TRACK_DATA
        jnz     still
        call    select_track
        call    renew_shuftab
        xor     r8d,r8d
        call    play_from
        jmp     redraw

key:
        mov     eax,SYS_READ_KEY
        syscall
        test    dl,80h
        jnz     still
        cmp     dl,1
        je      .escape
        cmp     dl,4bh
        je      .left
        cmp     dl,4dh
        je      .right
        cmp     dl,49h
        je      .previous
        cmp     dl,51h
        je      .more
        or      al,32
        cmp     al,'h'
        je      .help
        cmp     al,'2'
        jne     action
.help:
        cmp     dword [help_screen],0
        jne     still
        mov     dword [help_screen],1
        jmp     redraw
.escape:
        cmp     dword [help_screen],0
        je      close
        mov     dword [help_screen],0
        jmp     redraw
.left:
        cmp     dword [help_screen],1
        jbe     still
        dec     dword [help_screen]
        jmp     redraw
.right:
        mov     eax,[help_screen]
        dec     eax
        cmp     eax,2
        jae     still
        inc     dword [help_screen]
        jmp     redraw
.previous:
        cmp     dword [first_visible],0
        je      still
        sub     dword [first_visible],PAGE_TRACKS
        jmp     redraw
.more:
        mov     eax,[first_visible]
        add     eax,PAGE_TRACKS
        cmp     eax,[count]
        jae     still
        mov     [first_visible],eax
        jmp     redraw

action:
        cmp     al,'l'
        je      reload
        cmp     al,'m'
        je      .mode
        cmp     al,'p'
        je      .play
        cmp     al,'s'
        je      .stop
        cmp     dword [selected],-1
        je      still
        cmp     dword [state],PAUSED
        je      still
        cmp     al,'n'
        je      .next
        cmp     al,'b'
        je      .back
        cmp     dword [state],PLAYING
        jne     still
        mov     r8d,[position]
        cmp     al,'f'
        je      .forward
        cmp     al,'r'
        jne     still
        sub     r8d,SEEK_FRAMES
        jnc     .seek
        xor     r8d,r8d
        jmp     .seek
.forward:
        add     r8d,SEEK_FRAMES
        cmp     r8d,[track_frames]
        jae     still
.seek:
        call    play_from
        jmp     redraw
.mode:
        inc     dword [mode]
        and     dword [mode],3
        call    renew_shuftab
        jmp     redraw
.play:
        call    play_acd
        jmp     redraw
.stop:
        call    stop_playing
        jmp     redraw
.next:
        mov     edi,1
        jmp     .advance
.back:
        mov     edi,-1
.advance:
        call    advance
        jmp     redraw
close:
        call    stop_playing
        jmp     quit

include 'playback.inc'
include 'draw.inc'
include 'help.inc'
actions db 'mbnrspfl'
labelt db 'CD player'
.end:
font6 file '../../kernel/desktop/assets/classic-font.raw'
