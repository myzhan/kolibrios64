; Native port of programs/develop/examples/example3/example3.asm.
; The original kmenu.obj is a 32-bit module. Keep the same menu tree,
; separator and button IDs as static tables, including both 134 entries.
x_size = 381
y_size = 200
WINDOW_CLIENT_WIDTH = x_size
WINDOW_CLIENT_HEIGHT = y_size - 24
DEMO_X = 50
DEMO_Y = 50
include '../common/rgb-demo.inc'
include '../common/text6.inc'

MAIN_WIDTH = 44
MENU_HEIGHT = 18
ROW_HEIGHT = 16
POP_WIDTH = 76
DIVIDER = 2

virtual at RGB_DATA_END
colors rd SC_BASE_SIZE/4
opened rd 1                  ; 0 closed, 1..4 File/Edit/Test/Help
focused rq 1                 ; active menu entry or zero
last_pointer rd 1
button_press rd 1
number rb 4
end virtual

main:
        set_native_caption window_text
refresh:
        mov     edi,SYSTEM_GET_COLORS
        lea     rsi,[colors]
        mov     edx,SC_BASE_SIZE
        mov     eax,SYS_SYSTEM
        syscall
        cmp     eax,SC_BASE_SIZE
        jne     quit
redraw:
        call    paint
still:
        mov     edi,EVENT_KEY or EVENT_POINTER or EVENT_REDRAW
        mov     rsi,EVENT_FOREVER
        cmp     dword [opened],0
        je      .sleep
        mov     esi,3
.sleep:
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_REDRAW
        jnz     refresh
        test    eax,EVENT_KEY
        jnz     key
        mov     eax,SYS_POLL
        mov     edi,POLL_CLIENT
        syscall
        test    rax,rax
        js      still
        and     edx,POLL_PRESS
        jnz     .changed
        cmp     eax,[last_pointer]
        je      still
.changed:
        mov     [last_pointer],eax
        movzx   ecx,ax
        shr     eax,16
        cmp     eax,MENU_HEIGHT
        jae     .body
        sub     ecx,2
        cmp     ecx,MAIN_WIDTH*4
        jae     .outside
        mov     edi,edx
        mov     eax,ecx
        xor     edx,edx
        mov     ecx,MAIN_WIDTH
        div     ecx
        inc     eax
        cmp     eax,[opened]
        jne     .switch
        test    edi,edi
        jnz     dismiss
        jmp     clear_focus
.switch:
        test    edi,edi
        jnz     .open
        cmp     dword [opened],0
        je      still
.open:
        mov     [opened],eax
        jmp     dismiss_row
.body:
        cmp     dword [opened],0
        je      still
        call    current_menu
        sub     ecx,r12d
        cmp     ecx,POP_WIDTH
        jae     .outside
        sub     eax,MENU_HEIGHT+1
        js      .outside
.lookup:
        movzx   esi,byte [r13]
        test    esi,esi
        jz      .outside
        sub     eax,esi
        js      .row
        add     r13,ENTRY_SIZE
        jmp     .lookup
.row:
        cmp     byte [r13],DIVIDER
        je      clear_focus
        cmp     [focused],r13
        je      .same
        mov     [focused],r13
        test    edx,edx
        jz      redraw
        jmp     choose
.same:
        test    edx,edx
        jnz     choose
        jmp     still
.outside:
        test    edx,edx
        jnz     dismiss
clear_focus:
        cmp     qword [focused],0
        je      still
        jmp     dismiss_row

key:
        mov     eax,SYS_READ_KEY
        syscall
        test    edx,edx
        jz      dismiss               ; empty queue after losing focus
        test    dl,80h
        jnz     still
        cmp     dl,1
        jne     .shortcuts
        cmp     dword [opened],0
        je      quit
        jmp     dismiss
.shortcuts:
        cmp     dl,44h                ; F10
        jne     .check
        cmp     dword [opened],0
        jne     dismiss
        ; A stationary pointer must not cancel keyboard selection.
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        mov     [last_pointer],eax
        mov     dword [opened],1
        jmp     .first
.check:
        cmp     dword [opened],0
        je      still
        cmp     dl,1ch
        je      choose
        cmp     dl,4bh
        je      .left
        cmp     dl,4dh
        je      .right
        cmp     dl,48h
        je      .up
        cmp     dl,50h
        jne     still
        call    current_menu
        mov     rax,[focused]
        test    rax,rax
        jz      .select
.next:
        add     rax,ENTRY_SIZE
        cmp     byte [rax],DIVIDER
        je      .next
        cmp     byte [rax],0
        cmovne  r13,rax
        jmp     .select
.up:
        call    current_menu
        mov     rax,[focused]
        cmp     rax,r13
        ja      .prev
        mov     rax,r13
.end:
        add     rax,ENTRY_SIZE
        cmp     byte [rax],0
        jne     .end
.prev:
        sub     rax,ENTRY_SIZE
        cmp     byte [rax],DIVIDER
        je      .prev
        mov     r13,rax
        jmp     .select
.left:
        sub     dword [opened],2
.right:
        mov     eax,[opened]
        and     eax,3
        inc     eax
        mov     [opened],eax
.first:
        call    current_menu
.select:
        mov     [focused],r13
        jmp     redraw

; Original Quit is a sample command (112). Only button 1 closes.
choose:
        mov     rax,[focused]
        test    rax,rax
        jz      still
        movzx   eax,byte [rax+1]
        mov     [button_press],eax
dismiss:
        mov     dword [opened],0
dismiss_row:
        mov     qword [focused],0
        jmp     redraw

; R12D = popup left edge, R13 = first row. Preserve the pointer sample.
current_menu:
        mov     r12d,[opened]
        dec     r12d
        lea     r13,[menus]
        mov     r13,[r13+r12*8]
        imul    r12d,MAIN_WIDTH
        add     r12d,2
        ret

include 'paint.inc'

window_text db 'Menu example'
.end:
button_no db 'Button N:',0
headers db 'File',0,'Edit',0,'Test',0,'Help',0
menus dq main_menu_File,main_menu_Edit,main_menu_Test,main_menu_Help
ENTRY_SIZE = 10
macro item name,id
        local base
        base:
        db ROW_HEIGHT,id,name,0
        rb ENTRY_SIZE-($-base)
end macro
main_menu_File:
        item 'Load',110
        item 'Save',111
        db DIVIDER
        rb ENTRY_SIZE-1
        item 'Quit',112
        db 0
main_menu_Edit:
        item 'Copy',120
        item 'Paste',121
        db 0
main_menu_Test:
        item 'Test 1',130
        item 'Test 2',131
        item 'Test 3',132
        item 'Test 4',133
        item 'Test 5',134
        item 'Test 6',134
        db 0
main_menu_Help:
        item 'Setup',140
        item 'About..',141
        db 0
font6 file '../../kernel/desktop/assets/classic-font.raw'
