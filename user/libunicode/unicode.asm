; Port of libunicode/examples/console.asm, KolibriOS.org Team.
; SPDX-License-Identifier: GPL-2.0-or-later
define tool_file 'UNICODE'
include '../common/coff-entry.inc'
include '../common/decimal.inc'

tool_main:
        push    rbx
        push    r12
        push    r13
        mov     edi,PROCESS_LIBRARY_OPEN
        lea     rsi,[library_path]
        call    process_call
        test    rax,rax
        js      .fail
        mov     rbx,rax

        mov     edi,PROCESS_LIBRARY_RESOLVE_NAME
        mov     rsi,rbx
        lea     rdx,[cp_name]
        call    process_call
        test    rax,rax
        jle     .missing
        mov     r12,rax
        mov     edi,PROCESS_LIBRARY_RESOLVE_NAME
        mov     rsi,rbx
        lea     rdx,[gr_name]
        call    process_call
        test    rax,rax
        jle     .missing
        mov     r13,rax

        lea     rdi,[greeting]
        mov     esi,greeting_end-greeting
        call    .write
        lea     rdi,[sample]
        call    .pair
        lea     rdi,[unitxt]
        call    .pair
        lea     rdi,[tech]
        call    .pair
        xor     r12d,r12d
        jmp     .close
.missing:
        mov     r12d,1
.close:
        mov     edi,PROCESS_LIBRARY_CLOSE
        mov     rsi,rbx
        call    process_call
        mov     eax,r12d
        jmp     .done
.fail:
        mov     eax,1
.done:
        pop     r13
        pop     r12
        pop     rbx
        ret

.pair:
        push    rdi
        call    r12
        lea     rsi,[cp_label]
        call    .line
        mov     rdi,[rsp]
        call    r13
        lea     rsi,[gr_label]
        call    .line
        pop     rdi
        ret
.line:
        sub     rsp,8
        lea     rdi,[command]
        mov     ecx,label_bytes
        rep     movsb
        call    format_decimal
        mov     byte [rdi-1],10
        mov     rsi,rdi
        lea     rdi,[command]
        sub     rsi,rdi
        call    .write
        add     rsp,8
        ret
.write:
        push    rdi
        push    rsi
        sub     rsp,8
        call    console_out
        add     rsp,8
        pop     rsi
        pop     rdi
        test    rax,rax
        jle     .end
        add     rdi,rax
        sub     rsi,rax
        jnz     .write
.end:
        ret

library_path db '/LIB/UNICODE.K64',0
cp_name db 'utf8.count_codepoints',0
gr_name db 'utf8.count_graphemes',0
greeting db 'Console loaded successfully!',10
greeting_end:
cp_label db 'Total Codepoints: '
label_bytes = $ - cp_label
gr_label db 'Total  Graphemes: '
assert $ - gr_label = label_bytes
sample db 'AП👩‍💻e',0xcc,0x81,0
unitxt db 'AП👨‍👩‍👦qwerty',0
tech db 'cafe',0xcc,0x81,0
