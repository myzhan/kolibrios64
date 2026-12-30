; Native Notify 3 command. Original text/flag syntax plus handle controls.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, entry - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

include '../common/notify.inc'
include '../common/console.inc'
include '../common/process.inc'
include '../common/shared-memory.inc'
include '../common/system.inc'
include '../common/screen.inc'
SYS_EXIT = 0

virtual at 0x100600000
request rb NOTICE_REQ_TEXT + NOTICE_TEXT_MAX
decimal rb 21
controlled db ?
ctrl_name rb PROCESS_NAMED_REGION_NAME_BYTES
candidate rb NOTICE_REQ_TEXT + NOTICE_TEXT_MAX
end virtual

entry:
        cld
        mov     rsi,rdi
        mov     r14d,SYSTEM_NOTICE_POST
        xor     r15d,r15d
        mov     dword [request+NOTICE_REQ_MAXIMUM],100
        call    skip_spaces
        cmp     byte [rsi],'-'
        jne     .start
        cmp     dword [rsi],'-ctr'
        jne     .handle
        cmp     word [rsi+4],'l '
        jne     .handle
        add     rsi,6
        call    skip_spaces
        mov     byte [controlled],1
        jmp     .start
.handle:
        cmp     word [rsi],'-u'
        je      .update
        cmp     word [rsi],'-x'
        jne     .start
        cmp     byte [rsi+2],' '
        jne     .start
        mov     r14d,SYSTEM_NOTICE_CLOSE
        jmp     .control
.update:
        cmp     byte [rsi+2],' '
        jne     .start
        mov     r14d,SYSTEM_NOTICE_UPDATE
.control:
        add     rsi,2
        call    skip_spaces
        call    parse_decimal
        jc      .bad
        test    rax,rax
        jz      .bad
        mov     r15,rax
        mov     al,[rsi]
        test    al,al
        jz      .after_space
        cmp     al,' '
        jne     .bad
        call    skip_spaces
.after_space:
        cmp     r14d,SYSTEM_NOTICE_CLOSE
        jne     .start
        cmp     byte [rsi],0
        jne     .bad
        mov     rsi,r15
        jmp     .call
.start:
        lea     rdi,[request+NOTICE_REQ_TEXT]
        xor     ebx,ebx
        mov     al,[rsi]
        test    al,al
        jz      .empty
        cmp     al,'"'
        je      .quoted
        cmp     al,39
        jne     .text
.quoted:
        mov     bl,al
        inc     rsi
.text:
        lodsb
        test    al,al
        jz      .end_text
        cmp     al,bl
        je      .quoted_end
        cmp     al,13                  ; accept CRLF from text files and scripts
        jne     .slash
        cmp     byte [rsi],10
        je      .newline
        mov     al,10
        jmp     .store
.slash:
        cmp     al,92
        jne     .store
        mov     ah,[rsi]
        cmp     ah,'n'
        je      .newline
        cmp     ah,92
        je      .escape
        test    bl,bl
        jz      .store
        cmp     ah,bl
        jne     .store
.escape:
        mov     al,ah
        inc     rsi
        jmp     .store
.newline:
        mov     al,10
        inc     rsi
.store:
        lea     rdx,[request+NOTICE_REQ_TEXT+NOTICE_TEXT_MAX]
        cmp     rdi,rdx
        jae     .bad
        stosb
        jmp     .text
.end_text:
        test    bl,bl
        jnz     .bad
        jmp     .submit
.quoted_end:
        ; Notify 3 parse_flags scans the entire suffix: both 'text'Idcp
        ; and 'text' I d -cp are valid. Unquoted input remains plain text.
.flag:
        lodsb
        test    al,al
        jz      .submit
        cmp     al,'d'
        je      .pin
        cmp     al,'c'
        je      .no_click
        cmp     al,'t'
        je      .title
        cmp     al,'p'
        je      .progress
        lea     rdx,[icons]
        xor     ecx,ecx
.icon:
        cmp     al,[rdx+rcx]
        je      .found_icon
        inc     ecx
        cmp     ecx,11
        jb      .icon
        jmp     .flag
.found_icon:
        inc     ecx
        mov     dword [request+NOTICE_REQ_ICON],ecx
        jmp     .flag
.pin:
        or      dword [request+NOTICE_REQ_FLAGS],NOTICE_PIN
        jmp     .flag
.no_click:
        or      dword [request+NOTICE_REQ_FLAGS],NOTICE_NO_CLICK
        jmp     .flag
.title:
        or      dword [request+NOTICE_REQ_FLAGS],NOTICE_TITLE
        jmp     .flag
.progress:
        or      dword [request+NOTICE_REQ_FLAGS],NOTICE_PROGRESS
        movzx   eax,byte [rsi]
        sub     eax,'0'
        cmp     eax,9
        ja      .flag
        call    parse_decimal
        jc      .bad
        cmp     rax,100
        ja      .bad
        mov     dword [request+NOTICE_REQ_CURRENT],eax
        jmp     .flag
.empty:
        cmp     r14d,SYSTEM_NOTICE_POST
        jne     .bad
        mov     dword [request+NOTICE_REQ_FLAGS],NOTICE_TITLE or NOTICE_PIN
        lea     rsi,[usage]
        mov     ecx,usage.end-usage
        rep     movsb
.submit:
        lea     rdx,[request+NOTICE_REQ_TEXT]
        sub     rdi,rdx
        mov     dword [request+NOTICE_REQ_LENGTH],edi
        cmp     byte [controlled],0
        je      .post
        call    connect_controller
        jc      .bad
.post:
        lea     rsi,[request]
.call:
        mov     edi,r14d
        mov     rdx,r15
        mov     eax,SYS_SYSTEM
        syscall
        mov     rdi,rax
        test    rax,rax
        jle     .exit
        cmp     r14d,SYSTEM_NOTICE_POST
        jne     .success
        mov     r13,rax
        cmp     byte [controlled],0
        jne     run_controller
        call    write_handle
        test    rax,rax
        jg      .success
        mov     rdi,r13                 ; parent can collect the handle via wait
        jmp     .exit
.success:
        xor     edi,edi
.exit:
        mov     eax,SYS_EXIT
        syscall
.bad:
        mov     rdi,-1
        jmp     .exit

skip_spaces:
        cmp     byte [rsi],' '
        jne     .done
        inc     rsi
        jmp     skip_spaces
.done:
        ret

; Unsigned decimal with overflow detection. RSI advances over its digits.
parse_decimal:
        xor     eax,eax
        movzx   ecx,byte [rsi]
        sub     ecx,'0'
        cmp     ecx,9
        ja      .bad
        mov     r8d,10
.next:
        mul     r8
        jc      .bad
        add     rax,rcx
        jc      .bad
        inc     rsi
        movzx   ecx,byte [rsi]
        sub     ecx,'0'
        cmp     ecx,9
        jbe     .next
        clc
        ret
.bad:
        stc
        ret

write_handle:
        lea     rsi,[decimal+20]
        mov     byte [rsi],10
        mov     r8d,10
.next:
        xor     edx,edx
        div     r8
        add     dl,'0'
        dec     rsi
        mov     [rsi],dl
        test    rax,rax
        jnz     .next
        lea     rdx,[decimal+21]
        sub     rdx,rsi
        xor     r10d,r10d
        mov     edi,CONSOLE_WRITE
        mov     eax,SYS_CONSOLE
        syscall
        ret

icons db 'AEWONIFCMDS'
; The original help stays visible until clicked. Group all eleven icons
; into the eight available rows of a single native notification.
usage db 'NOTIFY 3',10,'@notify "Text" -dtI',10
      db 'd disable timeout   c disable click',10
      db 't title   p progress (p0-p100)',10
      db 'A application   E error   W warning',10
      db 'O ok   N network   I info   F folder',10
      db 'C component   M mail   D download',10
      db 'S audio player'
.end:
assert usage.end-usage <= NOTICE_TEXT_MAX

include 'notify.inc'
include 'controller.inc'
include '../common/decimal.inc'
