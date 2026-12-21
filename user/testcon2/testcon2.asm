; Native port of console_coff/examples/testcon2_{eng,rus}.asm.
define tool_file 'TESTCON2'
include '../common/coff-entry.inc'
include '../common/console-output.inc'
include '../common/setup.inc'

virtual at tool_bss
color_line rb 96
end virtual

tool_main:
        mov     edi,SYSTEM_SETUP
        mov     esi,SETUP_GET
        mov     eax,SYS_SYSTEM
        syscall
        lea     r12,[english]
        cmp     al,3
        jne     .start
        lea     r12,[russian]
.start:
        xor     ebx,ebx
.row:
        lea     rdi,[color_line]
        mov     rsi,[r12]
        call    append
        lea     rsi,[digits]
        mov     eax,ebx
        shr     eax,4
        mov     al,[rsi+rax]
        stosb
        mov     eax,ebx
        and     eax,15
        mov     al,[rsi+rax]
        stosb
        mov     eax,0x5b1b203a         ; ': ' and CSI
        stosd
        ; Use the original console_coff VGA palette, including dark yellow.
        mov     eax,'38;2'
        stosd
        mov     eax,ebx
        and     eax,15
        call    color
        mov     eax,';48;'
        stosd
        mov     al,'2'
        stosb
        mov     eax,ebx
        shr     eax,4
        call    color
        mov     al,'m'
        stosb
        mov     rsi,[r12+8]
        call    append
        mov     eax,0x6d305b1b         ; reset before the next label
        stosd
        lea     rsi,[color_line]
        mov     rdx,rdi
        sub     rdx,rsi
        call    console_bytes
        inc     bl
        jnz     .row
        mov     rsi,[r12+16]
        call    console_string
        xor     eax,eax
        ret

color:
        lea     rsi,[palette]
        imul    eax,12
        add     rsi,rax
        mov     ecx,12
        rep movsb
        ret

append:
        lodsb
        test    al,al
        jz      .done
        stosb
        jmp     append
.done:
        ret

digits db '0123456789ABCDEF'
palette db ';000;000;000',';000;000;128',';000;128;000',';000;128;128'
        db ';128;000;000',';128;000;128',';128;128;000',';192;192;192'
        db ';128;128;128',';000;000;255',';000;255;000',';000;255;255'
        db ';255;000;000',';255;000;255',';255;255;000',';255;255;255'
english dq .label,.sample,.example
.label db 'Color 0x',0
.sample db 'This is sample text.',10,0
.example db 27,'[7mAnd this is an example of ',27,'[1;36;41mEsc',27,'[7m-sequences.',27,'[0m',10,0
russian dq .label,.sample,.example
.label db 'Цвет 0x',0
.sample db 'Вот пример текста.',10,0
.example db 27,'[7mА это пример использования ',27,'[1;36;41mEsc',27,'[7m-последовательностей.',27,'[0m',10,0
