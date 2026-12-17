use64
include '../../user/common/dirent.inc'
include '../../user/common/file-write.inc'
include '../../user/common/file-info.inc'

org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq 0

virtual at 0x100600000
buffer rb UTF8_DIRENT_LONG_SIZE
end virtual

macro expect_bad_mapping path*,failed*
        lea     rdi,[path]
        xor     esi,esi
        mov     eax,4
        syscall
        test    rax,rax
        js      failed
        mov     ebx,eax
        mov     edi,eax
        lea     rsi,[buffer]
        mov     edx,1
        mov     eax,5
        syscall
        cmp     rax,-9                 ; FS_EIO
        jne     failed
        mov     edi,ebx
        mov     eax,6
        syscall
end macro

macro expect_times path*,birth*,access*,modified*,fraction*,failed*
        mov     edi,MUTATE_GET_FILE_INFO
        lea     rsi,[path]
        lea     rdx,[buffer]
        mov     eax,11
        syscall
        test    rax,rax
        jnz     failed
        cmp     dword [buffer+FILE_INFO_CREATED],birth
        jne     failed
        cmp     word [buffer+FILE_INFO_ACCESSED],access
        jne     failed
        cmp     dword [buffer+FILE_INFO_MODIFIED],modified
        jne     failed
        cmp     byte [buffer+FILE_INFO_CREATE_FRACTION],fraction
        jne     failed
end macro

start:
        mov     r12b,'D'
        lea     rdi,[directory]
        xor     esi,esi
        mov     eax,4
        syscall
        test    rax,rax
        js      .failed
        mov     ebx,eax
        mov     esi,eax
        mov     edi,SYSTEM_READDIR_UTF8_LONG
        lea     rdx,[buffer]
        mov     r10d,UTF8_DIRENT_LONG_SIZE
        mov     eax,13
        syscall
        cmp     eax,UTF8_DIRENT_LONG_SIZE
        jne     .failed
        cmp     qword [buffer+8],FILE_SIZE
        jne     .failed
        cmp     byte [buffer+UTF8_DIRENT_NAME],'R'
        jne     .failed
        cmp     dword [buffer+UTF8_DIRENT_MODIFIED],V5_MTIME
        jne     .failed
        mov     esi,ebx
        mov     edi,SYSTEM_READDIR_UTF8_LONG
        lea     rdx,[buffer]
        mov     r10d,UTF8_DIRENT_LONG_SIZE
        mov     eax,13
        syscall
        test    rax,rax
        jnz     .failed
        mov     edi,ebx
        mov     eax,6
        syscall

        mov     r12b,'S'
        lea     rdi,[file_path]
        lea     rsi,[buffer]
        mov     eax,8
        syscall
        test    eax,eax
        jnz     .failed
        cmp     qword [buffer],FILE_SIZE
        jne     .failed
        test    byte [buffer+8],1      ; read-only
        jz      .failed
        cmp     dword [buffer+FILE_STAT_MODIFIED],V5_MTIME
        jne     .failed

        mov     r12b,'4'
        expect_times v4_file,V4_BIRTH,V4_ATIME,V4_MTIME,V4_FRACTION,.failed
        mov     r12b,'5'
        expect_times file_path,V5_BIRTH,V5_ATIME,V5_MTIME,V5_FRACTION,.failed
        mov     r12b,'L'
        expect_times legacy_file,0,0,V4_MTIME,0,.failed

        mov     r12b,'R'
        lea     rdi,[file_path]
        xor     esi,esi
        mov     eax,4
        syscall
        test    rax,rax
        js      .failed
        mov     ebx,eax
        mov     edi,ebx
        mov     esi,5*4096-4
        xor     edx,edx
        mov     eax,7
        syscall
        cmp     rax,5*4096-4
        jne     .failed
        mov     edi,ebx
        lea     rsi,[buffer]
        mov     edx,8
        mov     eax,5
        syscall
        cmp     rax,8
        jne     .failed
        cmp     dword [buffer],0
        jne     .failed
        cmp     dword [buffer+4],'XFS '
        jne     .failed
        mov     edi,ebx
        mov     eax,6
        syscall

        mov     r12b,'C'
        expect_bad_mapping bad_crc,.failed
        mov     r12b,'O'
        expect_bad_mapping bad_owner,.failed
        mov     r12b,'K'
        expect_bad_mapping bad_key,.failed

        mov     edi,MUTATE_WRITE_FILE
        lea     rsi,[marker]
        lea     rdx,[passed]
        mov     r10d,1
        mov     eax,11
        syscall
        xor     edi,edi
        jmp     .exit
.failed:
        mov     [buffer],r12b
        mov     qword [buffer+1],rax
        mov     edi,MUTATE_WRITE_FILE
        lea     rsi,[marker]
        lea     rdx,[buffer]
        mov     r10d,9
        mov     eax,11
        syscall
        mov     edi,1
.exit:
        xor     eax,eax
        syscall

directory db '2:/Media',0
file_path db '2:/Media/R',0xc3,0xa9,'sum',0xc3,0xa9,'.bin',0
v4_file db '1:/Media/R',0xc3,0xa9,'sum',0xc3,0xa9,'.bin',0
legacy_file db '2:/Alphb.bin',0
bad_crc db '2:/BadCRC.bin',0
bad_owner db '2:/BadOwner.bin',0
bad_key db '2:/BadKey.bin',0
marker db '0:/XFSPRB.OK',0
passed db '1'
