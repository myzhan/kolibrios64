; Port of programs/other/outdated/slovarik/SLOVARIK.ASM.
; Keep its CP866 dictionaries, 52-column fields, prefix lookup and dialog
; coordinates. Read both original CP866 and native UTF-8 INI paths.
WINDOW_CLIENT_WIDTH = 400
WINDOW_CLIENT_HEIGHT = 146
DEMO_X = 30
DEMO_Y = 30
include '../common/rgb-demo.inc'
include '../common/console.inc'
include '../common/process.inc'
include '../common/file-write.inc'
include '../common/file-path.inc'
include '../common/keyboard-layout.inc'
COLUMNS = 52
SYS_MUTATE = 11
SYS_READ = 5
SYS_SEEK = 7
FILE_DIALOG_LONG = 1
FILE_DIALOG_FILTERED = 1

virtual at RGB_DATA_END
dict_block rq 1
dictionary rq 1
dict_end rq 1
path rb PROCESS_PATH_BYTES
dialog_pid rq 1
dialog_reader rq 1
dialog_arg rb 64
dialog_path rb PROCESS_PATH_BYTES
inputbox rb COLUMNS+1
inputboxlen rd 1
inputboxpressed rb 1
variants rb COLUMNS+1
tr_word rb COLUMNS+1
trscript_word rb COLUMNS+1
fields_end:
end virtual

main:
        set_native_caption win_header
        call    load_ini
        call    load_dict.encoded
        jc      message
win_redraw:
        call    draw_window
        call    present_canvas
still:
        mov     edi,EVENT_POINTER or EVENT_KEY or EVENT_REDRAW
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,eax
        js      quit
        test    eax,EVENT_POINTER
        jnz     button_pressed
        test    eax,EVENT_KEY
        jz      win_redraw
key_pressed:
        mov     edi,SYSTEM_READ_KEY_TEXT
        mov     eax,SYS_SYSTEM
        syscall
        test    dl,0x80
        jnz     still
        cmp     dl,1
        je      clear_all_2
        cmp     dl,0x1c
        je      translate_now
        cmp     dl,0x3c
        je      change_dict
        cmp     dl,0x3d
        je      .english
        cmp     dl,0x3e
        je      .russian
        cmp     byte [inputboxpressed],1
        jne     still
        mov     ecx,[inputboxlen]
        lea     rdi,[inputbox]
        cmp     dl,0x0e
        jne     .not_backspace
        test    ecx,ecx
        jz      still
        dec     ecx
        jmp     .end
.not_backspace:
        cmp     ecx,COLUMNS
        jae     still
        cmp     eax,32
        jb      still
        cmp     eax,126
        jbe     .append
        ; Translate Unicode from the active layout, including Ё/ё.
        cmp     eax,0x401
        je      .yo
        cmp     eax,0x451
        je      .yo_lower
        sub     eax,0x410
        cmp     eax,63
        ja      still
        add     eax,128
        cmp     eax,176
        jb      .append
        add     eax,48
        jmp     .append
.yo:
        mov     al,240
        jmp     .append
.yo_lower:
        mov     al,241
.append:
        mov     [rdi+rcx],al
        inc     ecx
.end:
        mov     byte [rdi+rcx],0
        mov     [inputboxlen],ecx
        jmp     win_redraw
.english:
        lea     rsi,[default_dict_path]
        jmp     open_ok
.russian:
        lea     rsi,[russian_dict_path]
        jmp     open_ok

button_pressed:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      still
        movzx   ecx,ax
        shr     eax,16
        cmp     eax,111
        jb      .input
        cmp     eax,131
        jae     still
        sub     ecx,10
        cmp     ecx,50
        jb      change_dict
        sub     ecx,115
        cmp     ecx,150
        jb      translate_now
        jmp     still
.input:
        sub     ecx,68
        cmp     ecx,320
        jae     still
        sub     eax,14
        cmp     eax,14
        jae     still
        mov     byte [inputboxpressed],1
        jmp     win_redraw

clear_all_2:
        call    clear_all_in_1
        jmp     win_redraw
clear_all_in_1:
        lea     rdi,[inputbox]
        mov     ecx,fields_end-inputbox
        xor     eax,eax
        rep stosb
        mov     byte [inputboxpressed],1
        ret
clear_results:
        lea     rdi,[variants]
        mov     ecx,fields_end-variants
        xor     eax,eax
        rep stosb
        ret
translate_now:
        call    clear_results
        lea     rsi,[errNothingEntered]
        cmp     dword [inputboxlen],0
        je      message
        lea     rsi,[errDictNotFound]
        cmp     qword [dictionary],0
        je      message
        mov     byte [inputboxpressed],0
        call    search
        jnc     win_redraw
        lea     rsi,[tr_not_found_text]
message:
        lea     rdi,[tr_word]
.copy:
        lodsb
        stosb
        test    al,al
        jnz     .copy
        jmp     win_redraw

; Original first-prefix search, bounded to each record. The database
; contains out-of-order entries, so do not assume lexical sorting. Accept
; CRLF and LF, a final line without LF and a missing transcription column.
search:
        mov     r8,[dictionary]
        mov     r9,[dict_end]
        lea     r10,[uppercase]
        lea     r11,[inputbox]
.next:
        cmp     r8,r9
        jae     .missing
        mov     rdi,r8
        mov     rcx,r9
        sub     rcx,rdi
        mov     al,10
        repne scasb
        mov     r12,r8
        mov     r8,rdi
        jne     .end
        dec     rdi
.end:
        cmp     rdi,r12
        jbe     .next
        cmp     byte [rdi-1],13
        jne     .record
        dec     rdi
.record:
        mov     r13,rdi
        mov     rcx,r13
        sub     rcx,r12
        jz      .next
        mov     rdi,r12
        mov     al,'|'
        repne scasb
        jne     .next
        mov     r14,rdi
        mov     rax,rdi
        sub     rax,r12
        dec     eax
        cmp     eax,[inputboxlen]
        jb      .next
        xor     esi,esi
.news2:
        movzx   eax,byte [r11+rsi]
        movzx   ebx,byte [r12+rsi]
        mov     al,[r10+rax]
        cmp     al,[r10+rbx]
        jne     .next
        inc     esi
        cmp     esi,[inputboxlen]
        jb      .news2
        lea     rdx,[r14-1]
        lea     rdi,[variants]
        mov     rsi,r12
        call    copy_field
        mov     rdi,r14
        mov     rcx,r13
        sub     rcx,r14
        jz      .translation
        mov     al,'|'
        repne scasb
        jne     .translation
        mov     rsi,r14
        mov     r14,rdi
        lea     rdx,[rdi-1]
        lea     rdi,[trscript_word]
        call    copy_field
.translation:
        mov     rsi,r14
        mov     rdx,r13
        lea     rdi,[tr_word]
        call    copy_field
        clc
        ret
.missing:
        stc
        ret

copy_field:
        mov     rcx,rdx
        sub     rcx,rsi
        mov     eax,COLUMNS
        cmp     rcx,rax
        cmova   rcx,rax
        rep movsb
        mov     byte [rdi],0
        ret

change_dict:
        call    open_file_dialog
        test    rax,rax
        js      open_err
        xor     ebx,ebx
.poll:
        call    poll_file_dialog
        or      ebx,eax
        cmp     qword [dialog_pid],0
        je      .done
        xor     edi,edi
        mov     esi,2
        mov     eax,SYS_WAIT_EVENT
        syscall
        jmp     .poll
.done:
        test    ebx,ebx
        jz      win_redraw
        lea     rsi,[dialog_path]
open_ok:
        call    load_dict
        jc      message
        ; Save only a validated selection. A rejected or cancelled file
        ; leaves the previous dictionary and the on-disk setting intact.
        mov     edi,MUTATE_WRITE_FILE
        lea     rsi,[ini_path]
        lea     rdx,[path]
        mov     eax,SYS_MUTATE
        syscall
        test    rax,rax
        jns     win_redraw
        lea     rsi,[save_failed]
        jmp     message

; File path in RSI. Return its length in R10, excluding the NUL.
load_dict:
        mov     edx,FILE_PATH_UTF8
.encoded:
        push    rsi
        mov     edi,PROCESS_LOAD_FILE_ENCODED
        mov     eax,SYS_PROCESS
        syscall
        pop     rsi
        test    rax,rax
        js      .missing
        mov     r8,rax
        lea     r9,[rax+rdx]
        cmp     rdx,5
        jb      .invalid
        cmp     dword [r8],'DICT'
        jne     .invalid
        cmp     byte [r8+4],32
        ja      .invalid
        mov     rdi,r8
        mov     rcx,rdx
        mov     al,10
        repne scasb
        jne     .invalid
        cmp     rdi,r9
        jae     .invalid
        mov     rdx,rdi
        mov     rcx,r9
        sub     rcx,rdi
        mov     al,'|'
        repne scasb
        jne     .invalid
        mov     rdi,[dict_block]
        mov     [dict_block],r8
        mov     [dictionary],rdx
        mov     [dict_end],r9
        push    rsi
        mov     rsi,rdi
        call    release
        pop     rsi
        call    clear_all_in_1
        lea     rdi,[path]
        xor     r10d,r10d
.copy:
        lodsb
        stosb
        test    al,al
        jz      .done
        inc     r10d
        jmp     .copy
.done:
        clc
        ret
.invalid:
        mov     rsi,r8
        call    release
        call    clear_all_in_1
        lea     rsi,[errDictHeader]
        stc
        ret
.missing:
        call    clear_all_in_1
        lea     rsi,[errDictNotFound]
        stc
        ret
open_err:
        call    clear_all_in_1
        lea     rsi,[errDictNotFound]
        jmp     message

release:
        test    rsi,rsi
        jz      .done
        mov     edi,PROCESS_BLOCK_FREE
        mov     eax,SYS_PROCESS
        syscall
.done:
        ret
; Shipped /SYS files are read-only. Use the original SLOVARIK.INI
; as the default until the first dictionary choice creates a local file.
load_ini:
        lea     rsi,[ini_path]
        mov     edi,PROCESS_LOAD_FILE
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jns     .read
        lea     rsi,[factory_ini]
        mov     edi,PROCESS_LOAD_FILE
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        js      .default
.read:
        mov     r8,rax
        mov     rsi,rax
        lea     rdi,[dialog_path]
        cmp     rdx,PROCESS_PATH_BYTES
        jae     .invalid
        mov     rcx,rdx
.next:
        test    ecx,ecx
        jz      .end
        lodsb
        cmp     al,32
        jb      .end
        stosb
        dec     ecx
        jmp     .next
.end:
        mov     byte [rdi],0
        cmp     byte [dialog_path],'/'
        jne     .invalid
        ; New selections are saved as UTF-8. The original program
        ; stored a CP866 path, so explicitly decode non-UTF-8 entries.
        lea     rsi,[dialog_path]
        mov     rcx,rdi
        sub     rcx,rsi
        push    r8
        call    utf8_validate
        mov     ebx,FILE_PATH_UTF8
        test    eax,eax
        jz      .valid_utf8
        mov     ebx,FILE_PATH_CP866
.valid_utf8:
        pop     rsi
        call    release
        lea     rsi,[dialog_path]
        mov     edx,ebx
        ret
.invalid:
        mov     rsi,r8
        call    release
.default:
        lea     rsi,[default_dict_path]
        mov     edx,FILE_PATH_UTF8
        ret

include '../common/utf8.inc'

macro label6 x,y,label
        lea     rsi,[label]
        lea     r8,[frame+(x)*4+(y)*STRIDE]
        xor     ebx,ebx
        call    draw_text6
end macro
draw_window:
        canvas_box 0,0,400,146,0xcccccc
        label6 10,17,txtWord
        label6 10,43,txtVariants
        label6 10,67,txtTranslate
        label6 10,91,txtTranscript
        canvas_box 125,111,150,20,0xdddddd
        label6 168,118,txtTranslatenow
        canvas_box 10,111,50,20,0xdddddd
        label6 14,118,txtChangeDict
        canvas_box 68,14,320,14,0xffffff
        label6 70,16,inputbox
        cmp     byte [inputboxpressed],0
        je      .results
        imul    edi,[inputboxlen],6
        add     edi,69
        canvas_box edi,16,1,10,0xff
.results:
        canvas_box 68,41,320,14,0xeeeeee
        label6 70,43,variants
        canvas_box 68,65,320,14,0xeeeeee
        label6 70,67,tr_word
        canvas_box 68,89,320,14,0xeeeeee
        label6 70,91,trscript_word
        ret

include '../common/text6.inc'
include '../common/open-dialog.inc'
include 'strings.inc'
win_header db 'Slovarik'
.end:
dialog_filter db 'txt',0
ini_path db '/SETTINGS/SLOVARIK.INI',0
factory_ini db '/SYS/SLOVARIK.INI',0
default_dict_path db '/SYS/DICT_ENG.TXT',0
russian_dict_path db '/SYS/DICT_RUS.TXT',0
save_failed db 'Cannot save /SETTINGS/SLOVARIK.INI',0
font6 file '../../kernel/desktop/assets/classic-font.raw'
