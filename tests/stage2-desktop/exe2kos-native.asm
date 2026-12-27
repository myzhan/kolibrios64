; Code section of the static PE32+ test program. Require initialized,
; writable data plus zero fill in both .data and a separate BSS section.
use64
org 0x100401000
        mov edi,1
        mov rsi,0x100600000
        cmp byte [rsi+0x200],0
        jne failed
        cmp qword [rsi+0x1ff8],0
        jne failed
        cmp byte [rsi],'?'
        jne failed
        mov byte [rsi],'K'
        mov byte [rsi+0x1000],1
        mov edx,13
        xor r10d,r10d
        mov eax,14
        syscall
        xor edi,edi
failed:
        xor eax,eax
        syscall
