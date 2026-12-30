; Native MouseMul. The input path handles NumLock and combines physical
; button state with keypad 5, so emulation continues outside app focus.
use64
include '../common/system.inc'
include '../common/window.inc'
include '../common/events.inc'
include '../common/notify.inc'
include '../common/screen.inc'
include '../common/pointer-config.inc'

SYS_PROCESS = 10
PROC_SEND = 6
PROC_RECEIVE = 7

org 0x100400000
image:
        db 'K64APP01'
        dd 24,start-image
        dq 0

virtual at 0x100600000
handle  rq 1
numlock rd 1
message rb 128
notice  rb NOTICE_REQ_TEXT + NOTICE_TEXT_MAX
end virtual

start:
        cld
        mov     edi,SYSTEM_NUMPAD_POINTER
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     .relaunch
        xor     esi,esi
        mov     edi,SYSTEM_WINDOW_VISIBLE
        mov     eax,SYS_SYSTEM
        syscall
.show:
        ; The original runs @notify at every invocation. Refresh the one
        ; resident's card, including after the previous card was dismissed.
        call    read_numlock
        call    build_notice
        call    update_notice
        jns     .wait
        lea     rsi,[notice]
        mov     edi,SYSTEM_NOTICE_POST
        mov     eax,SYS_SYSTEM
        syscall
        mov     [handle],rax
.wait:
        mov     edi,EVENT_MESSAGE or EVENT_KEY_LOCKS
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_MESSAGE
        jnz     .request
        call    read_numlock
        cmp     edx,[numlock]
        je      .wait
        ; Update visible instructions only. Never reopen a dismissed
        ; notice on a lock-key change or poll for input in the background.
        call    build_notice
        call    update_notice
        jmp     .wait
.request:
        mov     eax,SYS_PROCESS
        mov     edi,PROC_RECEIVE
        lea     rsi,[message]
        mov     edx,128
        syscall
        cmp     rax,4
        jne     .wait
        cmp     dword [message],'HELP'
        je      .show
        jmp     .wait
.relaunch:
        mov     esi,POINTER_NUMPAD
        call    read_setting
        test    rdx,rdx
        jz      .exit
        mov     rsi,rdx                 ; temporary owner's PID
        lea     rdx,[help_request]
        mov     r10d,4
        mov     edi,PROC_SEND
        mov     eax,SYS_PROCESS
        syscall
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

read_numlock:
        mov     edi,SYSTEM_INPUT_ACTIVITY
        mov     eax,SYS_SYSTEM
        syscall
        and     edx,INPUT_ACTIVITY_NUM
        ret

read_setting:
        mov     edi,SYSTEM_POINTER_CONFIG
        mov     rdx,-1
        mov     eax,SYS_SYSTEM
        syscall
        ret

update_notice:
        mov     rdx,[handle]
        test    rdx,rdx
        jle     .absent
        mov     edi,SYSTEM_NOTICE_UPDATE
        lea     rsi,[notice]
        mov     eax,SYS_SYSTEM
        syscall
        mov     [handle],rax
        test    rax,rax
        ret
.absent:
        mov     eax,-1
        test    eax,eax
        ret

; Match mouse_acceleration in the original: 18.19.0 sets the multiplier,
; 18.19.2 the motion delay (independent of the double-click delay).
build_notice:
        mov     [numlock],edx
        mov     dword [notice+NOTICE_REQ_FLAGS],NOTICE_TITLE
        lea     rdi,[notice+NOTICE_REQ_TEXT]
        lea     rsi,[instructions]
        mov     ecx,instructions_end-instructions
        rep     movsb
        test    edx,edx
        jz      .speed
        mov     word [notice+NOTICE_REQ_TEXT+lock_state-instructions+1],'n '
.speed:
        mov     esi,POINTER_SPEED
        call    read_setting
        shl     eax,2
        jnz     .step
        inc     eax                     ; K64 keeps a minimum one-pixel step
.step:
        lea     rdi,[notice+NOTICE_REQ_TEXT+instructions_end-instructions]
        call    format_decimal
        dec     rdi
        lea     rsi,[interval]
        mov     ecx,interval_end-interval
        rep     movsb
        push    rdi
        mov     esi,POINTER_SENSITIVITY
        call    read_setting
        imul    eax,1000 / EVENT_TICKS_PER_SECOND
        pop     rdi
        call    format_decimal
        dec     rdi
        mov     eax,' ms.'
        stosd
        lea     rsi,[notice+NOTICE_REQ_TEXT]
        sub     rdi,rsi
        mov     dword [notice+NOTICE_REQ_LENGTH],edi
        ret

help_request db 'HELP'
instructions db 'Mouse emulation   NumLock '
lock_state db 'Off',10
        db 'NumLock toggles keypad movement.',10
        db 'Hold keypad 5 for the left button.',10
        db '1 px, then '
instructions_end:
interval db ' px within '
interval_end:
assert instructions_end-instructions + interval_end-interval + 3 + 3 + 4 <= NOTICE_TEXT_MAX
include '../common/decimal.inc'
