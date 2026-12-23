; Native port of programs/system/icon/icon.asm (Icon Manager 3.11).
; Keep the original grid, strip, field rows and Add/Remove workflows.
; Negative columns/rows count from the opposite screen edge.
WINDOW_CLIENT_WIDTH = 300
WINDOW_CLIENT_HEIGHT = 412-24
DEMO_X = 210
DEMO_Y = 30
RGB_PASS_ARGUMENT = 1
include '../common/rgb-demo.inc'
ICONS_USE_WIDE = 1
include '../common/desktop-icons.inc'
include '../common/clipboard.inc'
include '../common/button.inc'
include '../common/text6.inc'
LINE_EDIT_UTF8 = 1
ADD_ICON = 1
REMOVE_ICON = 2
RESET_ICONS = 3
EDIT_TITLE = 1
EDIT_PATH = 2
EDIT_PARAM = 3
EDIT_X = 4
EDIT_Y = 5

; The background handler consumes its temporary snapshot before every
; full repaint. Share the canvas storage so three KIC2 copies never
; overwrite the launch argument page or the inline thread stacks.
virtual at frame
snapshot rb ICONS_BYTES
if $ < RGB_DATA_END
        rb RGB_DATA_END-$
end if
button_style rd 1
initial_argument rq 1
revision rq 1
baseline rb ICONS_BYTES
icons rd ICONS_BYTES/4
items = icons + ICONS_ITEMS
icon_total = icons + ICONS_COUNT
selected rd 1
cur_band rd 1
action rd 1
message rq 1
editing rd 1
edit_limit rd 1
field rb ICON_TEXT_BYTES
input_len rd 1
cursor rd 1
first_col rd 1
select_all db ?
control_down db ?
paste_buffer rb COMMAND_PASTE_BYTES
paste_scratch rb COMMAND_PASTE_BYTES
name_view rb ICON_TEXT_BYTES
field_column rd 1
temp rb 64
x_text rb 16
y_text rb 16
assert $ <= 0x1007ef000
end virtual

main:
        mov     [initial_argument],r15
        set_native_caption title
read_settings:
        mov     esi,ICONS_WIDE_SNAPSHOT
        call    settings
        test    rax,rax
        js      quit
        call    remember_layout
        mov     dword [selected],0
        call    band
        xor     esi,esi
        xchg    rsi,[initial_argument]
        test    rsi,rsi
        jz      redraw
        cmp     byte [rsi],'@'
        jne     redraw
        cmp     dword [rsi],'@add'
        je      add_icon
        movzx   edi,byte [rsi+1]
        sub     edi,'0'
        cmp     edi,9
        ja      redraw
        movzx   eax,byte [rsi+2]
        sub     eax,'0'
        cmp     eax,9
        ja      redraw
        imul    edi,10
        add     edi,eax
        cmp     byte [rsi+3],':'
        jne     redraw
        add     rsi,4
        mov     ecx,16
        xor     edx,edx
.decode:
        movzx   eax,byte [rsi]
        inc     rsi
        sub     eax,'0'
        cmp     eax,9
        jbe     .append
        sub     eax,'A'-'0'-10
        cmp     eax,10
        jb      redraw
        cmp     eax,15
        ja      redraw
.append:
        shl     rdx,4
        or      rdx,rax
        loop    .decode
        cmp     byte [rsi],0
        jne     redraw
        cmp     rdx,[revision]
        jne     layout_conflict
        cmp     edi,[icon_total]
        jae     layout_conflict
        mov     [selected],edi
        call    band
        lea     rax,[properties_text]
        jmp     status
redraw:
        call    draw_window
still:
        mov     eax,SYS_WAIT_EVENT
        mov     edi,EVENT_KEY or EVENT_POINTER or EVENT_REDRAW or EVENT_BACKGROUND
        mov     rsi,EVENT_FOREVER
        syscall
        test    eax,EVENT_BACKGROUND
        jnz     background_event
        test    eax,EVENT_REDRAW
        jnz     redraw
        test    eax,EVENT_KEY
        jnz     key
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      still
        push    rax
        call    finish_edit
        pop     rax
        jc      redraw
        movzx   ecx,ax
        shr     eax,16
        sub     eax,35-24
        cmp     eax,200
        jb      grid
        add     eax,35
        cmp     eax,237
        jb      cancel
        cmp     eax,270
        jb      strip
        sub     ecx,20
        cmp     ecx,260
        jae     cancel
        cmp     eax,290
        jb      cancel
        cmp     eax,330
        jae     main_buttons
        sub     eax,290
        xor     edx,edx
        mov     ecx,14
        div     ecx
        inc     eax
        jmp     begin_edit
main_buttons:
        cmp     eax,344
        jb      save
        cmp     eax,358
        jae     coordinates
        cmp     ecx,130
        jae     remove
add_icon:
        mov     dword [action],ADD_ICON
        lea     rax,[add_text]
        jmp     status
remove:
        mov     dword [action],REMOVE_ICON
        lea     rax,[rem_text]
        jmp     status
coordinates:
        sub     eax,374
        cmp     eax,18
        jae     cancel
        cmp     ecx,76
        jb      .x
        cmp     ecx,152
        jae     reset
        mov     eax,EDIT_Y
        jmp     begin_edit
.x:
        mov     eax,EDIT_X
        jmp     begin_edit

key:
        mov     eax,SYS_READ_KEY
        syscall
        mov     ecx,edx
        and     ecx,0x7f
        cmp     ecx,1dh
        jne     .press
        test    dl,80h
        setz    [control_down]
        jmp     still
.press:
        test    dl,80h
        jnz     still
        cmp     dl,1
        jne     .command
        mov     eax,[action]
        or      eax,[editing]
        jz      quit
        jmp     cancel
.command:
        cmp     dl,3fh
        je      reload_layout
        cmp     dl,3ch
        je      save
        cmp     dword [editing],0
        je      .browse
        cmp     al,13
        je      .finish
        lea     rdi,[field]
        mov     r9d,[edit_limit]
        call    http_field_key
        jmp     redraw
.finish:
        call    finish_edit
        jmp     redraw
.browse:
        cmp     dl,52h
        je      add_icon
        cmp     dl,53h
        je      remove
        cmp     dl,47h
        je      .home
        cmp     dl,4fh
        je      .end
        cmp     dword [icon_total],0
        je      still
        cmp     dl,49h
        je      .previous
        cmp     dl,51h
        je      .next
        mov     r8d,edx
        call    current_icon
        mov     ecx,[rdi+ICON_X]
        mov     edx,[rdi+ICON_Y]
        cmp     r8b,4bh
        je      .left
        cmp     r8b,4dh
        je      .right
        cmp     r8b,48h
        je      .up
        cmp     r8b,50h
        jne     still
        inc     edx
        jmp     .move
.up:
        dec     edx
        jmp     .move
.left:
        dec     ecx
        jmp     .move
.right:
        inc     ecx
.move:
        call    move_icon
        jmp     redraw
.previous:
        mov     eax,[selected]
        test    eax,eax
        jnz     .dec
        mov     eax,[icon_total]
.dec:
        dec     eax
        jmp     select_icon
.next:
        mov     eax,[selected]
        inc     eax
        cmp     eax,[icon_total]
        jb      select_icon
        xor     eax,eax
        jmp     select_icon
.home:
        mov     dword [cur_band],0
        jmp     cancel
.end:
        mov     dword [cur_band],ICON_COUNT-8
        jmp     cancel

strip:
        sub     ecx,5
        cmp     ecx,290
        jae     cancel
        sub     ecx,9
        js      .left
        cmp     ecx,34*8
        jae     .right
        cmp     dword [icon_total],0
        je      cancel
        mov     eax,ecx
        xor     edx,edx
        mov     ecx,34
        div     ecx
        add     eax,[cur_band]
        mov     edx,eax
        call    current_icon
        mov     [rdi+ICON_IMAGE],edx
        jmp     changed
.left:
        cmp     dword [cur_band],0
        je      still
        dec     dword [cur_band]
        jmp     cancel
.right:
        cmp     dword [cur_band],ICON_COUNT-8
        jae     still
        inc     dword [cur_band]
        jmp     cancel

; The original icon_table uses 26x20 cells. This version fills all
; ten rows and columns and exposes outlying entries via PgUp/PgDn.
grid:
        sub     ecx,20
        cmp     ecx,260
        jae     cancel
        mov     edi,20
        xor     edx,edx
        div     edi
        mov     esi,eax
        mov     eax,ecx
        xor     edx,edx
        mov     edi,26
        div     edi
        mov     ecx,eax
        mov     edx,esi
        call    signed_grid
        call    find_icon
        cmp     dword [action],ADD_ICON
        je      .insert
        cmp     dword [action],REMOVE_ICON
        je      .delete
        cmp     eax,-1
        jne     select_icon
        cmp     dword [icon_total],0
        je      cancel
        call    move_icon
        jmp     redraw
.insert:
        cmp     eax,-1
        jne     occupied
        mov     eax,[icon_total]
        cmp     eax,ICONS_MAX
        jae     .full
        mov     [selected],eax
        inc     dword [icon_total]
        call    current_icon
        mov     [rdi+ICON_X],ecx
        mov     [rdi+ICON_Y],edx
        add     rdi,ICON_IMAGE
        lea     rsi,[icon_default]
        mov     ecx,ICON_BYTES-ICON_IMAGE
        rep movsb
        jmp     .reband
.full:
        lea     rax,[full_text]
        jmp     warning
.delete:
        cmp     eax,-1
        je      cancel
        dec     dword [icon_total]
        mov     ecx,[icon_total]
        sub     ecx,eax
        imul    ecx,ICON_BYTES
        lea     rsi,[rdi+ICON_BYTES]
        rep movsb
        xor     eax,eax
        mov     ecx,ICON_BYTES/8
        rep stosq
        mov     dword [selected],0
.reband:
        call    band
        jmp     changed

select_icon:
        mov     [selected],eax
        call    band
cancel:
        mov     dword [editing],0
        xor     eax,eax
        jmp     warning
changed:
        lea     rax,[changed_text]
warning:
        mov     dword [action],0
status:
        mov     [message],rax
        jmp     redraw
occupied:
        lea     rax,[busy_text]
        jmp     warning
reset:
        cmp     dword [action],RESET_ICONS
        je      .apply
        mov     dword [action],RESET_ICONS
        lea     rax,[reset_text]
        jmp     status
.apply:
        mov     esi,ICONS_WIDE_RESET_CHECKED
        call    settings
        test    rax,rax
        js      failed
        lea     rax,[saved_text]
        mov     [message],rax
        mov     dword [action],0
        jmp     read_settings
save:
        call    finish_edit
        jc      redraw
        mov     esi,ICONS_WIDE_SAVE_CHECKED
        call    settings
        test    rax,rax
        js      failed
        call    remember_layout
        lea     rax,[saved_text]
        jmp     warning
failed:
        cmp     rax,-12
        je      layout_conflict
        lea     rax,[failed_text]
        jmp     warning
; Background events also arrive for wallpaper changes. Only refresh
; this editor when the actual icon revision has changed.
background_event:
        mov     edi,SYSTEM_BACKGROUND_DAMAGE
        mov     eax,SYS_SYSTEM
        syscall
        mov     esi,ICONS_WIDE_SNAPSHOT
        lea     rdx,[snapshot]
        call    request_settings
        test    rax,rax
        js      failed
        cmp     r8,[revision]
        je      redraw
        mov     eax,[editing]
        or      eax,[action]
        jnz     layout_conflict
        lea     rsi,[baseline]
        lea     rdi,[icons]
        mov     ecx,ICONS_BYTES/8
        repe cmpsq
        jne     layout_conflict
        lea     rsi,[snapshot]
        lea     rdi,[icons]
        mov     ecx,ICONS_BYTES/8
        rep movsq
        call    remember_layout
        mov     dword [selected],0
        call    band
        lea     rax,[refreshed_text]
        jmp     status
layout_conflict:
        lea     rax,[conflict_text]
        jmp     status
reload_layout:
        mov     dword [editing],0
        mov     dword [action],0
        lea     rax,[refreshed_text]
        mov     [message],rax
        jmp     read_settings
remember_layout:
        mov     [revision],r8
        lea     rsi,[icons]
        lea     rdi,[baseline]
        mov     ecx,ICONS_BYTES/8
        rep movsq
        ret
settings:
        mov     r10,[revision]
        lea     rdx,[icons]
request_settings:
        mov     edi,SYSTEM_DESKTOP_ICONS
        mov     eax,SYS_SYSTEM
        syscall
        ret

include 'edit.inc'
include 'draw.inc'
include '../common/line-edit.inc'
include '../common/http-fields.inc'
include '../common/line-paste.inc'
include '../common/clipboard-snapshot.inc'
include '../common/clipboard-text.inc'
include '../common/utf8.inc'
include '../common/fileio.inc'

title db 'Icon Manager'
.end:
icon_default:
        dd 4,0
        db 'CALC',0
        rb ICON_PATH-ICON_LABEL-5
        db '/PROGRAMS/CALC.BIN',0
        rb ICON_BYTES-ICON_IMAGE-($-icon_default)
properties_text db 'SHORTCUT PROPERTIES',0
add_text db 'CLICK ON A NOT USED POSITION',0
rem_text db 'CLICK ICON POSITION',0
changed_text db 'APPLY CHANGES TO SAVE',0
busy_text db 'POSITION ALREADY IN USE',0
full_text db 'ICON LIMIT REACHED',0
reset_text db 'CLICK RESET AGAIN TO RESTORE DEFAULTS',0
saved_text db 'CHANGES SAVED',0
refreshed_text db 'DESKTOP ICONS RELOADED',0
conflict_text db 'LAYOUT CHANGED. F5 DISCARDS LOCAL EDITS',0
failed_text db 'SAVE FAILED. CHECK PATH AND DISK',0
invalid_text db 'CHECK TEXT OR COORDINATE (-128 TO 127)',0
font6 file '../../kernel/desktop/assets/classic-font.raw'
strip_file file '../../kernel/desktop/assets/dock-icons.bgra'
assert $-strip_file = ICON_COUNT*32*32*4
