; Exercise tagged (70) and explicit (80) paths through native file syscalls.
use64
include '../../user/common/file-path.inc'
include '../../user/common/process.inc'
include '../../user/common/console.inc'
include '../../user/common/file-write.inc'
include '../../user/common/dirent.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

virtual at 0x100600000
scratch rb 8192
outbuf rb 1024
stage rb 1
end virtual

start:
        cld
        mov     byte [stage],'1'
        mov     edi,MUTATE_WRITE_FILE
        lea     rsi,[oem]
        lea     rdx,[payload]
        mov     r10d,4
        call    mutate
        lea     rdi,[wide]
        xor     esi,esi
        mov     eax,4
        syscall
        test    rax,rax
        js      report
        mov     rdi,rax
        mov     eax,6
        syscall
        test    rax,rax
        jnz     report

        mov     byte [stage],'E'
        lea     rsi,[oem+1]
        mov     edx,FILE_PATH_CP866
        call    load_encoded
        lea     rsi,[wide+1]
        mov     edx,FILE_PATH_UTF16LE
        call    load_encoded
        lea     rsi,[tagged+1]
        mov     edx,FILE_PATH_UTF8
        call    load_encoded
        ; 68.27 still ignores RDX and reads an optional in-band tag.
        lea     rsi,[wide]
        mov     rdx,-1
        mov     edi,PROCESS_LOAD_FILE
        call    load_checked
        mov     byte [stage],'2'
        lea     rdi,[tagged]
        call    stat
        test    rax,rax
        jnz     report
        ; Slash + CP866 source, slash + tagged UTF-16LE destination.
        ; Split the high surrogate between two user pages.
        lea     rdi,[scratch+4091]
        lea     rsi,[dest]
        mov     ecx,dest.end-dest
        rep movsb
        mov     edi,3
        lea     rsi,[oem_slash]
        lea     rdx,[scratch+4091]
        call    mutate

        mov     byte [stage],'F'
        lea     rdi,[scratch+4091]
        lea     rsi,[unicode]
        mov     ecx,unicode.end-unicode
        rep movsb
        lea     rsi,[scratch+4091]
        mov     edx,FILE_PATH_UTF16LE
        call    load_encoded
        lea     rsi,[dest]
        xor     edx,edx
        call    load_encoded
        iterate selector,4,0x100000003
        lea     rsi,[plain]
        mov     rdx,selector
        call    load_rejected
        end iterate
        lea     rsi,[bad_high+1]
        mov     edx,FILE_PATH_UTF16LE
        call    load_rejected
        mov     rsi,0x100800000-1
        mov     edx,FILE_PATH_UTF16LE
        mov     edi,PROCESS_LOAD_FILE_ENCODED
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,-11
        jne     report
        test    rdx,rdx
        jnz     report
        mov     byte [stage],'3'
        mov     edi,MUTATE_READ_AT
        lea     rsi,[plain]
        lea     rdx,[outbuf]
        mov     r10d,4
        xor     r9d,r9d
        call    mutate
        cmp     dword [outbuf],'DATA'
        jne     report
        lea     rdi,[slash_utf8]
        call    stat
        test    rax,rax
        jnz     report
        mov     edi,MUTATE_READ_DIR_AT
        lea     rsi,[root]
        lea     rdx,[outbuf]
        mov     r10d,1
        xor     r9d,r9d
        call    mutate
        cmp     rdx,1
        jne     report

        mov     byte [stage],'4'
        lea     rdi,[bad_high]
        call    stat
        cmp     rax,-1
        jne     report
        lea     rdi,[bad_low]
        call    stat
        cmp     rax,-1
        jne     report
        ; The input fits a page, but the UTF-8 result exceeds 4095 bytes.
        lea     rdi,[scratch]
        mov     ax,FILE_PATH_CP866 or ('/' shl 8)
        stosw
        mov     ecx,2048
        mov     al,0x92
        rep stosb
        mov     byte [rdi],0
        lea     rdi,[scratch]
        call    stat
        cmp     rax,-1
        jne     report

        mov     byte [stage],'5'
        ; One missing byte of a terminating word must fault. The exact
        ; same path ending at the last mapped byte must succeed.
        mov     rsp,0x1007fe000
        mov     rdi,0x100800000-(dest.end-dest)+1
        mov     rbx,rdi
        lea     rsi,[dest]
        mov     ecx,dest.end-dest-1
        rep movsb
        mov     rdi,rbx
        call    stat
        cmp     rax,-11
        jne     report
        lea     rdi,[rbx-1]
        lea     rsi,[dest]
        mov     ecx,dest.end-dest
        rep movsb
        lea     rdi,[rbx-1]
        call    stat
        test    rax,rax
        jnz     report
        ; U+0401 begins with 01h in UTF-16LE. An explicit selector must
        ; decode it as a character, not as the CP866 marker.
        mov     byte [stage],'6'
        mov     rdi,1 or MUTATE_PATH_UTF16LE
        lea     rsi,[wide_dir]
        call    mutate
        mov     rdi,MUTATE_REWRITE_FILE or MUTATE_PATH_CP866
        lea     rsi,[oem_file]
        lea     rdx,[payload]
        mov     r10d,4
        call    mutate
        cmp     rdx,4
        jne     report

        ; Directory input path encoding must not select the record format.
        mov     byte [stage],'7'
        mov     rdi,MUTATE_READ_BDFE_AT or MUTATE_PATH_UTF16LE
        lea     rsi,[wide_dir]
        lea     rdx,[outbuf]
        mov     r10,1 or (BDFE_UTF8 shl BDFE_ENCODING_SHIFT)
        xor     r9d,r9d
        call    mutate
        cmp     rdx,1
        jne     report
        cmp     r9,1
        jne     report
        cmp     dword [outbuf+BDFE_HEADER_SIZE+BDFE_ENCODING],BDFE_UTF8
        jne     report
        lea     rsi,[outbuf+BDFE_HEADER_SIZE+BDFE_NAME]
        lea     rdi,[utf8_name]
        mov     ecx,utf8_name.end-utf8_name
        repe cmpsb
        jne     report

        ; An explicit CP866 descriptor uses the normal seek/read/EOF path.
        mov     byte [stage],'A'
        lea     rdi,[oem_file]
        mov     esi,OPEN_PATH_CP866
        call    open_fd
        mov     rdi,r15
        mov     esi,1
        xor     edx,edx
        mov     eax,7
        syscall
        cmp     rax,1
        jne     report
        mov     rdi,r15
        lea     rsi,[outbuf]
        mov     dword [rsi],0
        mov     edx,4
        mov     eax,5
        syscall
        cmp     rax,3
        jne     report
        cmp     dword [outbuf],'ATA'
        jne     report
        mov     eax,5
        syscall
        test    rax,rax
        jnz     report
        call    close_fd

        mov     byte [stage],'8'
        mov     rdi,MUTATE_RENAME_LOCAL or MUTATE_PATH_UTF16LE
        lea     rsi,[wide_file]
        lea     rdx,[wide_leaf]
        call    mutate
        mov     rdi,MUTATE_GET_BDFE or MUTATE_PATH_UTF8
        lea     rsi,[utf8_file]
        lea     rdx,[outbuf]
        mov     r10d,BDFE_INFO_SIZE
        xor     r9d,r9d
        call    mutate
        cmp     qword [outbuf+BDFE_SIZE],4
        jne     report

        ; A reserved selector must not fall back to native decoding.
        mov     byte [stage],'9'
        mov     rdi,MUTATE_READ_DIR_AT or (4 shl MUTATE_PATH_SHIFT)
        lea     rsi,[utf8_dir]
        lea     rdx,[outbuf]
        mov     r10d,1
        mov     r9d,1
        mov     eax,11
        syscall
        cmp     rax,-1
        jne     report
        or      rdx,r9
        jnz     report
        mov     byte [stage],'B'
        ; Read the renamed long name through an explicitly wide directory.
        lea     rdi,[wide_dir]
        mov     esi,OPEN_PATH_UTF16LE
        call    open_fd
        mov     edi,SYSTEM_READDIR_UTF8_LONG
        mov     rsi,r15
        lea     rdx,[outbuf]
        mov     r10d,UTF8_DIRENT_LONG_SIZE
        mov     eax,13
        syscall
        cmp     rax,UTF8_DIRENT_LONG_SIZE
        jne     report
        lea     rdi,[outbuf+UTF8_DIRENT_NAME]
        lea     rsi,[plain+1]
        mov     ecx,plain.end-plain-1
        repe cmpsb
        jne     report
        call    close_fd

        ; The legacy STAT has no flags. Unused registers must not select
        ; an encoding. Compare all 64 bytes with the explicit version.
        mov     byte [stage],'C'
        lea     rdi,[utf8_file]
        mov     rdx,-1
        call    stat
        test    rax,rax
        jnz     report
        mov     rdi,MUTATE_STAT_PATH or MUTATE_PATH_UTF16LE
        lea     rsi,[wide_new]
        lea     rdx,[scratch]
        call    mutate
        lea     rsi,[scratch]
        lea     rdi,[outbuf]
        mov     ecx,8
        repe cmpsq
        jne     report
        cmp     qword [scratch],4
        jne     report
        mov     rdi,MUTATE_STAT_PATH or MUTATE_PATH_UTF8
        lea     rsi,[utf8_file]
        mov     rdx,0x100800000-63
        mov     eax,11
        syscall
        cmp     rax,-11
        jne     report

        mov     byte [stage],'D'
        lea     rdi,[utf8_file]
        mov     esi,OPEN_PATH_UTF8 or 1
        mov     eax,4
        syscall
        cmp     rax,-6
        jne     report
        lea     rdi,[bad_high+1]
        mov     esi,OPEN_PATH_UTF16LE
        mov     eax,4
        syscall
        cmp     rax,-1
        jne     report
        mov     rdi,0x100800000-1
        mov     esi,OPEN_PATH_UTF16LE
        mov     eax,4
        syscall
        cmp     rax,-11
        jne     report
        lea     rdi,[utf8_file]
        mov     esi,OPEN_PATH_UTF8
        call    open_fd
        call    close_fd
        mov     byte [stage],'0'
report:
        xor     edi,edi
        lea     rsi,[marker]
        lea     rdx,[stage]
        mov     r10d,1
        mov     eax,11
        syscall
        xor     edi,edi
        xor     eax,eax
        syscall
        ud2
load_rejected:
        mov     edi,PROCESS_LOAD_FILE_ENCODED
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,-1
        jne     report
        test    rdx,rdx
        jnz     report
        ret
load_encoded:
        mov     edi,PROCESS_LOAD_FILE_ENCODED
load_checked:
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     report
        cmp     rdx,4
        jne     report
        cmp     dword [rax],'DATA'
        jne     report
        mov     rsi,rax
        mov     edi,PROCESS_BLOCK_FREE
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jnz     report
        ret
open_fd:
        mov     eax,4
        syscall
        test    rax,rax
        js      report
        mov     r15,rax
        ret
close_fd:
        mov     rdi,r15
        mov     eax,6
        syscall
        test    rax,rax
        jnz     report
        ret
stat:
        lea     rsi,[outbuf]
        mov     eax,8
        syscall
        ret
mutate:
        mov     eax,11
        syscall
        test    rax,rax
        jnz     report
        ret

oem db FILE_PATH_CP866,'/',0x92,0xa5,0xe1,0xe2,'.txt',0
oem_slash db '/',FILE_PATH_CP866,0x92,0xa5,0xe1,0xe2,'.txt',0
wide db FILE_PATH_UTF16LE
        dw '/',0x422,0x435,0x441,0x442,'.','t','x','t',0
tagged db FILE_PATH_UTF8,'/Тест.txt',0
dest db '/',FILE_PATH_UTF16LE
        dw 0x6587,0xd83d,0xde00,'.','t','x','t',0
.end:
unicode dw '/',0x6587,0xd83d,0xde00,'.','t','x','t',0
.end:
plain db '/文😀.txt',0
.end:
slash_utf8 db '/',FILE_PATH_UTF8,'/文😀.txt',0
root db FILE_PATH_UTF16LE
        dw '/',0
bad_high db FILE_PATH_UTF16LE
        dw '/',0xd800,'X',0
bad_low db FILE_PATH_UTF16LE
        dw '/',0xdc00,0
payload db 'DATA'
marker db '/RESULT.TXT',0

wide_dir dw 0x401,0
oem_file db 0xf0,'/',0x92,0xa5,0xe1,0xe2,'.txt',0
wide_file dw 0x401,'/',0x422,0x435,0x441,0x442,'.','t','x','t',0
wide_leaf dw 0x6587,0xd83d,0xde00,'.','t','x','t',0
utf8_name db 'Тест.txt',0
.end:
utf8_dir db 'Ё',0
utf8_file db 'Ё/文😀.txt',0
wide_new dw 0x401,'/',0x6587,0xd83d,0xde00,'.','t','x','t',0
