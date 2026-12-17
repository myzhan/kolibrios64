; Port of programs/develop/examples/example2/example2.asm and dialogs1.inc.
; Original client Y coordinates include the grab bar. The native WM
; supplies its own 24px title, so the menu starts at the client top.
WINDOW_CLIENT_WIDTH = 300
WINDOW_CLIENT_HEIGHT = 120-24
DEMO_X = 100
DEMO_Y = 100
include '../common/rgb-demo.inc'
include '../common/process.inc'
include '../common/console.inc'
include '../common/button.inc'
include '../common/text6.inc'

m_x = 5
m_xs = 290
m_ys = 14
g_height = 110-24
g_buttons_y = 75-24
virtual at RGB_DATA_END
        button_style rd 1
        menu_action rb 5
        label_text rb 13
        g_n rd 1
        window_on rd 1       ; 0 idle, 1 active, 2 result ready
        result rd 1
        popup rd 220*g_height
end virtual

main:
        set_native_caption labelt
        mov     dword [g_n],-1
        call    read_button_style
redraw:
        call    draw_window_main
still:
        mov     edi,EVENT_KEY or EVENT_POINTER or EVENT_REDRAW
        mov     rsi,EVENT_FOREVER
        mov     ebp,[window_on]
        test    ebp,ebp
        jnz     .poll
        cmp     dword [g_n],-1
        je      .sleep
.poll:
        mov     esi,3
.sleep:
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_REDRAW
        jz      .key
        call    read_button_style
        jmp     redraw
.key:
        test    eax,EVENT_KEY
        jz      .child
        mov     eax,SYS_READ_KEY
        syscall
        test    edx,edx
        jz      .lost
        cmp     dl,1
        jne     .child
        cmp     dword [g_n],-1
        je      quit
        jmp     dismiss
.lost:
        cmp     dword [g_n],-1
        jne     dismiss
.child:
        test    ebp,ebp
        jz      .sample
        cmp     dword [window_on],2
        jne     .drain
        mov     eax,[result]
        mov     dword [menu_action],eax
        mov     dword [window_on],0
        jmp     redraw
.drain:
        ; Ignore clicks on the main client while the child is going
        ; away, but drain the event to avoid carrying it to the next box.
        mov     eax,SYS_POLL
        mov     edi,POLL_CLIENT
        syscall
        jmp     still
.sample:
        mov     eax,SYS_POLL
        mov     edi,POLL_CLIENT
        syscall
        test    rax,rax
        js      still
        movzx   ecx,ax
        shr     eax,16
        cmp     eax,m_ys
        ja      .body
        cmp     ecx,150
        jae     .body
        test    edx,POLL_PRESS
        jnz     .header
        cmp     dword [g_n],-1
        je      still
.header:
        mov     edi,edx
        mov     eax,ecx
        xor     edx,edx
        mov     ecx,50
        div     ecx
        cmp     eax,[g_n]
        jne     .open
        test    edi,POLL_PRESS
        jnz     dismiss
        jmp     still
.open:
        mov     [g_n],eax
        mov     dword [menu_action],'MD  '
        jmp     redraw
.body:
        test    edx,POLL_PRESS
        jz      still
        cmp     dword [g_n],-1
        je      .button
        imul    edx,[g_n],50
        sub     ecx,edx
        sub     ecx,m_x
        cmp     ecx,96
        jae     dismiss
        sub     eax,m_ys+4
        js      dismiss
        xor     edx,edx
        mov     ecx,14
        div     ecx
        mov     edx,[g_n]
        lea     rsi,[menus]
        mov     rsi,[rsi+rdx*8]
        movzx   ecx,byte [rsi+1]
        sub     ecx,64
        cmp     eax,ecx
        jae     dismiss
        ; dialogs1 assigns a real button to every '+' record, even '-'.
        add     eax,'A'
        shl     eax,8
        lea     eax,[rax+rdx+'A']
        mov     dword [g_n],-1
        mov     dword [menu_action],eax
        cmp     ax,'AD'
        je      quit
        jmp     redraw
.button:
        sub     ecx,25
        cmp     ecx,150
        jae     still
        sub     eax,61-24
        mov     r12d,170
        cmp     eax,14
        jb      alert_box
        sub     eax,20
        mov     r12d,220
        cmp     eax,14
        jb      alert_box
        jmp     still
dismiss:
        mov     dword [g_n],-1
        mov     dword [menu_action],'----'
        jmp     redraw

draw_window_main:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xffffff
        canvas_button 25,61-24,150,14,0x4466aa
        canvas_button 25,81-24,150,14,0x4466aa
        mov     ebx,0xffffff
        lea     rsi,[text]
        lea     r8,[frame+(65-24)*STRIDE+38*4]
        call    draw_text6
        lea     r8,[frame+(85-24)*STRIDE+38*4]
        call    draw_text6
        xor     ebx,ebx
        lea     rsi,[menu_action]
        lea     r8,[frame+(70-24)*STRIDE+220*4]
        call    draw_text6
        canvas_box m_x,0,m_xs+1,m_ys+1,0
        canvas_box m_x,1,m_xs+1,m_ys-1,0xf0f8ff
        xor     r12d,r12d
.header:
        lea     rsi,[menus]
        mov     rsi,[rsi+r12*8]
        add     rsi,3
        imul    eax,r12d,50*4
        lea     r8,[frame+4*STRIDE+10*4]
        add     r8,rax
        call    label12
        inc     r12d
        cmp     r12d,3
        jb      .header
        mov     eax,[g_n]
        cmp     eax,-1
        je      .done
        lea     rsi,[menus]
        mov     r13,[rsi+rax*8]
        movzx   r14d,byte [r13+1]
        sub     r14d,64
        imul    r12d,eax,50
        add     r12d,m_x
        imul    r8d,r14d,14
        add     r8d,7
        canvas_box r12d,m_ys+1,96,r8d,0x0000cc
        lea     edi,[r12+1]
        imul    r8d,r14d,14
        add     r8d,5
        canvas_box edi,m_ys+2,94,r8d,0xffffff
        lea     r15,[frame+(m_ys+8)*STRIDE+5*4]
        lea     r15,[r15+r12*4]
.row:
        inc     r13
        cmp     byte [r13],'+'
        jne     .row
        lea     rsi,[r13+1]
        mov     r8,r15
        call    label12
        add     r15,14*STRIDE
        dec     r14d
        jnz     .row
.done:
        jmp     present_canvas

label12:
        lea     rdi,[label_text]
        mov     ecx,12
        rep movsb
        lea     rsi,[label_text]
        jmp     draw_text6

include 'dialogs1.inc'
menus dq menu_file,menu_edit,menu_help
menu_file db '*D FILE        +Save File   +Load File   +-           +Quit        '
menu_edit db '*B EDIT        +Copy        +Paste       '
menu_help db '*B HELP        +Setup       +About..     '
          db '@'
text db 'OPEN ALERT BOX',0,'OPEN CHOOSE BOX',0
labelt db 'EXAMPLE APPLICATION'
.end:
font6 file '../../kernel/desktop/assets/classic-font.raw'
