use64
include '../../user/common/dirent.inc'
include '../../user/common/file-write.inc'
include '../../user/common/disk.inc'

org 0x100400000
        db 'K64APP01'
        dd 24, start - 0x100400000
        dq 0

virtual at 0x100600000
buffer rb UTF8_DIRENT_LONG_SIZE * 4
space_result rq 2
end virtual

start:
        lea     rdi,[root_path]
        xor     esi,esi
        mov     eax,4
        syscall
        test    rax,rax
        js      .failed
        mov     ebx,eax
        mov     esi,eax
        mov     edi,SYSTEM_READDIR_UTF8_LONG
        lea     rdx,[buffer]
        mov     r10d,4*UTF8_DIRENT_LONG_SIZE
        mov     eax,13
        syscall
        cmp     rax,3*UTF8_DIRENT_LONG_SIZE
        jne     .failed
        cmp     dword [buffer+UTF8_DIRENT_NAME],'Hell'
        jne     .failed
        cmp     qword [buffer+2*UTF8_DIRENT_LONG_SIZE+8],3000
        jne     .failed
        mov     edi,ebx
        mov     eax,6
        syscall

        lea     rdi,[file_path]
        lea     rsi,[buffer]
        mov     eax,8
        syscall
        test    rax,rax
        jnz     .failed
        cmp     qword [buffer],3000
        jne     .failed
        cmp     dword [buffer+FILE_STAT_MODIFIED],0x585d6000
        jne     .failed

        lea     rdi,[file_path]
        xor     esi,esi
        mov     eax,4
        syscall
        test    rax,rax
        js      .failed
        mov     ebx,eax
        mov     esi,1020
        call    read_boundary
        cmp     dword [buffer],0x13121110
        jne     .failed
        mov     esi,2596
        call    read_boundary
        cmp     dword [buffer],0x9291908f
        jne     .failed
        mov     edi,ebx
        mov     eax,6
        syscall

        mov     edi,MUTATE_WRITE_AT     ; mounted through $MFTMirr
        lea     rsi,[file_path]
        lea     rdx,[passed]
        mov     r10d,1
        xor     r9d,r9d
        mov     eax,11
        syscall
        cmp     rax,-5
        jne     .failed
        test    rdx,rdx
        jnz     .failed

        mov     esi,1
        call    space
        cmp     rax,-12               ; one bounded scan has not finished
        jne     .failed
        test    rdx,rdx
        jnz     .failed
        mov     esi,1
        call    space
        test    rax,rax
        jle     .failed
        mov     [space_result],rax
        mov     [space_result+8],rdx
        mov     esi,1
        call    space
        cmp     rax,[space_result]
        jne     .failed
        cmp     rdx,[space_result+8]
        jne     .failed
        mov     esi,2                 ; a hole in the allocation bitmap
        call    space
        cmp     rax,-9
        jne     .failed
        mov     esi,3                 ; allocation stream is too short
        call    space
        cmp     rax,-9
        jne     .failed

        mov     edi,MUTATE_WRITE_FILE
        lea     rsi,[space_file]
        lea     rdx,[space_result]
        mov     r10d,16
        mov     eax,11
        syscall
        test    rax,rax
        jnz     .failed
        mov     edi,MUTATE_WRITE_FILE
        lea     rsi,[marker]
        lea     rdx,[passed]
        mov     r10d,1
        mov     eax,11
        syscall
        xor     edi,edi
        jmp     .exit
.failed:
        mov     edi,1
.exit:
        xor     eax,eax
        syscall

space:
        mov     edi,SYSTEM_VOLUME_SPACE
        mov     eax,13
        syscall
        ret

read_boundary:
        mov     r12d,esi
        mov     edi,ebx
        xor     edx,edx
        mov     eax,7
        syscall
        cmp     rax,r12
        jne     start.failed
        mov     edi,ebx
        lea     rsi,[buffer]
        mov     edx,16
        mov     eax,5
        syscall
        cmp     rax,16
        jne     start.failed
        cmp     qword [buffer+4],0
        jne     start.failed
        cmp     dword [buffer+12],0
        jne     start.failed
        ret

root_path db '1:/',0
file_path db '1:/R',0xc3,0xa9,'sum',0xc3,0xa9,' sparse.bin',0
marker db '0:/NTPROBE.OK',0
space_file db '0:/NTSPACE.BIN',0
passed db '1'
