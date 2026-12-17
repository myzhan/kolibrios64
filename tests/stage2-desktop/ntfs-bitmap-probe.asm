use64
include '../../user/common/dirent.inc'
include '../../user/common/file-write.inc'

org 0x100400000
        db 'K64APP01'
        dd 24, start - 0x100400000
        dq 0

virtual at 0x100600000
        entry rb UTF8_DIRENT_LONG_SIZE
        counts rd 6
end virtual

start:
        lea     r12,[counts]
        lea     rdi,[after_root]
        call    list_names
        test    eax,eax
        jnz     .exit
        add     r12,12
        lea     rdi,[before_root]
        call    list_names
        test    eax,eax
        jnz     .exit
        mov     edi,MUTATE_WRITE_FILE
        lea     rsi,[marker]
        lea     rdx,[counts]
        mov     r10d,24
        mov     eax,11
        syscall
.exit:
        mov     edi,eax
        xor     eax,eax
        syscall

; RDI directory, R12 output: entries, occurrences of Small.txt and Grow*.
list_names:
        xor     esi,esi
        mov     eax,4
        syscall
        test    rax,rax
        js      .out
        mov     ebx,eax
.next:
        mov     edi,SYSTEM_READDIR_UTF8_LONG
        mov     esi,ebx
        lea     rdx,[entry]
        mov     r10d,UTF8_DIRENT_LONG_SIZE
        mov     eax,13
        syscall
        test    rax,rax
        jz      .done
        cmp     rax,UTF8_DIRENT_LONG_SIZE
        jne     .out
        inc     dword [r12]
        cmp     dword [entry+UTF8_DIRENT_NAME],'Smal'
        jne     .new
        inc     dword [r12+4]
.new:
        cmp     dword [entry+UTF8_DIRENT_NAME],'Grow'
        jne     .next
        inc     dword [r12+8]
        jmp     .next
.done:
        mov     edi,ebx
        mov     eax,6
        syscall
.out:
        ret

after_root  db '1:/Nested',0
before_root db '2:/Nested',0
marker      db '0:/DIR.OK',0
