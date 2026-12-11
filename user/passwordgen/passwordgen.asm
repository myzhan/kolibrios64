; Native port of PasswordGen v0.2 by Rustem Gimadutdinov (rgimad), GPLv2.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 400
WINDOW_CLIENT_HEIGHT = 180
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/clipboard.inc'

MAX_PASSWORD = 253
RESULT_COLUMNS = 24
LENGTH_X = 150
LENGTH_Y = 34
RESULT_X = 170
RESULT_Y = 102
INK = 0x202020
CONTROL = 0xD8DCE3
PAPER = 0xF0F0F0
FOCUS = 0x376493

virtual at 0x100600000
frame       rd CLIENT_W*CLIENT_H
message     rq 1
input_len   rd 1
cursor      rd 1
first_col   rd 1
select_all  db 1
control_key db 1
active      db 1
classes     db 1
has_random  db 1
length_text rb 4
password    rb MAX_PASSWORD+1
alphabet    rb 71
visible     rb RESULT_COLUMNS+1
end virtual

start:
        cld
        mov     eax,1
        cpuid
        bt      ecx,30                 ; RDRAND
        setc    [has_random]
        mov     byte [classes],7
        mov     dword [length_text],'10'
        lea     rsi,[length_text]
        call    field_from_string
        set_native_caption caption
.paint:
        call    paint
.wait:
        mov     edi,EVENT_MASK
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_KEY
        jz      .pointer
        mov     eax,SYS_READ_KEY
        syscall
        test    edx,edx
        jz      .wait
        mov     ecx,edx
        and     ecx,0x7f
        cmp     ecx,0x1d
        jne     .pressed
        test    dl,0x80
        setz    [control_key]
        jmp     .wait
.pressed:
        test    dl,0x80
        jnz     .wait
        cmp     dl,1
        je      .exit
        cmp     dl,0x1c
        je      .generate
        cmp     dl,0x0f
        je      .switch
        cmp     byte [control_key],0
        jne     .control
        lea     rdi,[password]
        mov     r9d,MAX_PASSWORD
        cmp     byte [active],1
        je      .edit
        lea     rdi,[length_text]
        mov     r9d,3
        cmp     al,32
        jb      .edit
        cmp     al,'0'
        jb      .wait
        cmp     al,'9'
        ja      .wait
.edit:
        call    line_edit_key
        jmp     .paint
.control:
        cmp     dl,0x2e
        je      .copy
        cmp     dl,0x1e
        jne     .wait
        mov     byte [select_all],1
        jmp     .paint
.switch:
        xor     byte [active],1
.focus:
        lea     rsi,[length_text]
        cmp     byte [active],0
        je      .select
        lea     rsi,[password]
.select:
        call    field_from_string
        jmp     .paint
.pointer:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      .wait
        movzx   ebx,ax
        shr     eax,16
        cmp     eax,LENGTH_Y
        jb      .wait
        cmp     eax,LENGTH_Y+24
        jb      .length_click
        sub     eax,68
        cmp     eax,17
        jb      .toggle
        cmp     eax,RESULT_Y-68
        jb      .wait
        cmp     eax,RESULT_Y+24-68
        jb      .result_click
        sub     eax,136-68
        cmp     eax,28
        jae     .wait
        cmp     ebx,170
        jb      .wait
        cmp     ebx,270
        jb      .generate
        sub     ebx,310
        cmp     ebx,60
        jb      .copy
        jmp     .wait
.length_click:
        sub     ebx,LENGTH_X
        cmp     ebx,70
        jae     .wait
        mov     byte [active],0
        jmp     .focus
.result_click:
        sub     ebx,RESULT_X
        cmp     ebx,200
        jae     .wait
        mov     byte [active],1
        jmp     .focus
.toggle:
        sub     ebx,110
        cmp     ebx,60*4+40
        jae     .wait
        mov     eax,ebx
        xor     edx,edx
        mov     ecx,60
        div     ecx
        cmp     eax,3
        jbe     .toggle_bit
        mov     eax,3                   ; the longer symbol label spans two cells
.toggle_bit:
        mov     ecx,eax
        mov     eax,1
        shl     eax,cl
        xor     [classes],al
        jmp     .paint
.generate:
        call    generate
        jmp     .paint
.copy:
        cmp     byte [password],0
        je      .wait
        lea     rsi,[password]
        mov     rdi,rsi
        mov     ecx,MAX_PASSWORD+1
        xor     eax,eax
        repne scasb
        lea     rdx,[rdi-1]
        sub     rdx,rsi
        mov     edi,SYSTEM_CLIP_PUSH
        mov     r10d,CLIPBOARD_TEXT
        mov     eax,SYS_SYSTEM
        syscall
        lea     rdx,[copied]
        lea     rcx,[copy_failed]
        test    rax,rax
        cmovs   rdx,rcx
        mov     [message],rdx
        jmp     .paint
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

; Only publish a completed result. Reject the short residue interval before
; reducing a 32-bit sample to an alphabet index.
generate:
        lea     r12,[bad_length]
        xor     ebx,ebx
        lea     rsi,[length_text]
.digit:
        movzx   eax,byte [rsi]
        inc     rsi
        test    eax,eax
        jz      .length_ready
        sub     eax,'0'
        imul    ebx,10
        add     ebx,eax
        jmp     .digit
.length_ready:
        lea     eax,[rbx-1]
        cmp     eax,MAX_PASSWORD-1
        ja      .report
        lea     r12,[no_classes]
        cmp     byte [classes],0
        je      .report
        lea     r12,[no_random]
        cmp     byte [has_random],0
        je      .report
        lea     rdi,[alphabet]
        lea     r10,[charsets]
        xor     r8d,r8d
.class:
        mov     rsi,[r10]
        mov     ecx,[r10+8]
        movzx   eax,byte [classes]
        bt      eax,r8d
        jnc     .next
        rep movsb
.next:
        add     r10,16
        inc     r8d
        cmp     r8d,4
        jb      .class
        lea     rsi,[alphabet]
        mov     r8,rdi
        sub     r8,rsi
        mov     eax,r8d
        neg     eax
        xor     edx,edx
        div     r8d
        mov     r11d,edx
        lea     rdi,[password]
.sample:
        mov     ecx,10
.retry:
        rdrand  eax
        jnc     .retry_next
        cmp     eax,r11d
        jae     .accept
.retry_next:
        dec     ecx
        jnz     .retry
        lea     rdi,[password]
        xor     eax,eax
        mov     ecx,MAX_PASSWORD+1
        rep stosb
        jmp     .refresh_field
.accept:
        xor     edx,edx
        div     r8d
        mov     al,[rsi+rdx]
        stosb
        dec     ebx
        jnz     .sample
        mov     byte [rdi],0
        xor     r12d,r12d
.refresh_field:
        cmp     byte [active],1
        jne     .report
        lea     rsi,[password]
        call    field_from_string
        mov     dword [cursor],0
        mov     byte [select_all],0
.report:
        mov     [message],r12
        ret

paint:
        canvas_box 0,0,CLIENT_W,CLIENT_H,PAPER
        canvas_text 15,39,INK,length_label
        canvas_text 15,68,INK,class_label
        canvas_text 15,107,INK,output_label
        canvas_box LENGTH_X,LENGTH_Y,70,24,CONTROL
        canvas_box RESULT_X,RESULT_Y,200,24,CONTROL
        canvas_text LENGTH_X+4,LENGTH_Y+5,INK,length_text
        xor     r12d,r12d
.checkbox:
        imul    ebx,r12d,60
        add     ebx,110
        canvas_box ebx,68,15,15,FOCUS
        lea     edi,[ebx+1]
        canvas_box edi,69,13,13,0xFFFFFF
        movzx   eax,byte [classes]
        bt      eax,r12d
        jnc     .label
        lea     edi,[ebx+3]
        canvas_box edi,71,9,9,FOCUS
.label:
        lea     edi,[ebx+21]
        lea     rcx,[class_labels]
        mov     rcx,[rcx+r12*8]
        mov     esi,68
        mov     edx,INK
        call    draw_text
        inc     r12d
        cmp     r12d,4
        jb      .checkbox
        lea     rsi,[password]
        xor     ebx,ebx
        cmp     byte [active],1
        jne     .preview
        mov     ebx,[cursor]
        sub     ebx,RESULT_COLUMNS-1
        jbe     .first
        add     rsi,rbx
        jmp     .preview
.first:
        xor     ebx,ebx
.preview:
        lea     rdi,[visible]
        mov     ecx,RESULT_COLUMNS
        call    copy_bounded_text
        canvas_text RESULT_X+4,RESULT_Y+5,INK,visible
        mov     edi,[cursor]
        cmp     byte [active],1
        jne     .length_caret
        sub     edi,ebx
        lea     edi,[edi*8+RESULT_X+4]
        canvas_box edi,RESULT_Y+21,7,2,FOCUS
        jmp     .buttons
.length_caret:
        lea     edi,[edi*8+LENGTH_X+4]
        canvas_box edi,LENGTH_Y+21,7,2,FOCUS
.buttons:
        canvas_box 170,136,100,28,CONTROL
        canvas_box 310,136,60,28,CONTROL
        canvas_text 182,142,INK,generate_label
        canvas_text 324,142,INK,copy_label
        mov     rcx,[message]
        test    rcx,rcx
        jz      .present
        mov     edi,15
        mov     esi,164
        mov     edx,INK
        call    draw_text
.present:
        jmp     present_canvas

caption db 'PasswordGen v0.2'
.end:
length_label db 'Password length:',0
class_label db 'Characters:',0
output_label db 'Generated password:',0
generate_label db 'Generate!',0
copy_label db 'Copy',0
bad_length db 'Enter a length from 1 to 253.',0
no_classes db 'Choose at least one character set.',0
no_random db 'CPU random source unavailable.',0
copied db 'Copied to clipboard.',0
copy_failed db 'Could not copy to clipboard.',0
lower db 'abcdefghijklmnopqrstuvwxyz'
upper db 'ABCDEFGHIJKLMNOPQRSTUVWXYZ'
digits db '0123456789'
symbols db '!@#$%^&*_'
charsets dq lower,26,upper,26,digits,10,symbols,9
lower_label db 'a-z',0
upper_label db 'A-Z',0
digit_label db '0-9',0
symbol_label db '!@#$%^&*_',0
class_labels dq lower_label,upper_label,digit_label,symbol_label

include '../common/line-edit.inc'
include '../common/fileio.inc'
include '../common/canvas.inc'
