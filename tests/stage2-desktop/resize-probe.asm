use64
include '../../user/common/file-write.inc'

APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

virtual at 0x100600000
buffer rb 4096
end virtual

macro resize path,length,result
        lea     rsi,[path]
        mov     rdx,length
        mov     edi,MUTATE_RESIZE_FILE
        mov     eax,11
        syscall
        cmp     rax,result
        jne     fail
end macro

macro write_at path,offset,count,data,result
        lea     rsi,[path]
        mov     rdx,data
        mov     r9,offset
        mov     r10,count
        mov     edi,MUTATE_WRITE_AT
        mov     eax,11
        syscall
        cmp     rax,result
        jne     fail
end macro

start:
        cld
        mov     ebx,1
        resize missing,0,-3
        resize readonly,0,-5
        resize directory,0,-5
        resize target,0x100000000,-10
        lea     rdi,[target]
        xor     esi,esi
        mov     eax,4
        syscall
        test    rax,rax
        js      fail
        mov     r12,rax
        resize target,513,-12
        mov     rdi,r12
        mov     eax,6
        syscall
        test    rax,rax
        jnz     fail

        mov     ebx,2
        resize target,1201,0
        resize target,870,0
        resize target,900,0
        resize target,1025,0
        lea     rdi,[target]
        lea     rsi,[buffer]
        mov     edx,4096
        call    load_bounded
        cmp     rax,1025
        jne     fail
        lea     rdi,[buffer]
        xor     ecx,ecx
.prefix:
        cmp     byte [rdi+rcx],cl
        jne     fail
        inc     ecx
        cmp     ecx,870
        jb      .prefix
        add     rdi,rcx
        mov     ecx,1025-870
        xor     eax,eax
        repe    scasb
        jne     fail

        mov     ebx,4
        write_at missing,0,1,buffer,-3
        test    rdx,rdx
        jnz     fail
        write_at readonly,0,0,-1,-5
        test    rdx,rdx
        jnz     fail
        write_at patch,0xffffffff,1,buffer,-10
        test    rdx,rdx
        jnz     fail
        write_at patch,4096,1,-1,-11
        test    rdx,rdx
        jnz     fail
        write_at stamp,20000,0,-1,0
        test    rdx,rdx
        jnz     fail
        lea     rdi,[buffer]
        mov     al,0xc7
        mov     ecx,4096
        rep     stosb
        write_at patch,509,522,buffer,0
        cmp     rdx,522
        jne     fail
        write_at patch,1670,333,buffer,0
        cmp     rdx,333
        jne     fail

        mov     ebx,3
        write_at grow,1400,3072,buffer,-2
        test    rdx,rdx
        jz      fail
        cmp     rdx,3072
        jae     fail
        lea     r12,[rdx+1400]
        lea     rdi,[grow]
        lea     rsi,[buffer]
        mov     edx,4096
        call    load_bounded
        cmp     rax,r12
        jne     fail
        resize grow,50000,-2
        resize target,0,0
        lea     rdi,[target]
        lea     rsi,[buffer]
        mov     edx,4096
        call    load_bounded
        test    rax,rax
        jnz     fail
        resize target,1025,0
        lea     rdi,[target]
        lea     rsi,[buffer]
        mov     edx,4096
        call    load_bounded
        cmp     rax,1025
        jne     fail
        lea     rdi,[buffer]
        mov     ecx,1025
        xor     eax,eax
        repe    scasb
        jne     fail
        xor     ebx,ebx
fail:
        mov     edi,ebx
        xor     eax,eax
        syscall
        ud2

target    db '1:/Resize fixture long.bin',0
grow      db '1:/GROW.BIN',0
patch     db '1:/Patch fixture.bin',0
stamp     db '1:/STAMP.BIN',0
readonly  db '1:/LOCKED.BIN',0
missing   db '1:/MISSING.BIN',0
directory db '1:/SAMPLES',0
include '../../user/common/fileio.inc'
