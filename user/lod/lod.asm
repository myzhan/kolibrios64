; Native port of 0CodErr's LOD. Choose a file, then pass its full path
; as the argument to the application named on LOD's command line.
use64
include '../common/process.inc'
include '../common/window.inc'
include '../common/screen.inc'
include '../common/system.inc'
include '../common/events.inc'

APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

FILE_DIALOG_LONG = 1
FILE_DIALOG_FILTERED = 1

virtual at 0x100600000
program       rq 1
dialog_pid    rq 1
dialog_reader rq 1
dialog_arg    rb 32+PICKER_FILTER_MAX+1
dialog_filter rb PICKER_FILTER_MAX+1
dialog_path   rb PROCESS_PIPE_BYTES
end virtual

start:
        cld
        mov     rsi,rdi
        call    skip_spaces
        cmp     byte [rsi],'*'
        jne     .program
        inc     rsi
        lea     rdi,[dialog_filter]
        mov     ecx,PICKER_FILTER_MAX
.copy:
        lodsb
        test    al,al
        jz      .invalid
        cmp     al,'*'
        je      .filter_ready
        test    ecx,ecx
        jz      .invalid
        stosb
        dec     ecx
        jmp     .copy
.filter_ready:
        mov     byte [rdi],0
        mov     rbx,rsi
        lea     rsi,[dialog_filter]
        call    picker_filter_length
        test    eax,eax
        js      .invalid
        mov     rsi,rbx
        call    skip_spaces
.program:
        cmp     byte [rsi],0
        je      .invalid
        mov     [program],rsi
        xor     esi,esi
        mov     edi,SYSTEM_WINDOW_VISIBLE
        mov     eax,SYS_SYSTEM
        syscall
        call    open_file_dialog
        test    eax,eax
        js      .error
.next:
        call    poll_file_dialog
        test    eax,eax
        jnz     .chosen
        mov     r10,[dialog_pid]
        test    r10,r10
        jz      .cancel
        mov     edi,EVENT_CHILD_EXIT
        mov     rdx,[dialog_reader]
        test    rdx,rdx
        jz      .wait
        or      edi,EVENT_PIPE_READ
.wait:
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,eax
        jns     .next
        jmp     .error
.chosen:
        mov     rsi,[program]
        lea     rdx,[dialog_path]
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,10
        syscall
        test    rax,rax
        js      .error
.cancel:
        xor     eax,eax
        jmp     .exit
.invalid:
        mov     rax,-1
.error:
.exit:
        mov     rdi,rax
        mov     eax,SYS_EXIT
        syscall
        ud2

skip_spaces:
        cmp     byte [rsi],' '
        je      .advance
        cmp     byte [rsi],9
        jne     .done
.advance:
        inc     rsi
        jmp     skip_spaces
.done:
        ret

include '../common/open-dialog.inc'
include '../common/picker-filter.inc'
include '../common/decimal.inc'
