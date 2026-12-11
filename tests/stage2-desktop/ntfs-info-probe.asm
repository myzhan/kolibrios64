use64
include '../../user/common/file-info.inc'
include '../../user/common/file-write.inc'

org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq 0

virtual at 0x100600000
metadata rb FILE_INFO_SIZE
result rb 1
result_status rq 1
end virtual

start:
        mov     ebx,1
        lea     rsi,[invalid]
        lea     rdx,[invalid_info]
        mov     r10d,FILE_INFO_SET_MODIFIED
        call    set_info
        cmp     rax,-1
        jne     report

        inc     ebx
        lea     rsi,[alias]
        lea     rdx,[readonly_info]
        mov     r10d,FILE_INFO_SET_ALL
        call    set_info
        test    rax,rax
        jnz     report
        lea     rsi,[link]
        call    get_info
        lea     rsi,[readonly_info]
        call    compare_info
        jne     report

        inc     ebx
        lea     rsi,[link]
        mov     edx,TOUCH_STAMP
        call    touch
        cmp     rax,-5
        jne     report

        inc     ebx
        lea     rsi,[link]
        lea     rdx,[updated_info]
        mov     r10d,FILE_INFO_SET_ATTRIBUTES
        call    set_info
        test    rax,rax
        jnz     report
        lea     rsi,[alias]
        mov     edx,TOUCH_STAMP
        call    touch
        test    rax,rax
        jnz     report
        lea     rsi,[other]
        call    get_info
        lea     rsi,[updated_info]
        call    compare_info
        jne     report

        inc     ebx
        lea     rsi,[new_name]
        mov     edx,TOUCH_STAMP
        call    touch
        test    rax,rax
        jnz     report
        lea     rsi,[new_name]
        call    get_info
        lea     rsi,[new_info]
        call    compare_info
        jne     report

        inc     ebx
        mov     edi,MUTATE_WRITE_AT
        lea     rsi,[small]
        xor     edx,edx
        xor     r10d,r10d
        mov     r9d,1000000          ; timestamp-only writes leave EOF alone
        mov     eax,11
        syscall
        test    rax,rax
        jnz     report
        test    rdx,rdx
        jnz     report
        xor     ebx,ebx
report:
        mov     [result],bl
        mov     [result_status],rax
        mov     edi,MUTATE_WRITE_FILE
        lea     rsi,[marker]
        lea     rdx,[result]
        mov     r10d,9
        mov     eax,11
        syscall
        mov     edi,ebx
        xor     eax,eax
        syscall

set_info:
        mov     edi,MUTATE_SET_FILE_INFO
        mov     eax,11
        syscall
        ret
get_info:
        mov     edi,MUTATE_GET_FILE_INFO
        lea     rdx,[metadata]
        mov     eax,11
        syscall
        ret
compare_info:
        test    rax,rax
        jnz     .out
        lea     rdi,[metadata]
        mov     ecx,FILE_INFO_SIZE/8
        repe    cmpsq
.out:
        ret
touch:
        mov     edi,MUTATE_TOUCH
        mov     eax,11
        syscall
        ret

TOUCH_STAMP = 0x585d645b
CREATED = 0x285dbf7d
CREATED_FRACTION = 193
readonly_info:
        dd FILE_INFO_EDITABLE, CREATED
        dw 0xf061
        db CREATED_FRACTION,0
        dd 0xff9fbf7d
updated_info:
        dd FILE_INFO_EDITABLE and not FILE_INFO_READ_ONLY, CREATED
        dw TOUCH_STAMP shr 16
        db CREATED_FRACTION,0
        dd TOUCH_STAMP
new_info:
        dd 0,TOUCH_STAMP
        dw TOUCH_STAMP shr 16
        db 0,0
        dd TOUCH_STAMP
invalid_info dd 0,0,0,0xf05d0000

invalid  db '2:/Grow/Large.bin',0
alias    db '1:/Grow/LARGE~1.BIN',0
link     db '1:/Links/Linked.bin',0
other    db '1:/Grow/Zzz.bin',0
new_name db '1:/Nested/Clock',0
small    db '1:/Grow/Tiny.bin',0
marker   db '0:/NTINFO.OK',0
