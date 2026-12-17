; Port of programs/develop/libraries/utils/example/demo.asm. With no
; arguments use the sample's TBYTE and ftoa -> atof -> random sequence.
; With arguments convert each decimal using the same three K64 exports.
define tool_file 'UTILS'
include '../common/coff-entry.inc'

virtual at tool_bss
ftoa_ptr rq 1
atof_ptr rq 1
random_ptr rq 1
fvalue rb 10
fstring rb 64
end virtual

macro resolve symbol,slot
        mov     edi,PROCESS_LIBRARY_RESOLVE_NAME
        mov     rsi,rbx
        lea     rdx,[symbol]
        call    process_call
        test    rax,rax
        jle     .missing
        mov     [slot],rax
end macro

tool_main:
        push    rbx
        push    r12
        push    r13
        mov     r12,rdi
        mov     edi,PROCESS_LIBRARY_OPEN
        lea     rsi,[library_path]
        call    process_call
        mov     rbx,rax
        test    rax,rax
        js      .missing
        resolve ftoa_name,ftoa_ptr
        resolve atof_name,atof_ptr
        resolve random_name,random_ptr
        mov     r13d,0
.skip:
        cmp     byte [r12],' '
        je      .next
        cmp     byte [r12],9
        jne     .arg
.next:
        inc     r12
        jmp     .skip
.arg:
        cmp     byte [r12],0
        je      .end
        inc     r13d
        lea     rdi,[command]
        mov     rsi,r12
.token:
        lodsb
        cmp     al,0
        je      .parse
        cmp     al,' '
        je      .parse
        cmp     al,9
        je      .parse
        stosb
        jmp     .token
.parse:
        lea     r12,[rsi-1]
        mov     byte [rdi],0
        lea     rdi,[fvalue]
        lea     rsi,[command]
        call    qword [atof_ptr]
        test    eax,eax
        jz      .invalid
        lea     rsi,[fvalue]
        call    .format
        jmp     .skip
.end:
        test    r13d,r13d
        jnz     .random
        lea     rsi,[sample]
        call    .format
        lea     rdi,[fvalue]
        lea     rsi,[fstring]
        call    qword [atof_ptr]
        test    eax,eax
        jz      .invalid
        lea     rsi,[fvalue]
        call    .format
.random:
        call    qword [random_ptr]
        cmp     eax,100000
        jae     .invalid
        lea     rdi,[fstring+16]
        mov     byte [rdi],10
        mov     ecx,10
.digit:
        xor     edx,edx
        div     ecx
        add     dl,'0'
        dec     rdi
        mov     [rdi],dl
        test    eax,eax
        jnz     .digit
        sub     rdi,8
        mov     rax,'random: '
        mov     [rdi],rax
        lea     rsi,[fstring+17]
        sub     rsi,rdi
        call    .print
        xor     r13d,r13d
        jmp     .close
.format:
        sub     rsp,8
        lea     rdi,[fstring]
        call    qword [ftoa_ptr]
        lea     rdi,[fstring]
        mov     esi,eax
        call    .print
        lea     rdi,[linebreak]
        mov     esi,1
        call    .print
        add     rsp,8
        ret
.print:
        push    rdi
        push    rsi
        sub     rsp,8
        call    console_out
        add     rsp,8
        pop     rsi
        pop     rdi
        test    rax,rax
        jle     .done
        add     rdi,rax
        sub     rsi,rax
        jnz     .print
.done:
        ret
.invalid:
        lea     rdi,[bad_number]
        mov     esi,bad_number.end-bad_number
        jmp     .report
.missing:
        lea     rdi,[bad_library]
        mov     esi,bad_library.end-bad_library
.report:
        call    .print
        mov     r13d,1
.close:
        test    rbx,rbx
        js      .exit
        mov     edi,PROCESS_LIBRARY_CLOSE
        mov     rsi,rbx
        call    process_call
.exit:
        mov     eax,r13d
        pop     r13
        pop     r12
        pop     rbx
        ret
sample dt -502556.267e600
ftoa_name db 'ftoa',0
atof_name db 'atof',0
random_name db 'random',0
library_path db '/LIB/UTILS.K64',0
linebreak db 10
bad_number db 'Invalid decimal or exponent',10
.end:
bad_library db 'Cannot load /LIB/UTILS.K64',10
.end:
