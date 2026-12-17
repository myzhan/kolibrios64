; Native port of programs/other/outdated/cmd/examples/HELLO.ASM.
include '../cmd/client.inc'

start:
        print_text hello_text
again:
        call    getkey
        cmp     al,'Y'
        je      goodday
        cmp     al,'y'
        je      goodday
        cmp     al,'N'
        je      goodmorning
        cmp     al,'n'
        jne     again

goodmorning:
        call    eol
        print_text text5
        jmp     finish
goodday:
        call    eol
        print_text text4
finish:
        call    eol
        jmp     endipc

hello_text db 'Is it after 12 noon? [Y\N]?'
.end:
text4 db 'Good day, World!'
.end:
text5 db 'Good morning, World!'
.end:
