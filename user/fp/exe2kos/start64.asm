; PE32+ linked at APP_USER_CODE_BASE. Place initialized data and BSS
; in the private RW mapping before handing control to the K64 entry.
use64
org 0x100400000
image:
        db 'K64APP01'
        dd 24,entry-image
        dq 1
target  dd 0
table_pos dd 0
sections dd 0
        db 'FP64'
entry:
        cld
        push rdi
        push rsi
        push rdx
        push rcx
        push rax
        lea r11,[image]
        mov r10d,[target]
        add r10,r11
        mov r9d,[table_pos]
        add r9,r11
        mov r8d,[sections]
        test r8d,r8d
        jz ready
copy:
        mov edi,[r9]
        add rdi,r11
        mov esi,[r9+4]
        add rsi,r11
        mov ecx,[r9+8]
        mov edx,[r9+12]
        sub edx,ecx
        rep movsb
        mov ecx,edx
        xor eax,eax
        rep stosb
        add r9,16
        dec r8d
        jnz copy
ready:
        pop rax
        pop rcx
        pop rdx
        pop rsi
        pop rdi
        jmp r10
        db 160-($-image) dup 0
