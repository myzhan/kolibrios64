; The native XD Pascal program occupies its normal address, including
; the 2 KiB runtime and its import tables. Only redirect the image entry.
include 'core.inc'
include '../common/process.inc'
include '../common/console.inc'
assert $-image = 2048 + xp_code + xp_init
store dword launch-image at image+12

; Reserve the first cache line of the private RW page for XD Pascal.
virtual at 0x100600040
args rb PROCESS_ARGUMENT_BYTES+2
end virtual

launch:
        cld
        mov     r12,rdi
        mov     edi,CONSOLE_INFO
        mov     eax,SYS_CONSOLE
        syscall
        cmp     eax,CONSOLE_ATTACHED
        jne     .terminal

        ; SPEDump accepts the rest of the line as one path, including
        ; repeated spaces. Normalize quotes before the runtime tokenizes it.
        mov     rsi,r12
        test    rsi,rsi
        jz      .usage
.leading:
        lodsb
        cmp     al,' '
        je      .leading
        cmp     al,9
        je      .leading
        test    al,al
        jz      .usage
        lea     rdi,[args]
        mov     byte [rdi],'"'
        inc     rdi
        mov     ecx,PROCESS_PATH_BYTES-1
        cmp     al,'"'
        je      .quoted
        dec     rsi
.unquoted:
        lodsb
        test    al,al
        jz      .finish
        cmp     al,'"'
        je      .usage
        stosb
        loop    .unquoted
        cmp     byte [rsi],0
        je      .finish
        jmp     .usage
.quoted:
        lodsb
        cmp     al,'"'
        je      .tail
        test    al,al
        jz      .usage
        stosb
        loop    .quoted
        jmp     .usage
.tail:
        lodsb
        cmp     al,' '
        je      .tail
        cmp     al,9
        je      .tail
        test    al,al
        jnz     .usage
        ; The RW area is above 4 GiB. Compare pointers at full width.
        lea     rax,[args+1]
        cmp     rdi,rax
        je      .usage
.finish:
        mov     word [rdi],'"'
        lea     rdi,[args]
        jmp     entry
.usage:
        xor     edi,edi
        jmp     entry

.terminal:
        lea     rdi,[args]
        lea     rsi,[terminal_prefix]
        mov     ecx,terminal_prefix.end-terminal_prefix
        rep movsb
        mov     byte [rdi],0
        test    r12,r12
        jz      .spawn
        mov     rsi,r12
        mov     ecx,PROCESS_ARGUMENT_BYTES-(terminal_prefix.end-terminal_prefix)
.copy:
        lodsb
        stosb
        test    al,al
        jz      .spawn
        loop    .copy
        jmp     .fail
.spawn:
        lea     rsi,[terminal_path]
        lea     rdx,[args]
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        js      .fail
        xor     edi,edi
        jmp     exit
.fail:
        mov     edi,1
        jmp     exit

terminal_path db '/PROGRAMS/TERM.BIN',0
terminal_prefix db '--exec /PROGRAMS/SPEDUMP.BIN '
.end:
