; Native Dictionary ENG -> RUS from programs/other/outdated/dictionary.
; dictionary.wrd is the original CP866 assembly source, including the
; initial and final CRLF. Preserve its word order and all translations.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
WINDOW_CLIENT_WIDTH = 500
WINDOW_CLIENT_HEIGHT = 200-24
Lines = 16
WORD_LIMIT = 40
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/clipboard.inc'

dict:
include 'dictionary.wrd'
SizeDict = $
virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
field rb WORD_LIMIT+1
query rb WORD_LIMIT+1
input_len rd 1
cursor rd 1
first_col rd 1
field_column rd 1
select_all db ?
control_down db ?
name_view rb WORD_LIMIT+1
paste_buffer rb COMMAND_PASTE_BYTES
paste_scratch rb COMMAND_PASTE_BYTES
message rq 1
exact rq 1
top rd 1
count rd 1
first_y rd 1
scratch rb 82
; A nonempty record contains at least one letter, a space and CRLF.
matches rq (SizeDict-dict) shr 2
assert $ <= 0x1007ef000
end virtual

start:
        cld
        mov     rsi,rdi
        lea     rdi,[field]
        mov     ecx,WORD_LIMIT
        call    copy_bounded_text
        lea     rsi,[field]
        call    field_from_string
        set_native_caption title
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,524 or (540 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      quit
lookup:
        call    Perevod
redraw:
        call    draw_window
wait_input:
        mov     edi,EVENT_KEY or EVENT_POINTER or EVENT_REDRAW
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_REDRAW
        jnz     redraw
        test    eax,EVENT_POINTER
        jnz     click
        test    eax,EVENT_KEY
        jz      wait_input
        mov     eax,SYS_READ_KEY
        syscall
        mov     ecx,edx
        and     ecx,127
        cmp     ecx,0x1d
        jne     .normal
        test    dl,0x80
        setz    [control_down]
        jmp     wait_input
.normal:
        test    dl,0x80
        jnz     wait_input
        cmp     dl,1
        je      quit
        cmp     dl,0x49
        je      page_up
        cmp     dl,0x51
        je      page_down
        cmp     dl,0x48
        je      scroll_up
        cmp     dl,0x50
        je      scroll_down
        cmp     al,13
        je      choose_first
        cmp     al,9
        je      choose_first
        mov     qword [message],0
        lea     rdi,[field]
        mov     r9d,WORD_LIMIT
        call    http_field_key
        jmp     lookup
page_up:
        mov     ecx,Lines
        jmp     up
scroll_up:
        mov     ecx,1
up:
        sub     [top],ecx
        jnc     redraw
        mov     dword [top],0
        jmp     redraw
page_down:
        mov     ecx,Lines
        jmp     down
scroll_down:
        mov     ecx,1
down:
        add     ecx,[top]
        cmp     ecx,[count]
        jae     wait_input
        mov     [top],ecx
        jmp     redraw
click:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      wait_input
        movzx   ecx,ax
        shr     eax,16
        cmp     eax,20
        jae     .row
        cmp     ecx,355
        jae     wait_input
        lea     eax,[rcx-8]
        test    eax,eax
        jns     .column
        xor     eax,eax
.column:
        xor     edx,edx
        mov     ecx,6
        div     ecx
        cmp     eax,[input_len]
        cmova   eax,[input_len]
        mov     [cursor],eax
        mov     byte [select_all],0
        jmp     redraw
.row:
        sub     eax,[first_y]
        shr     eax,3
        cmp     eax,Lines
        jae     wait_input
        jmp     choose
choose_first:
        xor     eax,eax
choose:
        add     eax,[top]
        cmp     eax,[count]
        jae     wait_input
        lea     rsi,[matches]
        mov     rsi,[rsi+rax*8]
        lea     rdi,[field]
        mov     ecx,WORD_LIMIT
.copy:
        lodsb
        cmp     al,' '
        je      .done
        stosb
        loop    .copy
.done:
        mov     byte [rdi],0
        lea     rsi,[field]
        call    field_from_string
        jmp     lookup
quit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

; Combine Perevod's exact match and NextPerev's prefix search into one
; bounded walk. Keep the first exact translation out of the suggestion list.
Perevod:
        xor     eax,eax
        mov     [count],eax
        mov     [top],eax
        mov     [exact],rax
        mov     ecx,[input_len]
        test    ecx,ecx
        jz      .done
        lea     rsi,[field]
        lea     rdi,[query]
.lower:
        lodsb
        cmp     al,'A'
        jb      .keep
        cmp     al,'Z'
        ja      .keep
        add     al,32
.keep:
        stosb
        loop    .lower
        lea     rdi,[dict+2]
        lea     r8,[SizeDict]
        lea     r9,[matches]
.next_word:
        cmp     rdi,r8
        jae     .done
        mov     r10,rdi
        mov     ecx,[input_len]
        mov     rax,r8
        sub     rax,rdi
        cmp     rax,rcx
        jbe     .done
        lea     rsi,[query]
        repe cmpsb
        jne     .skip
        cmp     byte [rdi],' '
        jne     .suggest
        cmp     qword [exact],0
        jne     .skip
        call    skip_spaces
        mov     [exact],rdi
        jmp     .skip
.suggest:
        mov     [r9],r10
        add     r9,8
        inc     dword [count]
.skip:
        mov     rdi,r10
        mov     rcx,r8
        sub     rcx,rdi
        mov     al,10
        repne scasb
        jmp     .next_word
.done:
        ret
skip_spaces:
        cmp     byte [rdi],' '
        jne     .done
        inc     rdi
        jmp     skip_spaces
.done:
        ret

include 'draw.inc'
include '../common/canvas.inc'
include '../common/text6.inc'
include '../common/fileio.inc'
include '../common/line-edit.inc'
include '../common/http-fields.inc'
include '../common/line-paste.inc'
include '../common/clipboard-snapshot.inc'
include '../common/clipboard-text.inc'
include '../common/utf8.inc'
title db 'Dictionary ENG -> RUS'
.end:
font6 file '../../kernel/desktop/assets/classic-font.raw'
