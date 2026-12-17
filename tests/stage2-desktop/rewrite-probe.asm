use64
include '../../user/common/file-write.inc'
include '../../user/common/volumes.inc'

APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

virtual at 0x100600000
stage   rb 1
result  rq 1
written rq 1
buffer  rb 4096
end virtual

macro rewrite tag,path,data,length,status,count
        mov     byte [stage],tag
        lea     rsi,[path]
        mov     rdx,data
        mov     r10,length
        mov     r9,-1                  ; rewrite has no offset
        mov     edi,MUTATE_REWRITE_FILE
        mov     eax,11
        syscall
        cmp     rax,status
        jne     report
        cmp     rdx,count
        jne     report
end macro

start:
        lea     rdi,[buffer]
        xor     ecx,ecx
.fill:
        mov     [rdi+rcx],cl
        inc     ecx
        cmp     ecx,4096
        jb      .fill

        rewrite 'A',guard,0x1007ffffd,4,-11,0
        rewrite 'B',guard,buffer,0x100000000,-10,0
        rewrite 'C',locked,buffer,1,-5,0
        rewrite 'D',directory,buffer,1,-5,0
        rewrite 'E',missing,buffer,1,-3,0
        mov     byte [stage],'F'
        lea     rdi,[guard]
        xor     esi,esi
        mov     eax,4
        syscall
        test    rax,rax
        js      report
        mov     r15,rax
        rewrite 'G',guard,buffer,1,-12,0
        mov     rdi,r15
        mov     eax,6
        syscall
        test    rax,rax
        jnz     report

        mov     byte [stage],'H'
        mov     rdi,(1 shl MUTATE_CHECK_MEDIA_BIT) or MUTATE_REWRITE_FILE
        mov     r8,-1
        lea     rsi,[guard]
        lea     rdx,[buffer]
        mov     r10d,1
        mov     eax,11
        syscall
        cmp     rax,-9
        jne     report
        test    rdx,rdx
        jnz     report

        ; The atomic replacement API must leave GUARD unchanged.
        mov     byte [stage],'I'
        mov     edi,MUTATE_WRITE_FILE
        lea     rsi,[guard]
        lea     rdx,[buffer]
        mov     r10d,2049
        mov     eax,11
        syscall
        cmp     rax,-2
        jne     report

        ; Two existing clusters plus two free clusters remain writable.
        rewrite 'J',target,buffer,4096,-2,2048
        rewrite 'K',empty,buffer,7,-2,0
        rewrite 'L',other,buffer,10,0,10
        rewrite 'M',created,buffer,700,-2,512
        rewrite 'N',other,-1,0,0,0
        rewrite 'O',created,buffer+3,700,0,700
        rewrite 'P',zero,0,0,0,0
        mov     byte [stage],'0'
report:
        mov     [result],rax
        mov     [written],rdx
        mov     edi,MUTATE_WRITE_FILE
        lea     rsi,[output]
        lea     rdx,[stage]
        mov     r10d,17
        mov     eax,11
        syscall
        xor     edi,edi
        xor     eax,eax
        syscall
        ud2

output    db '0:/RESULT.TXT',0
target    db '1:/Rewrite fixture long.bin',0
guard     db '1:/GUARD.BIN',0
locked    db '1:/LOCKED.BIN',0
directory db '1:/SAMPLES',0
missing   db '1:/MISSING/NO.BIN',0
other     db '1:/OTHER.BIN',0
created   db '1:/New long name.bin',0
empty     db '1:/EMPTY.BIN',0
zero      db '1:/ZERO.BIN',0
