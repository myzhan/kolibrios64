; cObj export listing for native libraries and KolibriOS COFF objects.
use64
include '../common/process.inc'
include '../common/console.inc'
include '../common/library.inc'
include '../common/system.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
include '../common/window.inc'

virtual at 0x100600000
argument   rb PROCESS_ARGUMENT_BYTES
command    rb PROCESS_ARGUMENT_BYTES
name       rb LIBRARY_NAME_BYTES
number     rb 24
align 8
coff_scratch dq ?
coff_exports dq ?
coff_alt     dq ?
coff_primary dq ?
coff_head    dd ?
coff_nsec    dd ?
coff_stride  dd ?
coff_nsym    dd ?
coff_width   dd ?
coff_kind    dd ?
coff_first   dd ?
coff_slots   dd ?
end virtual

start:
        cld
        mov     r12,rdi
        mov     edi,CONSOLE_INFO
        mov     eax,SYS_CONSOLE
        syscall
        cmp     eax,CONSOLE_ATTACHED
        jne     open_terminal

        mov     rsi,r12
        lea     rdi,[argument]
        test    rsi,rsi
        jz      usage
        cmp     byte [rsi],'"'
        sete    r15b
        movzx   eax,r15b
        add     rsi,rax
        mov     ecx,PROCESS_ARGUMENT_BYTES
        call    copy_argument
        jc      usage
        test    r15b,r15b
        jz      .open
        lea     rax,[argument + 2]
        cmp     rdi,rax
        jb      usage
        cmp     byte [rdi - 2],'"'
        jne     usage
        mov     byte [rdi - 2],0
.open:
        cmp     byte [argument],0
        je      usage
        mov     edi,PROCESS_LIBRARY_OPEN
        lea     rsi,[argument]
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        js      coff_load
        mov     r13,rax
        xor     r14d,r14d
.next:
        mov     edi,PROCESS_LIBRARY_EXPORT_NAME
        mov     rsi,r13
        mov     edx,r14d
        lea     r10,[name]
        mov     r8d,LIBRARY_NAME_BYTES
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,-3                   ; end of exports
        je      .close
        test    rax,rax
        js      .enum_error
        mov     ebx,eax
        test    ebx,ebx
        jnz     .named
        lea     rsi,[anonymous]
        mov     edx,anonymous_end - anonymous
        call    print
        lea     rdi,[number]
        mov     eax,r14d
        call    format_decimal
        mov     rdx,rdi
        lea     rsi,[number]
        sub     rdx,rsi
        dec     edx
        jmp     .emit
.named:
        lea     rsi,[name]
        mov     edx,ebx
.emit:
        call    print
        lea     rsi,[newline]
        mov     edx,1
        call    print
        inc     r14d
        jmp     .next
.enum_error:
        lea     rsi,[enum_error]
        mov     edx,enum_error_end - enum_error
        call    print
        mov     ebx,1
        jmp     .release
.close:
        xor     ebx,ebx
.release:
        mov     edi,PROCESS_LIBRARY_CLOSE
        mov     rsi,r13
        mov     eax,SYS_PROCESS
        syscall
        mov     edi,ebx
        jmp     exit

open_terminal:
        lea     rdi,[command]
        lea     rsi,[prefix]
        mov     ecx,prefix_end - prefix
        rep     movsb
        mov     rsi,r12
        test    rsi,rsi
        jnz     .copy
        lea     rsi,[empty]
.copy:
        mov     ecx,PROCESS_ARGUMENT_BYTES - (prefix_end - prefix)
        call    copy_argument
        jc      failed
        mov     edi,PROCESS_SPAWN_CHECKED
        lea     rsi,[terminal]
        lea     rdx,[command]
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        js      failed
        xor     edi,edi
        jmp     exit

copy_argument:
        lodsb
        stosb
        test    al,al
        jz      .done
        loop    copy_argument
        stc
        ret
.done:
        clc
        ret

usage:
        lea     rsi,[usage_text]
        mov     edx,usage_end - usage_text
        jmp     report_error
library_error:
        lea     rsi,[open_error]
        mov     edx,open_error_end - open_error
report_error:
        call    print
failed:
        mov     edi,1
exit:
        mov     eax,SYS_EXIT
        syscall

print:
        mov     edi,CONSOLE_WRITE
        xor     r10d,r10d
        mov     eax,SYS_CONSOLE
        syscall
        test    rax,rax
        jle     .done
        add     rsi,rax
        sub     rdx,rax
        jnz     print
.done:
        ret

include 'coff.inc'
include '../common/decimal.inc'
terminal db '/PROGRAMS/TERM.BIN',0
prefix db '--exec /SYS/DEVELOP/COBJ '
prefix_end:
usage_text db 'Usage: cobj <native library or COFF object>',10
usage_end:
open_error db 'cObj: could not load the native library.',10
open_error_end:
enum_error db 'cObj: could not read the export name.',10
enum_error_end:
anonymous db 'ordinal '
anonymous_end:
newline db 10
empty db 0
