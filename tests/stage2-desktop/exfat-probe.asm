use64
include '../../user/common/dirent.inc'
include '../../user/common/file-info.inc'
include '../../user/common/file-write.inc'
include '../../user/common/disk.inc'

org 0x100400000
        db 'K64APP01'
        dd 24, start - 0x100400000
        dq 0

virtual at 0x100600000
buffer rb UTF8_DIRENT_LONG_SIZE * 2
end virtual

start:
if defined EXFAT_LARGE_SPACE
        mov     esi,1
        call    space
        cmp     rax,-12                ; first 64 bitmap sectors
        jne     .failed
        mov     esi,2
        call    space
        cmp     rax,-9                 ; cyclic chain
        jne     .failed
        test    rdx,rdx
        jnz     .failed
        mov     esi,1
        call    space
        cmp     rax,EXFAT_SPACE_CLUSTERS*512
        jne     .failed
        cmp     rdx,EXFAT_SPACE_FREE*512
        jne     .failed
        mov     esi,2
        call    space
        cmp     rax,-9                 ; a failed scan is never cached
        jne     .failed
        mov     esi,1
        call    space
        cmp     rax,EXFAT_SPACE_CLUSTERS*512
        jne     .failed
        cmp     rdx,EXFAT_SPACE_FREE*512
        jne     .failed
        jmp     .passed
end if
        mov     esi,1
        call    space
        cmp     rax,108*512
        jne     .failed
        cmp     rdx,(108-9)*512
        jne     .failed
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
        mov     r10d,2*UTF8_DIRENT_LONG_SIZE
        mov     eax,13
        syscall
        cmp     rax,2*UTF8_DIRENT_LONG_SIZE
        jne     .failed
        cmp     qword [buffer+8],700
        jne     .failed
        cmp     dword [buffer+UTF8_DIRENT_LONG_SIZE+UTF8_DIRENT_NAME],'Nest'
        jne     .failed
        cmp     dword [buffer+UTF8_DIRENT_CREATED],0x585d1234
        jne     .failed
        cmp     dword [buffer+UTF8_DIRENT_ACCESSED],0
        jne     .failed
        cmp     dword [buffer+UTF8_DIRENT_LONG_SIZE+UTF8_DIRENT_CREATED],0x585d1234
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
        cmp     qword [buffer],724
        jne     .failed
        cmp     dword [buffer+FILE_STAT_MODIFIED],0x585d5678
        jne     .failed
        lea     rdi,[file_path]
        xor     esi,esi
        mov     eax,4
        syscall
        test    rax,rax
        js      .failed
        mov     ebx,eax
        mov     edi,eax
        mov     esi,630
        xor     edx,edx
        mov     eax,7
        syscall
        cmp     rax,630
        jne     .failed
        mov     edi,ebx
        lea     rsi,[buffer]
        mov     edx,126
        mov     eax,5
        syscall
        cmp     rax,94
        jne     .failed
        lea     rdi,[buffer]
        mov     ecx,94
        xor     eax,eax
        repe scasb
        jne     .failed
        mov     edi,ebx
        mov     eax,6
        syscall

if defined EXFAT_WRITE_PROBE
        ; A failed chain preflight on a separate volume leaves its set live.
        mov     edi,2
        lea     rsi,[damaged_file]
        mov     eax,11
        syscall
        cmp     rax,-9
        jne     .failed

        mov     edi,MUTATE_SET_FILE_INFO
        lea     rsi,[info_path]
        lea     rdx,[new_info]
        mov     r10d,FILE_INFO_SET_ALL
        mov     eax,11
        syscall
        test    rax,rax
        jnz     .failed
        mov     edi,MUTATE_GET_FILE_INFO
        lea     rsi,[info_path]
        lea     rdx,[buffer]
        mov     eax,11
        syscall
        test    rax,rax
        jnz     .failed
        lea     rsi,[new_info]
        lea     rdi,[buffer]
        mov     ecx,FILE_INFO_SIZE/8
        repe cmpsq
        jne     .failed

        mov     edi,MUTATE_TOUCH
        lea     rsi,[info_path]
        mov     edx,0x589f1357
        mov     eax,11
        syscall
        test    rax,rax
        jnz     .failed

        mov     edi,MUTATE_RMDIR
        lea     rsi,[dir_path]
        mov     eax,11
        syscall
        cmp     rax,-12
        jne     .failed

        mov     edi,MUTATE_SET_FILE_INFO
        lea     rsi,[frag_path]
        lea     rdx,[readonly_info]
        mov     r10d,FILE_INFO_SET_ATTRIBUTES
        mov     eax,11
        syscall
        test    rax,rax
        jnz     .failed
        mov     edi,2
        lea     rsi,[frag_path]
        mov     eax,11
        syscall
        cmp     rax,-5
        jne     .failed
        mov     edi,MUTATE_SET_FILE_INFO
        lea     rsi,[frag_path]
        lea     rdx,[archive_info]
        mov     r10d,FILE_INFO_SET_ATTRIBUTES
        mov     eax,11
        syscall
        test    rax,rax
        jnz     .failed

        lea     rdi,[frag_path]
        xor     esi,esi
        mov     eax,4
        syscall
        test    rax,rax
        js      .failed
        mov     ebx,eax
        mov     edi,2
        lea     rsi,[frag_path]
        mov     eax,11
        syscall
        cmp     rax,-12
        jne     .failed
        mov     edi,ebx
        mov     eax,6
        syscall

        mov     edi,2
        lea     rsi,[frag_path]
        mov     eax,11
        syscall
        test    rax,rax
        jnz     .failed
        mov     edi,2
        lea     rsi,[file_path]
        mov     eax,11
        syscall
        test    rax,rax
        jnz     .failed
        mov     edi,MUTATE_RMDIR
        lea     rsi,[dir_path]
        mov     eax,11
        syscall
        test    rax,rax
        jnz     .failed
        lea     rdi,[frag_path]
        xor     esi,esi
        mov     eax,4
        syscall
        cmp     rax,-3
        jne     .failed
        mov     esi,1
        call    space
        cmp     rax,108*512
        jne     .failed
        cmp     rdx,(108-4)*512
        jne     .failed
end if
.passed:
        mov     eax,11
        mov     edi,MUTATE_WRITE_FILE
        lea     rsi,[marker]
        lea     rdx,[passed]
        mov     r10d,1
        xor     r8d,r8d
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

root_path db '1:/',0
file_path db '1:/Nested/Linear.bin',0
marker db '0:/PROBE.OK',0
passed db '1'

if defined EXFAT_WRITE_PROBE
dir_path db '1:/Nested',0
info_path db '1:/Info.txt',0
frag_path db '1:/R',0xc3,0xa9,'sum',0xc3,0xa9,' fragmented.txt',0
damaged_file db '2:/R',0xc3,0xa9,'sum',0xc3,0xa9,' fragmented.txt',0
new_info:
        dd FILE_INFO_ARCHIVE or FILE_INFO_HIDDEN
        dd 0x588d1234
        dw 0x588e
        db 177,0
        dd 0x589d5678
readonly_info dd FILE_INFO_ARCHIVE or FILE_INFO_READ_ONLY,0,0,0
archive_info dd FILE_INFO_ARCHIVE,0,0,0
end if
