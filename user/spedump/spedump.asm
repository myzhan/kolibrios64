; Native console frontend for the Stripped PE inspector.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

include '../common/console.inc'
include '../common/system.inc'

virtual at 0x100600000
path rb PROCESS_PATH_BYTES
terminal_args rb PROCESS_ARGUMENT_BYTES
spe_bss = $
end virtual

start:
        cld
        and     rsp,-16
        mov     r12,rdi
        mov     edi,CONSOLE_INFO
        mov     eax,SYS_CONSOLE
        syscall
        cmp     eax,CONSOLE_ATTACHED
        jne     .terminal
        lea     rdi,[heading]
        mov     esi,heading.end-heading
        call    spe_write
        call    copy_path
        jc      .usage

        lea     rdi,[path]
        call    spe_show_path
        lea     rdi,[path]
        xor     esi,esi
        mov     eax,4                   ; open read-only
        syscall
        test    rax,rax
        js      .read_error
        mov     r13,rax
        mov     edi,r13d
        xor     esi,esi
        mov     edx,2                   ; SEEK_END
        mov     eax,7
        syscall
        test    rax,rax
        js      .read_error
        cmp     rax,HEAP_MAX_BYTES
        ja      .too_large
        mov     r14,rax
        cmp     r14,36
        jb      .invalid_file
        mov     edi,SYSTEM_HEAP_RESIZE
        mov     rsi,r14
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .read_error
        mov     r15,rax
        mov     edi,r13d
        xor     esi,esi
        xor     edx,edx                  ; SEEK_SET
        mov     eax,7
        syscall
        test    rax,rax
        jnz     .read_error
        xor     ebx,ebx
.read:
        mov     edi,r13d
        lea     rsi,[r15+rbx]
        mov     rdx,r14
        sub     rdx,rbx
        mov     eax,5
        syscall
        test    rax,rax
        jle     .read_error
        add     rbx,rax
        cmp     rbx,r14
        jb      .read
        mov     edi,r13d
        mov     eax,6
        syscall
        mov     rdi,r15
        mov     rsi,r14
        call    spe_dump
        test    eax,eax
        jnz     .invalid_file
.success:
        xor     edi,edi
        jmp     exit

.terminal:
        lea     rdi,[terminal_args]
        lea     rsi,[terminal_prefix]
        mov     ecx,terminal_prefix.end-terminal_prefix
        rep movsb
        mov     rsi,r12
        mov     ecx,PROCESS_ARGUMENT_BYTES-1-(terminal_prefix.end-terminal_prefix)
        call    copy_bounded_text
        cmp     byte [rsi+rax],0
        jne     .failure
        lea     rsi,[terminal_path]
        lea     rdx,[terminal_args]
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jns     .success
        jmp     .failure

.usage:
        lea     rdi,[usage]
        mov     esi,usage.end-usage
        call    spe_write
        jmp     .success
.read_error:
        lea     rdi,[read_error]
        mov     esi,read_error.end-read_error
        jmp     .report
.too_large:
        lea     rdi,[too_large]
        mov     esi,too_large.end-too_large
        jmp     .report
.invalid_file:
        lea     rdi,[invalid_file]
        mov     esi,invalid_file.end-invalid_file
.report:
        call    spe_write
.failure:
        mov     edi,1
exit:
        xor     eax,eax
        syscall
        ud2

; Copy the raw single path, accepting a surrounding pair of double quotes.
copy_path:
        mov     rsi,r12
.leading:
        lodsb
        cmp     al,' '
        je      .leading
        cmp     al,9
        je      .leading
        test    al,al
        jz      .invalid
        lea     rdi,[path]
        cmp     al,'"'
        je      .quoted
        dec     rsi
        mov     ecx,PROCESS_PATH_BYTES-1
        call    copy_bounded_text
        cmp     byte [rsi+rax],0
        jne     .invalid
        clc
        ret
.quoted:
        lodsb
        test    al,al
        jz      .invalid
        cmp     al,'"'
        je      .tail
        stosb
        jmp     .quoted
.tail:
        mov     byte [rdi],0
        cmp     byte [path],0
        je      .invalid
.space:
        lodsb
        cmp     al,' '
        je      .space
        cmp     al,9
        je      .space
        test    al,al
        jnz     .invalid
        clc
        ret
.invalid:
        stc
        ret

; SysV: RDI = bytes, RSI = count. Drain blocking console writes.
spe_write:
        mov     rdx,rsi
        mov     rsi,rdi
        test    rdx,rdx
        jz      .done
.write:
        mov     edi,CONSOLE_WRITE
        xor     r10d,r10d
        mov     eax,SYS_CONSOLE
        syscall
        test    rax,rax
        jle     start.failure
        add     rsi,rax
        sub     rdx,rax
        jnz     .write
.done:
        xor     eax,eax
        ret

terminal_path db '/PROGRAMS/TERM.BIN',0
terminal_prefix db '--exec /PROGRAMS/SPEDUMP.BIN '
.end:
heading db 'Simple Stripped PE Binary File Dumper',10
.end:
usage db 'Usage: SPEDump [<file>]',10
.end:
invalid_file db 'File corrupted or invalid.',10
.end:
read_error db 'Could not read the file.',10
.end:
too_large db 'Files up to 64 MiB are supported.',10
.end:

include '../common/fileio.inc'
include 'core.inc'
