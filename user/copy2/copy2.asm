; SYSTREE FILE COPIER, version 1.2 by Ivan Poddubny and Mario79 (GPL).
; Native port of programs/other/outdated/copy2/copy2.asm. Retain the two
; path fields and English labels; use the filesystem's staged copy operation.
TEXT_UNICODE_UTF8 = 1
LINE_EDIT_UTF8 = 1
WINDOW_CLIENT_WIDTH = 415
WINDOW_CLIENT_HEIGHT = 88
DEMO_X = 160
DEMO_Y = 160
include '../common/rgb-demo.inc'
include '../common/process.inc'
include '../common/file-write.inc'
include '../common/clipboard.inc'

SYS_MUTATE = 11
MUTATE_COPY_NEW = 4
COLUMNS = 35

virtual at RGB_DATA_END
source rb PROCESS_PATH_BYTES
target rb PROCESS_PATH_BYTES
active rq 1
status rq 1
confirm rb 1
ctrl rb 1
input_len rd 1
cursor rd 1
first_col rd 1
select_all rb 1
view rb COLUMNS*4+1
paste_buffer rb COMMAND_PASTE_BYTES
paste_scratch rb COMMAND_PASTE_BYTES
end virtual

main:
        set_native_caption title
        lea     rsi,[source]
.focus:
        mov     [active],rsi
        call    field_from_string
        mov     byte [select_all],0
        mov     qword [status],0
.red:
        call    draw_window
        call    present_canvas
.still:
        mov     edi, EVENT_KEY or EVENT_POINTER
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax,eax
        js      quit
        test    eax,EVENT_POINTER
        jnz     .button
        mov     eax,SYS_READ_KEY
        syscall
        mov     ecx,edx
        and     ecx,0x7f
        cmp     ecx,0x1d
        jne     .key
        test    dl,0x80
        setz    [ctrl]
        jmp     .still
.key:
        test    dl,0x80
        jnz     .still
        cmp     byte [confirm],0
        je      .normal
        cmp     dl,0x15                 ; explicit Y, never auto-repeat Enter
        je      .replace
        cmp     dl,0x31
        je      .cancel
        cmp     dl,1
        je      .cancel
        jmp     .still
.normal:
        cmp     dl,1
        je      quit
        cmp     dl,0x3f                 ; F5
        je      .copy
        cmp     dl,0x0f
        je      .tab
        cmp     dl,0x1c
        jne     .edit
        lea     rsi,[target]
        cmp     [active],rsi
        je      .copy
        jmp     .focus
.tab:
        lea     rsi,[source]
        cmp     [active],rsi
        jne     .focus
        lea     rsi,[target]
        jmp     .focus
.edit:
        mov     rdi,[active]
        mov     r9d,PROCESS_PATH_BYTES-1
        mov     qword [status],0
        cmp     byte [ctrl],0
        je      .type
        cmp     dl,0x1e                 ; Ctrl+A
        je      .select
        cmp     dl,0x2f                 ; Ctrl+V
        jne     .still
        call    paste_line
        test    eax,eax
        jns     .red
        lea     rax,[bad_paste]
        jmp     .message
.select:
        mov     byte [select_all],1
        jmp     .red
.type:
        cmp     dl,0x53
        jne     .insert
        cmp     byte [select_all],0
        je      .insert
        mov     al,8
        mov     dl,0x0e
.insert:
        call    line_edit_key
        jmp     .red
.button:
        mov     eax,SYS_POLL
        mov     edi,POLL_CLIENT
        syscall
        test    edx,POLL_PRESS
        jz      .still
        movzx   ecx,ax
        shr     eax,16
        cmp     eax,51
        jae     .action
        cmp     byte [confirm],0
        jne     .cancel
        sub     ecx,105
        cmp     ecx,290
        jae     .still
        sub     eax,9
        cmp     eax,18
        jb      .source
        sub     eax,21
        cmp     eax,18
        jae     .still
        lea     rsi,[target]
        jmp     .focus
.source:
        lea     rsi,[source]
        jmp     .focus
.action:
        cmp     eax,67
        jae     .still
        sub     ecx,20
        cmp     ecx,375
        jae     .still
        cmp     byte [confirm],0
        je      .copy
        cmp     ecx,185
        jb      .cancel
        cmp     ecx,190
        jb      .still
.replace:
        mov     edi,MUTATE_COPY_REPLACE
        jmp     .transfer
.cancel:
        lea     rax,[cancelled]
        jmp     .message
.copy:
        lea     rax,[required]
        cmp     byte [source],'/'
        jne     .message
        cmp     byte [target],'/'
        jne     .message
        mov     edi,MUTATE_COPY_NEW
.transfer:
        ; Create first so collisions are detected by the filesystem,
        ; including case-insensitive FAT names. Only retry on confirmation.
        lea     rsi,[source]
        lea     rdx,[target]
        mov     eax,SYS_MUTATE
        syscall
        cmp     rax,-4
        jne     .result
        cmp     byte [confirm],0
        je      .ask
        lea     rax,[invalid]
        jmp     .message
.ask:
        mov     byte [confirm],1
        lea     rax,[exists]
        mov     [status],rax
        jmp     .red
.result:
        neg     rax
        cmp     rax,13
        jbe     .index
        mov     eax,9
.index:
        lea     rdx,[errors]
        mov     rax,[rdx+rax*8]
.message:
        mov     [status],rax
        mov     byte [confirm],0
        jmp     .red

macro label6 x,y,txt
        lea     r8,[frame+y*STRIDE+x*4]
        lea     rsi,[txt]
        call    draw_text6
end macro

draw_window:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xdddddd
        xor     ebx,ebx
        label6 25,14,src_label
        label6 25,35,dst_label
        lea     r12,[source]
        mov     r13d,9
        call    print_text
        lea     r12,[target]
        mov     r13d,30
        call    print_text
        xor     ebx,ebx
        cmp     byte [confirm],0
        jne     .confirm
        canvas_box 20,51,375,16,0xcccccc
        label6 139,55,copy_label
        jmp     .status
.confirm:
        canvas_box 20,51,185,16,0xcccccc
        canvas_box 210,51,185,16,0xcccccc
        label6 82,55,no_label
        label6 266,55,yes_label
.status:
        mov     rsi,[status]
        test    rsi,rsi
        jnz     .result
        label6 20,73,hint
        ret
.result:
        mov     ebx,0xbb0000
        lea     rax,[success]
        cmp     rsi,rax
        jne     .draw
        mov     ebx,0x006633
.draw:
        lea     r8,[frame+73*STRIDE+20*4]
        jmp     draw_text6

; R12 is a path, R13D the row. Keep the caret in view without splitting
; UTF-8 scalars. Inactive rows display the filename end of a long path.
print_text:
        mov     eax,0xebebeb
        cmp     [active],r12
        jne     .box
        mov     eax,0xf2f2f2
        cmp     byte [select_all],0
        je      .box
        mov     eax,0xb1d2ee
.box:
        canvas_box 105,r13d,290,18,eax
        mov     ecx,[cursor]
        cmp     [active],r12
        je      .back
        xor     ecx,ecx
.length:
        cmp     byte [r12+rcx],0
        je      .back
        inc     ecx
        jmp     .length
.back:
        mov     rdi,r12
        xor     r14d,r14d
.prev:
        test    ecx,ecx
        jz      .start
        call    line_previous
        inc     r14d
        cmp     r14d,COLUMNS
        jb      .prev
.start:
        lea     rsi,[r12+rcx]
        mov     r15d,COLUMNS
.next:
        cmp     byte [rdi+rcx],0
        je      .display
        call    line_next
        dec     r15d
        jnz     .next
.display:
        add     rcx,rdi
        sub     rcx,rsi
        lea     rdi,[view]
        rep movsb
        mov     byte [rdi],0
        lea     esi,[r13+1]
        canvas_text 109,esi,0,view
        cmp     [active],r12
        jne     .done
        cmp     byte [select_all],0
        jne     .done
        lea     edi,[109+r14*8]
        lea     esi,[r13+1]
        canvas_box edi,esi,1,16,0x202020
.done:
        ret

title db 'SYSTREE FILE COPIER'
.end:
src_label db 'SOURCE:',0
dst_label db 'DESTINATION:',0
copy_label db 'COPY SOURCE -> DESTINATION',0
yes_label db 'Replace (Y)',0
no_label db 'Cancel (N)',0
hint db 'Tab: switch    Ctrl+V: paste    F5: copy    Esc: close',0
errors dq success,invalid,no_space,missing,exists,protected_file,unsupported
       dq not_ready,busy,io_error,too_long,invalid,busy,loop_error
success db 'Success!',0
required db 'Enter absolute source and destination paths.',0
exists db 'Destination exists. Replace the file?',0
cancelled db 'Cancelled. Destination unchanged.',0
bad_paste db 'Paste a single line of text that fits the path.',0
invalid db 'Invalid file path or source and destination are the same.',0
no_space db 'Not enough free space or memory.',0
missing db 'Source file or destination directory not found.',0
protected_file db 'Read-only or protected destination.',0
unsupported db 'Unsupported file system or file type.',0
not_ready db 'Drive not ready.',0
busy db 'File or drive is busy.',0
io_error db 'File copy failed.',0
too_long db 'Path or file is too large.',0
loop_error db 'Too many symbolic links.',0

include '../common/text6.inc'
include '../common/line-edit.inc'
include '../common/line-paste.inc'
include '../common/clipboard-snapshot.inc'
include '../common/clipboard-text.inc'
include '../common/utf8.inc'
font6 file '../../kernel/desktop/assets/classic-font.raw'
