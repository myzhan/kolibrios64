; Native SkinCfg. Keep edits in a private copy of the source SKN.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
WINDOW_CLIENT_WIDTH = 512
WINDOW_CLIENT_HEIGHT = 380
include '../common/window.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/disk.inc'
include '../common/fileio.inc'
include '../common/file-write.inc'
include '../common/button.inc'
include '../common/ini.inc'
include '../eskin/style-ini.inc'
INI_LONG_VALUES = 256             ; native early boot accepts 255 path bytes
include '../common/ini-edit.inc'
include '../common/canvas.inc'

virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
button_style rd 1
skin rb SKIN_MAX_BYTES
ini rb STYLE_INI_CAP+1
style_path rq 1
dtp_argument rq 1
dtp_path rb PROCESS_PATH_BYTES
standalone_palette rd SC_BASE_SIZE/4
disk_info rd DISK_INFO_SIZE/4
source rq 1
path rb PROCESS_PATH_BYTES
palette rq 1
message rq 1
length rd 1
selected rd 1
digits rd 1
changed db ?
hex rb 7
RGB_DIALOG_BASE = $
end virtual
include 'dialogs.inc'

start:
        cld
        mov     rbx,rdi
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,256 or (148 shl 16)
        xor     r10d,r10d
        syscall
        test    rax,rax
        jnz     quit
        set_native_caption caption
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi,1
        syscall
        lea     rax,[empty_path]
        mov     [source],rax
        call    read_style_ini
        cmp     byte [rbx],0
        je      .configured
        ; Like upstream SkinCfg, dispatch by the final extension. An
        ; explicit DTP edits the configured SKN copy, never the source.
        mov     rdi,rbx
        mov     ecx,PROCESS_ARGUMENT_BYTES
        mov     r8,rax
        xor     eax,eax
        repne   scasb
        jne     invalid
        sub     rdi,rbx
        cmp     edi,5
        jb      .skin
        mov     eax,[rbx+rdi-5]
        or      eax,0x20202000
        cmp     eax,'.dtp'
        jne     .skin
        mov     [dtp_argument],rbx
        mov     rax,r8
.configured:
        test    eax,eax
        jle     stock
        mov     ecx,eax
        lea     rdi,[ini]
        lea     rsi,[style]
        lea     rdx,[key]
        call    ini_value
        jc      stock
        test    ecx,ecx
        jz      stock
        cmp     byte [rsi],'/'
        jne     stock
        mov     byte [rsi+rcx],0
        cmp     ecx,PROCESS_PATH_BYTES
        jae     stock
        mov     rbx,rsi
.skin:
        mov     rdi,rbx
        jmp     load_skin
stock:
        lea     rdi,[shkvorka]
        jmp     load_skin
alternate:
        lea     rdi,[areasq]
load_skin:
        ; Leave the current document intact if reading the new one fails.
        mov     rbx,rdi
        lea     rsi,[incoming]
        call    load_skin_bytes
        mov     r14d,edx
        cmp     rax,20
        jl      invalid
        lea     rsi,[incoming]
        cmp     dword [rsi],'SKIN'
        jne     invalid
        cmp     dword [rsi+4],1
        jne     invalid
        mov     edx,[rsi+8]
        lea     rcx,[rdx+40+SC_BASE_SIZE]
        cmp     rcx,rax
        ja      invalid
        mov     ecx,[rsi+rdx+36]
        cmp     ecx,SC_BASE_SIZE
        jb      invalid
        cmp     ecx,SC_MAX_SIZE
        ja      invalid
        lea     rcx,[rdx+rcx+40]
        cmp     rcx,rax
        ja      invalid
        mov     [length],eax
        mov     ecx,eax
        lea     rdi,[skin]
        rep     movsb
        lea     rax,[skin]
        lea     rax,[rax+rdx+40]
        mov     [palette],rax
        mov     rsi,rbx
        lea     rdi,[path]
        mov     [source],rdi
        mov     ecx,PROCESS_PATH_BYTES-1
        call    copy_bounded_text
        mov     dword [digits],0
        mov     [changed],r14b          ; save unpacked when the source is KPCK
        mov     byte [dtp_path],0
        cmp     qword [dtp_argument],0
        jne     open_dtp_argument
        lea     rax,[hint]
        jmp     report
invalid:
        cmp     qword [dtp_argument],0
        je      .bad
        ; An independent DTP still works without a SKN on the volume.
        ; It can be applied and exported but cannot become a boot skin.
        lea     rsi,[standalone_palette]
        mov     edi,SYSTEM_GET_COLORS
        mov     edx,SC_BASE_SIZE
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,SC_BASE_SIZE
        jne     .bad
        lea     rax,[standalone_palette]
        mov     [palette],rax
        jmp     open_dtp_argument
.bad:
        lea     rax,[bad]
report:
        mov     [message],rax
paint:
        call    read_button_style
        call    clear_canvas
        canvas_text 16,12,COLOR_TITLE,choose
        canvas_button 140,8,112,26,COLOR_PANEL
        canvas_text 156,13,COLOR_TEXT,stock_name
        canvas_button 260,8,112,26,COLOR_PANEL
        canvas_text 284,13,COLOR_TEXT,alt_name
        canvas_button 380,8,116,26,COLOR_PANEL
        canvas_text 390,13,COLOR_TEXT,open_label
        mov     rcx,[source]
        lea     rax,[dtp_path]
        cmp     byte [rax],0
        cmovne  rcx,rax
        mov     edi,16
        mov     esi,44
        mov     edx,COLOR_MUTED
        call    draw_text
        cmp     qword [palette],0
        je      .actions
        xor     r12d,r12d
.row:
        imul    r13d,r12d,23
        add     r13d,70
        cmp     r12d,[selected]
        jne     .sample
        canvas_box 12,r13d,266,22,COLOR_SELECTED
.sample:
        mov     rbx,[palette]
        mov     r14d,[rbx+r12*4]
        and     r14d,0xffffff
        lea     esi,[r13+3]
        canvas_box 18,esi,28,16,r14d
        lea     rax,[names]
        mov     rcx,[rax+r12*8]
        mov     edi,54
        lea     esi,[r13+3]
        mov     edx,COLOR_TEXT
        call    draw_text
        mov     eax,r14d
        lea     rdi,[hex+6]
        mov     byte [rdi],0
        mov     ecx,6
        lea     rdx,[alphabet]
.nibble:
        dec     rdi
        mov     ebx,eax
        and     ebx,15
        mov     bl,[rdx+rbx]
        mov     [rdi],bl
        shr     eax,4
        loop    .nibble
        lea     esi,[r13+3]
        canvas_text 207,esi,COLOR_TITLE,hex
        inc     r12d
        cmp     r12d,10
        jb      .row
        mov     rbx,[palette]
        canvas_box 294,76,202,167,[rbx+SC_FRAME]
        canvas_box 296,78,198,26,[rbx+SC_GRAB]
        cmp     dword [length],0
        je      .plain
        call    preview_title
.plain:
        canvas_text 308,83,[rbx+SC_GRAB_TEXT],preview
        canvas_box 296,104,198,137,[rbx+SC_WORK]
        canvas_text 310,122,[rbx+SC_WORK_TEXT],sample
        canvas_box 310,149,150,2,[rbx+SC_WORK_GRAPH]
        canvas_button 310,178,112,27,[rbx+SC_WORK_BUTTON]
        canvas_text 342,183,[rbx+SC_WORK_BUTTON_TEXT],button
.actions:
        mov     ebp,COLOR_SELECTED
        mov     ebx,COLOR_PANEL
        cmp     dword [button_style],0
        jne     .styles
        xchg    ebp,ebx
.styles:
        canvas_button 310,210,80,26,ebp
        canvas_button 400,210,80,26,ebx
        canvas_text 342,215,COLOR_TEXT,gradient_label
        canvas_text 422,215,COLOR_TEXT,flat_label
        canvas_button 294,252,96,26,COLOR_PANEL
        canvas_button 400,252,96,26,COLOR_PANEL
        canvas_text 300,257,COLOR_TEXT,load_dtp_label
        canvas_text 406,257,COLOR_TEXT,save_dtp_label
        canvas_button 294,281,124,22,COLOR_PANEL
        canvas_text 306,284,COLOR_TEXT,apply_dtp_label
        canvas_text 428,284,COLOR_MUTED,pick_hint
        canvas_button 14,309,128,28,COLOR_PANEL
        canvas_button 152,309,144,28,COLOR_PANEL
        canvas_button 306,309,190,28,COLOR_PANEL
        canvas_text 26,315,COLOR_TEXT,apply_label
        canvas_text 165,315,COLOR_TEXT,save_label
        canvas_text 320,315,COLOR_TEXT,export_label
        mov     rcx,[message]
        mov     edi,14
        mov     esi,350
        mov     edx,COLOR_MUTED
        call    draw_text
        call    present_canvas
wait_event:
        cmp     qword [dialog_pid],0
        je      wait_input
        cmp     [dialog_kind],PICK_RGB
        je      poll_rgb
        call    poll_file_dialog
        test    eax,eax
        jnz     dialog_result
wait_input:
        mov     edi,EVENT_POINTER or EVENT_KEY or EVENT_WINDOW_CLOSE or EVENT_REDRAW
        mov     r10,[dialog_pid]
        test    r10,r10
        jz      .sleep
        or      edi,EVENT_CHILD_EXIT
        mov     rdx,[dialog_reader]
        test    rdx,rdx
        jz      .sleep
        or      edi,EVENT_PIPE_READ
.sleep:
        mov     eax,SYS_WAIT_EVENT
        mov     rsi,EVENT_FOREVER
        syscall
        test    eax,eax
        js      quit
        test    eax,EVENT_WINDOW_CLOSE
        jnz     quit
        test    eax,EVENT_PIPE_READ or EVENT_CHILD_EXIT
        jnz     wait_event
        test    eax,EVENT_REDRAW
        jnz     paint
        test    eax,EVENT_POINTER
        jnz     click
        mov     eax,SYS_READ_KEY
        syscall
        cmp     qword [dialog_pid],0
        jne     wait_event
        test    dl,0x80
        jnz     wait_event
        cmp     edx,1
        je      quit
        cmp     edx,0x1c
        je      apply
        cmp     edx,0x3c
        je      save
        cmp     edx,0x3d
        je      export
        cmp     edx,0x3e
        je      browse_skin
        cmp     edx,0x3f
        je      browse_colors
        cmp     edx,0x40
        je      save_colors_as
        cmp     edx,0x41
        je      choose_rgb
        cmp     edx,0x42
        je      apply_colors
        cmp     dl,0x48
        je      previous
        cmp     dl,0x50
        je      next
        cmp     qword [palette],0
        je      wait_event
        cmp     al,'0'
        jb      wait_event
        cmp     al,'9'
        jbe     .number
        or      al,32
        sub     al,'a'
        cmp     al,5
        ja      wait_event
        add     al,10
        jmp     .append
.number:
        sub     al,'0'
.append:
        movzx   eax,al
        mov     rbx,[palette]
        mov     edx,[selected]
        xor     ecx,ecx
        cmp     dword [digits],0
        je      .first
        mov     ecx,[rbx+rdx*4]
        shl     ecx,4
.first:
        or      ecx,eax
        mov     [rbx+rdx*4],ecx
        mov     byte [changed],1
        inc     dword [digits]
        cmp     dword [digits],6
        jb      paint
        mov     dword [digits],0
        jmp     paint
previous:
        mov     eax,[selected]
        test    eax,eax
        jz      wait_event
        dec     eax
        jmp     select_row
next:
        mov     eax,[selected]
        inc     eax
        cmp     eax,10
        jae     wait_event
select_row:
        mov     [selected],eax
        mov     dword [digits],0
        lea     rax,[hint]
        jmp     report
click:
        mov     eax,SYS_POLL
        mov     edi,POLL_CLIENT
        syscall
        cmp     qword [dialog_pid],0
        jne     wait_event
        test    edx,POLL_PRESS
        jz      wait_event
        movzx   ecx,ax
        shr     eax,16
        cmp     eax,8
        jb      wait_event
        cmp     eax,34
        jae     .rows
        sub     ecx,140
        cmp     ecx,112
        jb      stock
        sub     ecx,120
        cmp     ecx,112
        jb      alternate
        sub     ecx,120
        cmp     ecx,116
        jb      browse_skin
        jmp     wait_event
.rows:
        cmp     eax,309
        jae     .action
        cmp     ecx,294
        jb      .table
        cmp     eax,210
        jb      wait_event
        cmp     eax,236
        jae     .dtp
        sub     ecx,310
        mov     ebp,1
        cmp     ecx,80
        jb      set_gradient
        sub     ecx,90
        cmp     ecx,80
        jae     wait_event
        xor     ebp,ebp
        jmp     set_gradient
.dtp:
        cmp     eax,281
        jb      .files
        cmp     eax,303
        jae     wait_event
        cmp     ecx,418
        jb      apply_colors
        jmp     wait_event
.files:
        sub     eax,252
        cmp     eax,26
        jae     wait_event
        sub     ecx,294
        cmp     ecx,96
        jb      browse_colors
        sub     ecx,106
        cmp     ecx,96
        jb      save_colors_as
        jmp     wait_event
.table:
        sub     ecx,12
        cmp     ecx,266
        jae     wait_event
        sub     eax,70
        cmp     eax,230
        jae     wait_event
        mov     ebx,ecx
        xor     edx,edx
        mov     ecx,23
        div     ecx
        sub     ebx,6
        cmp     ebx,28
        jae     select_row
        mov     [selected],eax
        mov     dword [digits],0
        jmp     choose_rgb
.action:
        cmp     eax,337
        jae     wait_event
        sub     ecx,14
        cmp     ecx,128
        jb      apply
        sub     ecx,138
        cmp     ecx,144
        jb      save
        sub     ecx,154
        cmp     ecx,190
        jb      export
        jmp     wait_event

install:
        cmp     qword [palette],0
        je      .bad
        lea     rsi,[skin]
        mov     edx,[length]
        mov     edi,SYSTEM_SET_SKIN
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        ret
.bad:
        mov     eax,-1
        test    eax,eax
        ret
; Original direct color Apply (48.2 followed by 48.4) must not replace
; the current title bitmaps or the extension colors beyond the ten entries.
apply_colors:
        mov     rsi,[palette]
        test    rsi,rsi
        jz      invalid
        mov     edx,SC_BASE_SIZE
        mov     edi,SYSTEM_SET_COLORS
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,SC_BASE_SIZE
        jne     invalid
        mov     edi,SYSTEM_REFRESH_SCREEN
        mov     eax,SYS_SYSTEM
        syscall
        lea     rax,[colors_applied]
        jmp     report
apply:
        cmp     dword [length],0
        je      apply_colors
        call    install
        jnz     invalid
        lea     rax,[applied]
        jmp     report
set_gradient:
        call    read_style_ini
        cmp     rax,-3
        jne     .check
        xor     eax,eax
.check:
        test    rax,rax
        js      failed
        mov     ecx,eax
        lea     rdi,[ini]
        lea     rsi,[style]
        lea     rdx,[gradient_key]
        lea     r8,[gradient_values]
        lea     r8,[r8+rbp*2]
        mov     r9d,STYLE_INI_CAP
        call    ini_store
        test    eax,eax
        js      failed
        mov     r10d,eax
        mov     rsi,[style_path]
        lea     rdx,[ini]
        call    write
        js      failed
        mov     edi,SYSTEM_SET_BUTTON_STYLE
        mov     esi,ebp
        mov     eax,SYS_SYSTEM
        syscall
        lea     rbx,[style_saved]
        jmp     save_status
save:
        cmp     dword [length],0
        jne     .install
        lea     rax,[need_skin]
        jmp     report
.install:
        call    install
        jnz     invalid
        call    read_style_ini
        cmp     rax,-3
        jne     .check
        xor     eax,eax
.check:
        test    rax,rax
        js      failed
        mov     ebp,eax
        cmp     byte [changed],0
        jne     .custom
        ; A previously saved absolute path can be reused directly.
        mov     rbx,[source]
        cmp     byte [rbx],'/'
        jne     .custom
        mov     rdi,rbx
        mov     ecx,INI_VALUE_BYTES
        xor     eax,eax
        repne   scasb
        je      .config
.custom:
        lea     rbx,[custom]
        lea     rax,[original_ini]
        lea     rdx,[original_custom]
        cmp     [style_path],rax
        cmove   rbx,rdx
.config:
        mov     ecx,ebp
        lea     rdi,[ini]
        lea     rsi,[style]
        lea     rdx,[key]
        mov     r8,rbx
        mov     r9d,STYLE_INI_CAP
        call    ini_store
        test    eax,eax
        js      failed
        mov     ebp,eax
        lea     rax,[custom]
        cmp     rbx,rax
        je      .write_skin
        lea     rax,[original_custom]
        cmp     rbx,rax
        jne     .write_ini
.write_skin:
        mov     rsi,rbx
        lea     rdx,[skin]
        mov     r10d,[length]
        call    write
        js      failed
.write_ini:
        mov     r10d,ebp
        mov     rsi,[style_path]
        lea     rdx,[ini]
        call    write
        js      failed
        mov     [source],rbx
        mov     byte [changed],0
        lea     rbx,[saved]
save_status:
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_DISK_INFO
        lea     rsi,[disk_info]
        xor     edx,edx
        syscall
        test    rax,rax
        js      .unknown
        cmp     [disk_info+DISK_TRANSPORT],DISK_TRANSPORT_RAMDISK
        mov     rax,rbx
        lea     rdx,[volatile_save]
        cmove   rax,rdx
        jmp     report
.unknown:
        lea     rax,[written]
        jmp     report
export:
        mov     rdx,[palette]
        test    rdx,rdx
        jz      invalid
        lea     rsi,[dtp]
        lea     rbx,[exported]
        lea     rax,[original_ini]
        cmp     [style_path],rax
        jne     .write
        lea     rsi,[original_dtp]
        lea     rbx,[original_exported]
.write:
        mov     r10d,SC_BASE_SIZE
        call    write
        js      failed
        mov     rax,rbx
        jmp     report
write:
        mov     eax,11
        mov     edi,MUTATE_WRITE_FILE
        syscall
        test    rax,rax
        ret
failed:
        lea     rax,[error]
        jmp     report
quit:
        mov     rsi,[dialog_pid]
        test    rsi,rsi
        jz      .exit
        mov     edi,SYSTEM_TERMINATE
        mov     eax,SYS_SYSTEM
        syscall
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall

include 'preview.inc'

caption db 'Skin Config'
.end:
empty_path db 0
open_label db 'Open SKN F4',0
load_dtp_label db 'Load DTP F5',0
save_dtp_label db 'Save DTP F6',0
apply_dtp_label db 'Apply DTP F8',0
pick_hint db 'F7 Color',0
choose db 'Choose a skin',0
stock_name db 'Shkvorka',0
alt_name db 'AreaSq',0
preview db 'Preview',0
sample db 'Window text',0
button db 'Button',0
apply_label db 'Apply  Enter',0
save_label db 'Save boot  F2',0
export_label db 'Export colors  F3',0
hint db 'Select a row and type six hex digits (RRGGBB).',0
applied db 'Applied for this session.',0
colors_applied db 'Colors applied. Window skin unchanged.',0
need_skin db 'Open a skin before saving boot settings.',0
saved db 'Skin saved for next boot.',0
volatile_save db 'Saved to RAM disk only. Changes are lost at shutdown.',0
written db 'Skin settings written.',0
exported db 'Colors exported to /SETTINGS/COLORS.DTP',0
bad db 'Cannot load skin. Choose another file.',0
error db 'Could not save the settings.',0
shkvorka db '/SYS/DEFAULT.SKN',0
areasq db '/KOLIBRIOS/RES/SKINS/AREASQ.SKN',0
custom db '/SETTINGS/CUSTOM.SKN',0
dtp db '/SETTINGS/COLORS.DTP',0
original_custom db '/SYS/SETTINGS/CUSTOM.SKN',0
original_dtp db '/SYS/SETTINGS/COLORS.DTP',0
original_exported db 'Colors exported to /SYS/SETTINGS/COLORS.DTP',0
gradient_key db 'buttons_gradient',0
gradient_values db '0',0,'1',0
gradient_label db '3D',0
flat_label db 'Flat',0
style_saved db 'Button style saved.',0
style db 'style',0
key db 'skin',0
alphabet db '0123456789ABCDEF'
names dq frame_name,grab,dark,light,title_ink,paper,button,button_ink,text,graph
frame_name db 'Frame',0
grab db 'Grab',0
dark db 'Work dark',0
light db 'Work light',0
title_ink db 'Title text',0
paper db 'Window',0
button_ink db 'Button text',0
text db 'Window text',0
graph db 'Window graph',0
